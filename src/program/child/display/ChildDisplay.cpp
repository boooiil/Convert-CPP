#include "ChildDisplay.h"

#include <cmath>
#include <cstdlib>
#include <queue>
#include <string>
#include <sys/types.h>

#include "src/program/child/Child.h"
#include "src/program/child/media/Media.h"
#include "src/program/context/Arguments.h"
#include "src/program/ffmpeg/codecs/CodecFactory.h"
#include "src/program/ffmpeg/codecs/CodecRegistryMember.h"
#include "src/program/ffmpeg/probe/ProbeResultStreamAudio.h"
#include "src/program/ffmpeg/probe/ProbeResultStreamSubtitle.h"
#include "src/program/ffmpeg/probe/ProbeResultStreamVideo.h"
#include "src/program/generics/JSONSerializableRunner.h"
#include "src/program/settings/enums/Command_N.h"
#include "src/program/settings/enums/Tunes_N.h"
#include "src/program/ticker/NTicker.h"
#include "src/utils/StringUtils.h"
#include "src/utils/TimeUtils.h"
#include "src/utils/logging/LogColor.h"
#include "src/utils/logging/Logger.h"

// TODO: appending to string rebuilds each time
//  CONT: we should do a sstream

// NOLINTBEGIN(modernize-return-braced-init-list)
inline auto tab(int spaces) -> std::string {
  return std::string(spaces * 2, ' ');
}
// NOLINTEND(modernize-return-braced-init-list)

void ChildDisplay::print(JSONSerializableRunner &ticker) {
  Child &child = *ticker.getRunner<NTicker>()->runner->getRunner<Child>();

  Arguments &arguments = child.getArguments();
  ArgumentRegistry &argumentRegistry = arguments.argumentRegistry;

  std::string sendStr = "";

  // int bufferLen = static_cast<int>(child.converting.size()) +
  //                 static_cast<int>(child.pending.size()) + 1;

  std::string time = StringUtils::bracket(
      "TIME", TimeUtils::dateFormat(TimeUtils::getEpoch()), LogColor::fgGray,
      LogColor::fgCyan, LogColor::fgWhite);

  const CodecRegistryMember &CRM =
      CodecFactory::get<CodecFactory::VIDEO>(arguments.running_encoder);

  std::string encoder =
      StringUtils::bracket("TARGET ENC", CRM.get_display_name());

  std::string resolution = StringUtils::bracket(
      "RES", argumentRegistry.get_p<Command_N::QUALITY>().get()->getName());

  std::string tune = StringUtils::bracket(
      "TUNE", Tunes_N::definition(argumentRegistry.get_p<Command_N::TUNE>()));

  std::string amount = StringUtils::bracket(
      "AMOUNT", argumentRegistry.get_p<Command_N::AMOUNT>().toString());
  std::string container = StringUtils::bracket(
      "CONTAINER", argumentRegistry.get_p<Command_N::CONTAINER>());

  // std::string a = ArgumentRegistry::get_p<IntegerArgument>("-a");

  std::string constrain =
      StringUtils::bracket("CONSTRAIN", "", LogColor::fgGray, LogColor::fgRed);
  std::string debug =
      StringUtils::bracket("DEBUG", "", LogColor::fgGray, LogColor::fgRed);
  std::string crop =
      StringUtils::bracket("CROP", "", LogColor::fgGray, LogColor::fgRed);

  std::string header = time + " " + encoder + " " + resolution + " " + tune +
                       " " + amount + " " + container;

  if (argumentRegistry.get_p<Command_N::CONSTRAIN>()) {
    header += " " + constrain;
  }

  if (argumentRegistry.get_p<Command_N::CROP>()) {
    header += " " + crop;
  }

  // clear console?
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
  sendStr += header + "\n";
  // Program::log->sendBuffer(bufferLen, header);

  std::queue<Media *> t_queue;

  while (!child.converting.empty()) {
    Media *media = child.converting.front();
    child.converting.pop();

    sendStr += media->convertingLine();

    t_queue.push(media);
  }

  child.converting = t_queue;
  t_queue = std::queue<Media *>();

  sendStr +=
      StringUtils::bracket("PENDING", std::to_string(child.pending.size())) +
      "\n";
  sendStr +=
      StringUtils::bracket("COMPLETED", std::to_string(child.complete.size())) +
      "\n";

  // while (!child.pending.empty()) {
  //   Media *media = child.pending.front();
  //   child.pending.pop();

  //   sendStr += media->pendingLine();

  //   t_queue.push(media);
  // }
  // child.pending = t_queue;

  LOG_PRINT(sendStr);
}

void ChildDisplay::printDebug(JSONSerializableRunner &ticker) {
  Child &child = *ticker.getRunner<NTicker>()->runner->getRunner<Child>();

  std::queue<Media *> t_queue;

  while (!child.converting.empty()) {
    Media *media = child.converting.front();
    child.converting.pop();
    auto totalFrames =
        static_cast<double>(media->getFile().video_info.totalFrames);
    auto completedFrames =
        static_cast<double>(media->getFile().processing_info.completedFrames);

    int percent_result =
        static_cast<int>(std::round((completedFrames / totalFrames) * 100));

    LOG_DEBUG(Logger::Priority::INFO,
              "TOTAL_FRAMES:" + std::to_string(totalFrames));
    LOG_DEBUG(Logger::Priority::INFO,
              "COMPLETED_FRAMES:" + std::to_string(completedFrames));
    LOG_DEBUG(Logger::Priority::INFO,
              "PERCENT_RESULT:" + std::to_string(percent_result));

    t_queue.push(media);
  }

  child.converting = t_queue;
}

void ChildDisplay::printInformationTyped(NTicker *ticker, Child *child) {
  assert(ticker != nullptr);
  assert(child != nullptr);

  LOG_DEBUG(Logger::Priority::INFO, "Printing Information");

#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif

  LOG_PRINT(LogColor::fgBlack("Black"), LogColor::fgRed("Red"),
            LogColor::fgGreen("Green"), LogColor::fgGray("Gray"),
            LogColor::fgYellow("Yellow"), LogColor::fgBlue("Blue"),
            LogColor::fgOrange("Orange"), LogColor::fgMagenta("Magenta"),
            LogColor::fgCyan("Cyan"), LogColor::fgWhite("White"));

  if (child->pending.empty()) {
    LOG(Logger::Priority::WARNING, LogColor::fgRed("No media files found."));
    return;
  }

  std::queue<Media *> media_t_queue;
  while (!child->pending.empty()) {
    Arguments &arguments = child->getArguments();

    Media *media = child->pending.front();
    child->pending.pop();

    media->doStatistics();
    // media->buildFFmpegArguments(false);

    std::string nl = "\n";
    std::string ob = LogColor::fgGray("[");
    std::string cb = LogColor::fgGray("]");
    std::string colon = LogColor::fgGray(": ");

    LOG_PRINT("");
    // parent bloc
    LOG_PRINT(StringUtils::bracket("CWD - " + arguments.CWD));
    LOG_PRINT("");
    // file bloc
    LOG_PRINT(tab(1) +
              StringUtils::bracket(media->getFile().naming.original_name_ext,
                                   LogColor::fgGray, LogColor::fgRed));
    LOG_PRINT("");
    // format bloc
    LOG_PRINT(tab(2) + StringUtils::bracket("Format"));

    LOG_PRINT(tab(3) + StringUtils::colon("Duration",
                                          media->probeResult->format.duration));

    LOG_PRINT(tab(3) + StringUtils::colon(
                           "Format", media->probeResult->format.format_name));

    LOG_PRINT(tab(3) + StringUtils::colon("Bit Rate",
                                          media->probeResult->format.bit_rate));

    LOG_PRINT(tab(3) +
              StringUtils::colon("Size", media->probeResult->format.size));

    LOG_PRINT(tab(3) +
              StringUtils::colon(
                  "Stream Count",
                  std::to_string(media->probeResult->format.nb_streams)));
    LOG_PRINT("");
    // video stream bloc
    LOG_PRINT(tab(2) + StringUtils::bracket("Video Streams"));

    // iterate video streams
    for (unsigned long long i = 0; i < media->probeResult->videoStreams.size();
         i++) {
      ProbeResultStreamVideo prsv = media->probeResult->videoStreams[i];

      // codec bloc
      LOG_PRINT(tab(3) + StringUtils::bracket(std::to_string(i),
                                              prsv.codec_name, LogColor::fgGray,
                                              LogColor::fgWhite,
                                              LogColor::fgOrange));

      LOG_PRINT(tab(4) + StringUtils::colon("Profile", prsv.profile.empty()
                                                           ? "None"
                                                           : prsv.profile));

      LOG_PRINT(tab(4) + StringUtils::colon("Resolution",
                                            std::to_string(prsv.width) + "x" +
                                                std::to_string(prsv.height)));

      LOG_PRINT(tab(4) +
                StringUtils::colon("Aspect Ratio", prsv.display_aspect_ratio));

      LOG_PRINT(tab(4) + StringUtils::colon("Listed Duration",
                                            prsv.tags.DURATION.empty()
                                                ? "None"
                                                : prsv.tags.DURATION));
    }

    LOG_PRINT("");
    // audio streams bloc
    LOG_PRINT(tab(2) + StringUtils::bracket("Audio Streams"));

    // iterate audio streams
    for (unsigned long long i = 0; i < media->probeResult->audioStreams.size();
         i++) {
      ProbeResultStreamAudio prsa = media->probeResult->audioStreams[i];

      // audio lang bloc
      LOG_PRINT(tab(3) +
                StringUtils::bracket(std::to_string(i), prsa.tags.language,
                                     LogColor::fgGray, LogColor::fgWhite,
                                     LogColor::fgOrange));

      LOG_PRINT(tab(4) + StringUtils::colon("Title", prsa.tags.title.empty()
                                                         ? "None"
                                                         : prsa.tags.title));

      LOG_PRINT(tab(4) + StringUtils::colon("Codec", prsa.codec_name));

      LOG_PRINT(tab(4) +
                StringUtils::colon("Channels", std::to_string(prsa.channels)));

      LOG_PRINT(tab(4) +
                StringUtils::colon("Channel Layout", prsa.channel_layout));

      LOG_PRINT(tab(4) + StringUtils::colon("Sample Rate",
                                            std::to_string(prsa.sample_rate)));

      LOG_PRINT(tab(4) +
                StringUtils::colon("Bit Rate", std::to_string(prsa.tags.BPS)));
    }

    LOG_PRINT("");
    // subtitle bloc
    LOG_PRINT(tab(2) + StringUtils::bracket("Subtitle Streams"));

    // iterate subtitle streams
    for (unsigned long long i = 0;
         i < media->probeResult->subtitleStreams.size(); i++) {
      ProbeResultStreamSubtitle prss = media->probeResult->subtitleStreams[i];

      // subtitle lang bloc
      LOG_PRINT(tab(3) +
                StringUtils::bracket(std::to_string(i), prss.tags.language,
                                     LogColor::fgGray, LogColor::fgWhite,
                                     LogColor::fgOrange));

      LOG_PRINT(tab(4) + StringUtils::colon("Title", prss.tags.title.empty()
                                                         ? "None"
                                                         : prss.tags.title));

      LOG_PRINT(tab(4) + StringUtils::colon("Codec", prss.codec_name));
    }

    LOG_PRINT("");
    // attachment bloc
    LOG_PRINT(tab(2) + StringUtils::bracket("Attachment Streams"));

    // iterate subtitle streams
    for (unsigned long long i = 0;
         i < media->probeResult->attachmentStreams.size(); i++) {
      ProbeResultStreamAttachment prsa =
          media->probeResult->attachmentStreams[i];

      LOG_PRINT(tab(3) + ob +
                StringUtils::bracket(std::to_string(i), prsa.tags.filename,
                                     LogColor::fgGray, LogColor::fgWhite,
                                     LogColor::fgOrange));

      LOG_PRINT(tab(4) + StringUtils::colon("Mimetype", prsa.tags.mimetype));

      LOG_PRINT(tab(4) + StringUtils::colon("Codec", prsa.codec_name.empty()
                                                         ? "None"
                                                         : prsa.codec_name));
    }

    media_t_queue.push(media);
  }

  // assign the temp media queue to the child's pending queue
  child->pending = media_t_queue;
}

void ChildDisplay::printJSON() {}
