import os
import json
from typing import TypedDict, Dict, List

class ContainerDefaults(TypedDict):
    audioCodec: str
    subtitleCodec: str
    videoCodec: str

class Container(TypedDict):
    defaults: ContainerDefaults
    name: str
    displayName: str
    commonName: str
    aliases: List[str]
    supportedAudioCodecs: List[str]
    supportedSubtitleCodecs: List[str]
    supportedVideoCodecs: List[str]
    supportedAttachments: List[str]
    isHardware: str

Containers = Dict[str, Container]


def generate(source: str, destination: str):
    """
    Populates the destination directory with container information
    from the source file.

    Args:
        source (str): The path to the source containers json.
        destination (str): The path to the destination directory.
    """
    with open(source) as file:
        data: Containers = json.load(file)

    for key, value in data.items():

        class_name: str = value['name'].upper()
        defaults: ContainerDefaults = value['defaults']

        aliases = ", ".join([f'"{alias}"' for alias in value['aliases']])
        supportedAudioCodecs = ", ".join([f'"{codec}"' for codec in value['supportedAudioCodecs']])
        supportedSubtitleCodecs = ", ".join([f'"{codec}"' for codec in value['supportedSubtitleCodecs']])
        supportedVideoCodecs = ", ".join([f'"{codec}"' for codec in value['supportedVideoCodecs']])
        supportedAttachments = ", ".join([f'"{codec}"' for codec in value['supportedAttachments']])

        if 'isHardware' not in value.keys():
            value['isHardware'] = "false"
        else:
            value['isHardware'] = f"{value['isHardware']}".lower()

        if 'commonName' not in value.keys():
            value['commonName'] = value['name']

        body: str = f"""#ifndef CONTAINER_{class_name}_GENERATED_H
#define CONTAINER_{class_name}_GENERATED_H

#include "src/program/ffmpeg/codecs/container/BaseContainer.h"
#include <vector>
#include <string>

class Container_{class_name}_Generated : public BaseContainer {{
public:

    static auto get_name_static() -> const std::string {{ return "{value['name']}"; }};
    static auto get_display_name_static() -> const std::string {{ return "{value['displayName']}"; }};
    static auto get_aliases_static() -> const std::set<std::string> {{ return {{{aliases}}}; }};
    static auto is_hardware() -> const bool {{ return {value['isHardware']}; }};
    static auto create() -> Container_{class_name}_Generated* {{
        return new Container_{class_name}_Generated();
    }}
    static auto get_common_name_static() -> const std::string {{ return "{value['commonName']}"; }};

    auto getName() const -> const std::string override {{ return Container_{class_name}_Generated::get_name_static(); }};
    auto getDisplayName() const -> const std::string override {{ return Container_{class_name}_Generated::get_display_name_static(); }};
    auto getAliases() const -> const std::set<std::string> override {{ return Container_{class_name}_Generated::get_aliases_static(); }};
    auto isHardware() const -> bool override {{ return Container_{class_name}_Generated::is_hardware(); }};
    auto getCommonName() const -> const std::string override {{ return Container_{class_name}_Generated::get_common_name_static(); }};
   
    auto supportedAudioCodecs() const -> const std::vector<std::string> override {{
        return {{{supportedAudioCodecs}}};
    }}

    auto supportedSubtitleCodecs() const -> const std::vector<std::string> override {{
        return {{{supportedSubtitleCodecs}}};
    }}

    auto supportedVideoCodecs() const -> const std::vector<std::string> override {{
        return {{{supportedVideoCodecs}}};
    }}

    auto supportedAttachments() const -> const std::vector<std::string> override {{
        return {{{supportedAttachments}}};
    }}

    auto fallbackAudioCodec() const -> const std::string override {{
        return "{defaults['audioCodec']}";
    }}

    auto fallbackSubtitleCodec() const -> const std::string override {{
        return "{defaults['subtitleCodec']}";
    }}

    auto fallbackVideoCodec() const -> const std::string override {{
        return "{defaults['videoCodec']}";
    }}
}};

#endif // CONTAINER_{class_name}_GENERATED_H
"""

        # check if the file exists
        if (not os.path.exists(os.path.join(destination, f"Container_{class_name}_Generated.h"))):
            with open(os.path.join(destination, f"Container_{class_name}_Generated.h"), "w") as out_file:
                out_file.write(body)

            print(f"Container: {value['name']}... Created.")
        else:
            with open(os.path.join(destination, f"Container_{class_name}_Generated.h"), "r") as existing_file:
                existing_content = existing_file.read()
            if existing_content != body:
                with open(os.path.join(destination, f"Container_{class_name}_Generated.h"), "w") as out_file:
                    out_file.write(body)
                print(f"Container: {value['name']}... Updated.")
            #else:
            #    print(f"Container: {value['name']}... Skipped (up to date).")

    return data
