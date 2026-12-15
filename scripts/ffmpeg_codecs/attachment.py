import os
import json
from typing import TypedDict, Dict, List

# class AttachmentDefaults(TypedDict):
#     pass

class Attachment(TypedDict):
    # defaults: AttachmentDefaults
    name: str
    displayName: str
    commonName: str
    aliases: List[str]
    isHardware: str

Attachments = Dict[str, Attachment]

def generate(source: str, destination: str) :
    """
    Populates the destination directory with attachment information
    from the source file and returns the Attachments.

    Args:
        source (str): The path to the source attachments json.
        destination (str): The path to the destination directory.
    
    Returns:
    """
    with open(source) as file:
        data: Attachments = json.load(file)

    for key, value in data.items():

        class_name: str = key.upper()
        j: str = ", "

        aliases = j.join([f'"{alias}"' for alias in value['aliases']])
                
        if 'isHardware' not in value.keys():
            value['isHardware'] = "false"
        else:
            value['isHardware'] = f"{value['isHardware']}".lower()

        if 'commonName' not in value.keys():
            value['commonName'] = value['name']

        body: str = f"""#ifndef ATTACHMENT_{class_name}_GENERATED_H
#define ATTACHMENT_{class_name}_GENERATED_H

#include "src/program/ffmpeg/codecs/attachment/BaseAttachment.h"
#include <set>
#include <string>

class Attachment_{class_name}_Generated : public BaseAttachment {{
 public:
  Attachment_{class_name}_Generated():
                 BaseAttachment() {{}};

  static auto get_name_static() -> const std::string {{ return "{value['name']}"; }};
  static auto get_display_name_static() -> const std::string {{ return "{value['displayName']}"; }};
  static auto get_aliases_static() -> const std::set<std::string> {{ return {{{aliases}}}; }};
  static auto is_hardware() -> const bool {{ return {value['isHardware']}; }};  
  static auto create() -> Attachment_{class_name}_Generated* {{
      return new Attachment_{class_name}_Generated();
  }}
    static auto get_common_name_static() -> const std::string {{ return "{value['commonName']}"; }};

  auto getName() const -> const std::string override {{ return Attachment_{class_name}_Generated::get_name_static(); }};
  auto getDisplayName() const -> const std::string override {{ return Attachment_{class_name}_Generated::get_display_name_static(); }};
  auto getAliases() const -> const std::set<std::string> override {{ return Attachment_{class_name}_Generated::get_aliases_static(); }};
  auto isHardware() const -> bool override {{ return Attachment_{class_name}_Generated::is_hardware(); }};
    auto getCommonName() const -> const std::string override {{ return Attachment_{class_name}_Generated::get_common_name_static(); }};

    
}};

#endif // ATTACHMENT_{class_name}_GENERATED_H"""

        # check if the file exists
        if (not os.path.exists(os.path.join(destination, f"Attachment_{class_name}_Generated.h"))):
            with open(os.path.join(destination, f"Attachment_{class_name}_Generated.h"), "w") as out_file:
                out_file.write(body)
            
            print(f"Attachment: {class_name}... Created.")
        else:
            with open(os.path.join(destination, f"Attachment_{class_name}_Generated.h"), "r") as existing_file:
                existing_content = existing_file.read()
            if existing_content != body:
                with open(os.path.join(destination, f"Attachment_{class_name}_Generated.h"), "w") as out_file:
                    out_file.write(body)
                print(f"Attachment: {class_name}... Updated.")
            #else:
            #    print(f"Attachment: {class_name}... Skipped (up to date).")

    return data
