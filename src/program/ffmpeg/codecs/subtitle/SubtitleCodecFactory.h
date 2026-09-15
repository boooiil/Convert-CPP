#ifndef SUBTITLE_CODEC_FACTORY_H
#define SUBTITLE_CODEC_FACTORY_H

#include "BaseSubtitleCodec.h"
#include "src/program/ffmpeg/codecs/CodecRegistryMember.h"
#include "src/program/registry/Registry.h"

#include <string>

class SubtitleCodecFactory {
public:
  static auto create(const std::string &name) -> BaseSubtitleCodec *;
  static auto registry() -> const Registry<std::string, CodecRegistryMember> &;
  static auto has(const std::string &key) -> const bool {
    return codec_registry.has(key);
  }
  static auto getCodecRegistryMember(const std::string &name)
      -> const CodecRegistryMember & {
    return codec_registry.get(name);
  }

private:
  static auto initialize() -> void;
  static Registry<std::string, CodecRegistryMember> codec_registry;
};

#endif // SUBTITLE_CODEC_FACTORY_H
