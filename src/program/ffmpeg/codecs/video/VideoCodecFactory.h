#ifndef VIDEO_CODEC_FACTORY_H
#define VIDEO_CODEC_FACTORY_H

#include "BaseVideoCodec.h"
#include "src/program/ffmpeg/codecs/CodecRegistryMember.h"
#include "src/program/registry/Registry.h"

#include <string>

class VideoCodecFactory {
public:
  static auto create(const std::string &name) -> BaseVideoCodec *;
  static auto registry() -> const Registry<std::string, CodecRegistryMember> &;
  static auto has(const std::string &key) -> const bool {
    return factory_registry.has(key);
  }
  static auto getCodecRegistryMember(const std::string &name)
      -> const CodecRegistryMember & {
    return factory_registry.get(name);
  }
  static auto initialize() -> void;

private:
  static Registry<std::string, CodecRegistryMember> factory_registry;
};

#endif // VIDEO_CODEC_FACTORY_H
