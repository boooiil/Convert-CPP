import os

def generate(
        class_prefix: str, 
        parent_class: str, 
        data: list[str], 
        destination: str):
    """
    Generates a factory implementation file in the destination directory.

    Args:
        class_prefix (str): The prefix for the class names.
        parent_class (str): The parent class type for the factory.
        data (List[str]): The codec data.
        destination (str): The path to the destination directory.
    """
    includes: str = ""
    initBody: str = ""

    for key in data:
        class_name: str = key.upper()
        includes += f'#include "{class_prefix}_{class_name}_Generated.h"\n'
        initBody += f"""
  for (auto &alias : {class_prefix}_{class_name}_Generated::get_aliases_static()) {{
    codec_registry.add(
      alias,
      std::make_unique<CodecRegistryMember>(CodecRegistryMember {{
        {class_prefix}_{class_name}_Generated::is_hardware,
        {class_prefix}_{class_name}_Generated::create,
        {class_prefix}_{class_name}_Generated::get_name_static,
        {class_prefix}_{class_name}_Generated::get_common_name_static,
        {class_prefix}_{class_name}_Generated::get_display_name_static,
        {class_prefix}_{class_name}_Generated::get_aliases_static,
      }}));
  }}
"""

    body = f"""#include "{class_prefix}Factory.h"
#include "../CodecRegistryMember.h"
{includes}
#include <functional>
#include <string>

Registry<std::string, CodecRegistryMember> {class_prefix}Factory::codec_registry;

auto {class_prefix}Factory::create(const std::string &name) 
    -> {parent_class} * {{
  if (codec_registry.empty()) {{
    initialize();
  }}

  if (!codec_registry.has(name)) {{
    throw std::runtime_error("Codec '" + name + "' not found in registry.");
  }}

  auto codec = codec_registry.get(name).create();
  auto cast_codec = static_cast<{parent_class}*>(codec);

  return cast_codec;

}}

auto {class_prefix}Factory::registry()
    -> const Registry<std::string, CodecRegistryMember> & {{
  if (codec_registry.empty()) {{
    initialize();
  }}

  return codec_registry;
}}

auto {class_prefix}Factory::initialize() -> void {{
{initBody}
}}"""

    if (not os.path.exists(os.path.join(destination, f"{class_prefix}Factory.cpp"))):
        with open(os.path.join(destination, f"{class_prefix}Factory.cpp"), "w") as out_file:
            out_file.write(body)
            print(f"{class_prefix}Factory.cpp... Created.")
    else:
        with open(os.path.join(destination, f"{class_prefix}Factory.cpp"), "r") as existing_file:
            existing_content = existing_file.read()
        if existing_content != body:
            with open(os.path.join(destination, f"{class_prefix}Factory.cpp"), "w") as out_file:
                out_file.write(body)
            print(f"{class_prefix}Factory.cpp... Updated.")
        #else:
        #    print(f"{class_prefix}Factory.cpp... Skipped (up to date).")
