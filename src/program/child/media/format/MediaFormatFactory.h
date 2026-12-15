#ifndef A55DE0FE_7EFC_4365_AF11_991CF97A3683
#define A55DE0FE_7EFC_4365_AF11_991CF97A3683

#include "BaseMediaFormat.h"
#include "src/program/child/media/format/MediaFormatRegistryMember.h"
#include "src/program/registry/Registry.h"
#include <string>

class MediaFormatFactory {
public:
  static auto create(const std::string &name) -> BaseMediaFormat *;
  static auto registry()
      -> const Registry<std::string, MediaFormatRegistryMember> &;
  static auto has(const std::string &key) -> const bool {
    return factory_registry.has(key);
  }
  static auto initialize() -> void;

private:
  static Registry<std::string, MediaFormatRegistryMember> factory_registry;
};

#endif /* A55DE0FE_7EFC_4365_AF11_991CF97A3683 */
