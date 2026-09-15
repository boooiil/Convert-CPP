#ifndef BASE_SUBTITLE_CODEC_H
#define BASE_SUBTITLE_CODEC_H

#include "src/program/ffmpeg/codecs/BaseCodec.h"
#include <set>
#include <string>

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

private:
  int index;
  int mapIndex;
};

#endif // BASE_SUBTITLE_CODEC_H