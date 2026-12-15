#include "MediaProcessStatistics.h"

#include <assert.h>
#include <stdio.h>

#include <array>
#include <cmath>
#include <cstdio>
#include <exception>
#include <iosfwd>
#include <memory>
#include <nlohmann/json.hpp>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Media.h"
#include "MediaProcess.h"
#include "src/program/child/media/format/BaseMediaFormat.h"
#include "src/program/context/Arguments.h"
#include "src/program/ffmpeg/probe/ProbeResult.h"
#include "src/program/ffmpeg/probe/ProbeResultStreamVideo.h"
#include "src/program/settings/enums/Activity_N.h"
#include "src/program/settings/enums/Command_N.h"
#include "src/utils/ListUtils.h"
#include "src/utils/RegexUtils.h"
#include "src/utils/logging/Logger.h"

#ifdef _WIN32
#define popen _popen
#define pclose _pclose
#endif
MediaProcessStatistics::MediaProcessStatistics(Media *media)
    : MediaProcess(media) {}

MediaProcessStatistics::~MediaProcessStatistics() {
  MediaProcess::~MediaProcess();
}

void MediaProcessStatistics::start(std::string command) {
  LOG_DEBUG(Logger::Priority::INFO, "SENDING COMMAND:", command);

  MediaProcessStatistics::status = MediaProcessStatistics::Status::RUNNING;

  std::array<char, 128> buffer;
  std::string result;

  // Open pipe to file
  auto pipe_deleter = [](FILE *f) { pclose(f); };
  std::unique_ptr<FILE, decltype(pipe_deleter)> pipe(
      popen(command.c_str(), "r"), pipe_deleter);

  if (!pipe) {
    throw std::runtime_error("popen() failed!");
  }

  // TODO: this might cause problems in the future

  // Read from pipe
  while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) !=
         nullptr) {
    // MediaProcessStatistics::container.log.debug(
    //     {"RAW OUTPUT: ", buffer.data()});
    result += buffer.data();
    // std::this_thread::sleep_for(
    //     std::chrono::seconds(1));  // delay for long running processes
  }

  // MediaProcessStatistics::container.log.debug(
  //    {"OUTPUT: ", result});
  MediaProcessStatistics::parse(result);
}

void MediaProcessStatistics::parse(std::string data) {
  try {
    if (RegexUtils::isMatch(data, "not recognized") ||
        RegexUtils::isMatch(data, "unknown command")) {
      LOG(Logger::Priority::_ERROR, "Could not find ffprobe, failing.", data);
      // TODO: add FAILED_MISSING_FFPROBE
      this->object->setActivity(Activity_N::FAILED);
      return;
    }

    nlohmann::json JSON = nlohmann::json::parse(data);
    this->object->probeResult = new ProbeResult(JSON);

    // TODO: validate that file exists, assert fails when file missing
    assert(this->object->probeResult->videoStreams.size() > 0);

    LOG_DEBUG(Logger::Priority::INFO, "VIDEO STREAMS: ",
              std::to_string(this->object->probeResult->videoStreams.size()));

    ProbeResultStreamVideo prsv = this->object->probeResult->videoStreams[0];

    std::istringstream rateStream(
        this->object->probeResult->videoStreams[0].r_frame_rate);

    int numerator, denominator;
    char slash;
    rateStream >> numerator >> slash >> denominator;

    int hours;
    int minutes;
    int seconds;
    int duration;

    if (!prsv.tags.DURATION.empty()) {
      // TODO: calc duration??
      std::vector<std::string> timeParts =
          ListUtils::splitv(prsv.tags.DURATION, std::string(":"));

      hours = std::stoi(timeParts[0]);
      minutes = std::stoi(timeParts[1]);
      seconds = std::stoi(timeParts[2]);
      duration = (hours * 60 * 60) + (minutes * 60) + seconds;
    } else {
      LOG_DEBUG(Logger::Priority::INFO, "DURATION NOT FOUND");
      LOG_DEBUG(Logger::Priority::INFO, "Obtaining duration from format. This "
                                        "could be inaccurate.");

      duration = (int)std::stof(this->object->probeResult->format.duration);
    }

    this->object->getFile().video_info.size =
        std::stoull(this->object->probeResult->format.size);
    this->object->getFile().video_info.fps =
        round((static_cast<float>(numerator) / denominator) * 100) / 100;
    this->object->getFile().video_info.width = prsv.width;
    this->object->getFile().video_info.height = prsv.height;
    this->object->getFile().video_info.totalFrames =
        static_cast<unsigned long long>(
            std::ceil(duration * this->object->getFile().video_info.fps));

    // assert(!settings->argumentParser->quality.get().name.empty());

    Arguments &arguments = this->object->getArguments();
    ArgumentRegistry &argumentRegistry = arguments.argumentRegistry;
    BaseMediaFormat &format =
        *argumentRegistry.get_p<Command_N::QUALITY>().get();
    auto &file = this->object->getFile();

    file.video_info.convertedWidth = std::to_string(format.get_width());

    // this->object->getFile().video_info.convertedHeight =
    //     std::to_string(format.getResolution(
    //         this->object->getFile().video_info.width,
    //         this->object->getFile().video_info.height, format.width));

    int newHeight =
        static_cast<int>(ceil(static_cast<double>(file.video_info.height) /
                              file.video_info.width * format.get_width()));

    if (newHeight % 2 != 0)
      newHeight += 1;

    file.video_info.convertedHeight = std::to_string(newHeight);

    file.video_info.convertedResolution =
        file.video_info.convertedWidth + ":" + file.video_info.convertedHeight;

    file.video_info.crf = format.get_crf();

  } catch (const std::exception &e) {
    LOG_DEBUG(Logger::Priority::INFO, "ERROR: ", e.what());
    this->object->setActivity(Activity_N::FAILED_JSON_PARSE);
    MediaProcessStatistics::status = MediaProcess::Status::_ERROR;
    return;
  }
}