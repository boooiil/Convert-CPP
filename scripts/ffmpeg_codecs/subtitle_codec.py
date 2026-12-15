import os
import json
from typing import TypedDict, Dict, List

class SubtitleCodecDefaults(TypedDict):
    # Placeholder for future defaults
    pass

class SubtitleCodec(TypedDict):
    defaults: SubtitleCodecDefaults
    name: str
    displayName: str
    commonName: str
    arg: str
    aliases: List[str]
    isImage: bool
    isHardware: str

SubtitleCodecs = Dict[str, SubtitleCodec]


def generate(source: str, destination: str):
    """
    Populates the destination directory with subtitle codec information
    from the source file.

    Args:
        source (str): The path to the source subtitle codecs json.
        destination (str): The path to the destination directory.
    """
    with open(source) as file:
        data: SubtitleCodecs = json.load(file)

    for key, value in data.items():
        class_name: str = value['name'].upper()
        aliases = ", ".join([f'"{alias}"' for alias in value['aliases']])

        if 'isHardware' not in value.keys():
            value['isHardware'] = "false"
        else:
            value['isHardware'] = f"{value['isHardware']}".lower()

        if 'commonName' not in value.keys():
            value['commonName'] = value['name']

        body: str = f"""#ifndef SUBTITLE_CODEC_{class_name}_GENERATED_H
#define SUBTITLE_CODEC_{class_name}_GENERATED_H

#include "src/program/ffmpeg/codecs/subtitle/BaseSubtitleCodec.h"
#include <set>
#include <string>

class SubtitleCodec_{class_name}_Generated : public BaseSubtitleCodec {{
 public:
    SubtitleCodec_{class_name}_Generated() : BaseSubtitleCodec() {{}};
    
    static auto get_name_static() -> const std::string {{ return "{value['name']}"; }};
    static auto get_display_name_static() -> const std::string {{ return "{value['displayName']}"; }};
    static auto get_aliases_static() -> const std::set<std::string> {{ return {{{aliases}}}; }};
    static auto is_hardware() -> const bool {{ return {value['isHardware']}; }};  
    static auto create() -> SubtitleCodec_{class_name}_Generated* {{
        return new SubtitleCodec_{class_name}_Generated();
    }}
    static auto get_common_name_static() -> const std::string {{ return "{value['commonName']}"; }};
  
    auto getName() const -> const std::string override {{ return SubtitleCodec_{class_name}_Generated::get_name_static(); }};
    auto getDisplayName() const -> const std::string override {{ return SubtitleCodec_{class_name}_Generated::get_display_name_static(); }};
    auto getAliases() const -> const std::set<std::string> override {{ return SubtitleCodec_{class_name}_Generated::get_aliases_static(); }};
    auto isHardware() const -> bool override {{ return SubtitleCodec_{class_name}_Generated::is_hardware(); }};
    auto getCommonName() const -> const std::string override {{ return SubtitleCodec_{class_name}_Generated::get_common_name_static(); }};

    auto getArg() const -> const std::string override {{ return "{value['arg']}"; }};
    auto isImage() const -> const bool override {{ return {str(value['isImage']).lower()}; }};
}};
#endif // SUBTITLE_CODEC_{class_name}_GENERATED_H"""

        # check if the file exists
        if (not os.path.exists(os.path.join(destination, f"SubtitleCodec_{class_name}_Generated.h"))):
            with open(os.path.join(destination, f"SubtitleCodec_{class_name}_Generated.h"), "w") as out_file:
                out_file.write(body)

            print(f"Subtitle Codec: {value['name']}... Created.")
        else:
            with open(os.path.join(destination, f"SubtitleCodec_{class_name}_Generated.h"), "r") as existing_file:
                existing_content = existing_file.read()
            if existing_content != body:
                with open(os.path.join(destination, f"SubtitleCodec_{class_name}_Generated.h"), "w") as out_file:
                    out_file.write(body)
                print(f"Subtitle Codec: {value['name']}... Updated.")
            #else:
            #    print(f"Subtitle Codec: {value['name']}... Skipped (up to date).")

    return data