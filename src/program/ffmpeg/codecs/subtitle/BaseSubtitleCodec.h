#ifndef BASE_SUBTITLE_CODEC_H
#define BASE_SUBTITLE_CODEC_H

#include "src/program/ffmpeg/codecs/BaseCodec.h"
#include "src/utils/logging/Logger.h"
#include <set>
#include <string>
#include <vector>

class BaseSubtitleCodec : public BaseCodec {
public:
  virtual ~BaseSubtitleCodec() = default;
  auto getName() const -> const std::string override {
    return "BaseSubtitleCodec";
  };
  auto getDisplayName() const -> const std::string override {
    return "Base Subtitle Codec";
  };
  auto getAliases() const -> const std::set<std::string> override {
    return {};
  };
  auto getCommonName() const -> const std::string override {
    return "BaseVideoCodec";
  }

  virtual auto getArg() const -> const std::string { return ""; };
  virtual auto isImage() const -> const bool { return false; };

  void setIndex(const int &idx) { this->index = idx; }
  const int getIndex() const { return this->index; }

  void setMapIndex(const int &idx) { this->mapIndex = idx; }
  const int getMapIndex() const { return this->mapIndex; }

  auto buildFFmpegArgument() const -> const std::vector<std::string> {

    std::vector<std::string> result;

    int ss_index = this->getIndex();
    int ss_map_index = this->getMapIndex();

    LOG_DEBUG(Logger::Priority::INFO, "Subtitle index [", ss_index,
              "] mapped at [", ss_map_index, "] using codec (", this->getName(),
              ")");

    result.push_back("-map 0:s:" + std::to_string(ss_map_index));

    result.push_back("-c:s:" + std::to_string(ss_index) + " " + this->getArg());

    return result;
  };

private:
  int index;
  int mapIndex;
};

#endif // BASE_SUBTITLE_CODEC_H