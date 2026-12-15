#ifndef D9461F42_F467_4CF4_A615_3F8F97CEDF6E
#define D9461F42_F467_4CF4_A615_3F8F97CEDF6E

#include "BaseMediaFormat.h"
#include <functional>
#include <set>
#include <string>

struct MediaFormatRegistryMember {
  std::function<BaseMediaFormat *()> create;
  std::function<const std::string()> get_name;
  std::function<const std::set<std::string>()> get_aliases;

  template <typename T> static MediaFormatRegistryMember generate() {
    return MediaFormatRegistryMember{T::create, T::get_name_static,
                                     T::get_aliases_static};
  }
};

#endif /* D9461F42_F467_4CF4_A615_3F8F97CEDF6E */
