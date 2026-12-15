import os

def generate(
        class_prefix: str, 
        parent_class: str,
        registry_member_name: str,
        registry_member_path: str, 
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
    factory_registry.add(
      alias,
      std::make_unique<{registry_member_name}>(
        {registry_member_name}::generate<{class_prefix}_{class_name}_Generated>()));
  }}
"""

    body = f"""#include "{class_prefix}Factory.h"
#include "{registry_member_path}"
{includes}
#include <functional>
#include <string>

Registry<std::string, {registry_member_name}> {class_prefix}Factory::factory_registry;

auto {class_prefix}Factory::create(const std::string &name) 
    -> {parent_class} * {{

  if (!factory_registry.has(name)) {{
    throw std::runtime_error("Codec '" + name + "' not found in registry for factory ({class_prefix}).");
  }}

  auto member = factory_registry.get(name).create();
  auto caster = static_cast<{parent_class}*>(member);

  return caster;

}}

auto {class_prefix}Factory::registry()
    -> const Registry<std::string, {registry_member_name}> & {{

  return factory_registry;
}}

auto {class_prefix}Factory::initialize() -> void {{
  if (!factory_registry.empty()) {{
    factory_registry.clear();
  }}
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
