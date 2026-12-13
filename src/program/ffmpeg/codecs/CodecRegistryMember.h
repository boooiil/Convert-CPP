#ifndef D4D06600_6A3C_41F8_9635_8280C14A5290
#define D4D06600_6A3C_41F8_9635_8280C14A5290

#include "src/program/ffmpeg/codecs/BaseCodec.h"
#include <functional>
#include <set>
#include <string>

struct CodecRegistryMember {
  std::function<bool()> isHardware;
  std::function<BaseCodec *()> create;
  std::function<const std::string()> get_name_static;
  std::function<const std::string()> get_common_name_static;
  std::function<const std::string()> get_display_name_static;
  std::function<const std::set<std::string>()> get_aliases_static;

  template <typename T> static CodecRegistryMember generate() {
    return CodecRegistryMember{
        T::is_hardware,
        T::create,
        T::get_name_static,
        T::get_common_name_static,
        T::get_display_name_static,
        T::get_aliases_static,
    };
  }
};

#endif /* D4D06600_6A3C_41F8_9635_8280C14A5290 */
