#ifndef CONTAINER_FACTORY_H
#define CONTAINER_FACTORY_H

#include "BaseContainer.h"
#include "src/program/ffmpeg/codecs/CodecRegistryMember.h"
#include "src/program/registry/Registry.h"

#include <string>

class ContainerFactory {
public:
  static auto create(const std::string &name) -> BaseContainer *;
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

#endif // CONTAINER_FACTORY_H
