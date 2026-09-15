import os
import json
from typing import TypedDict, Dict, List

class VideoCodecDefaults(TypedDict):
    runningPreset: str
    runningLevel: str
    runningTune: str

class VideoCodec(TypedDict):
    defaults: VideoCodecDefaults
    name: str
    displayName: str
    commonName: str
    controlRateFlag: str
    isHardware: bool
    aliases: List[str]
    supportedPresets: List[str]
    supportedLevels: List[str]
    supportedTunes: List[str]

VideoCodecs = Dict[str, VideoCodec]

def generate(source: str, destination: str):
    """
    Populates the destination directory with video codec information
    from the source file.

    Args:
        source (str): The path to the source video codecs json.
        destination (str): The path to the destination directory.
    """
    with open(source) as file:
        data: VideoCodecs = json.load(file)

    for key, value in data.items():

        class_name: str = key.upper()
        defaults: VideoCodecDefaults = value['defaults']

        aliases = ", ".join([f'"{alias}"' for alias in value['aliases']])
        supportedPresets = ", ".join([f'"{preset}"' for preset in value['supportedPresets']])
        supportedLevels = ", ".join([f'"{level}"' for level in value['supportedLevels']])
        supportedTunes = ", ".join([f'Tunes_N::{tune}' for tune in value['supportedTunes']])
        
        if 'isHardware' not in value.keys():
            value['isHardware'] = "false"
        else:
            value['isHardware'] = f"{value['isHardware']}".lower()

        if 'commonName' not in value.keys():
            value['commonName'] = value['name']

        body: str = f"""#ifndef VIDEO_CODEC_{class_name}_GENERATED_H
#define VIDEO_CODEC_{class_name}_GENERATED_H

#include "src/program/ffmpeg/codecs/video/BaseVideoCodec.h"
#include <set>
#include <string>
#include <vector>

class VideoCodec_{class_name}_Generated : public BaseVideoCodec {{
 public:
    VideoCodec_{class_name}_Generated(std::string runningPreset = "{defaults['runningPreset']}",
                     std::string runningLevel = "{defaults['runningLevel']}",
                     Tunes_N::Tunes runningTune = Tunes_N::{defaults['runningTune']}):
                     BaseVideoCodec(runningPreset, runningLevel, runningTune) {{}};
    
    static auto get_name_static() -> const std::string {{ return "{value['name']}"; }};
    static auto get_display_name_static() -> const std::string {{ return "{value['displayName']}"; }};
    static auto get_aliases_static() -> const std::set<std::string> {{ return {{{aliases}}}; }};
    static auto is_hardware() -> const bool {{ return {value['isHardware']}; }};
    static auto create() -> VideoCodec_{class_name}_Generated* {{
        return new VideoCodec_{class_name}_Generated(
                    "{defaults['runningPreset']}",
                    "{defaults['runningLevel']}",
                    Tunes_N::{defaults['runningTune']});
    }}
    static auto get_common_name_static() -> const std::string {{ return "{value['commonName']}"; }};

    auto getName() const -> const std::string override {{ return VideoCodec_{class_name}_Generated::get_name_static(); }};
    auto getDisplayName() const -> const std::string override {{ return VideoCodec_{class_name}_Generated::get_display_name_static(); }};
    auto getAliases() const -> const std::set<std::string> override {{ return VideoCodec_{class_name}_Generated::get_aliases_static(); }};
    auto isHardware() const -> bool override {{ return VideoCodec_{class_name}_Generated::is_hardware(); }};
    auto getCommonName() const -> const std::string override {{ return VideoCodec_{class_name}_Generated::get_common_name_static(); }};
    
    auto controlRateFlag() const -> const std::string override {{ return "{value['controlRateFlag']}"; }};
    auto supportedPresets() const -> const std::vector<std::string> override {{ return {{{supportedPresets}}}; }};
    auto supportedLevels() const -> const std::vector<std::string> override {{ return {{{supportedLevels}}}; }};
    auto supportedTunes() const -> const std::vector<Tunes_N::Tunes> override {{ return {{{supportedTunes}}}; }};
    
    auto fallbackPreset() const -> const std::string override {{ return "{defaults['runningPreset']}"; }};
    auto fallbackLevel() const -> const std::string override {{ return "{defaults['runningLevel']}"; }};
    auto fallbackTune() const -> const Tunes_N::Tunes override {{ return Tunes_N::{defaults['runningTune']}; }};
}};

#endif // VIDEO_CODEC_{class_name}_GENERATED_H
"""
        
        # check if the file exists
        if (not os.path.exists(os.path.join(destination, f"VideoCodec_{class_name}_Generated.h"))):
            with open(os.path.join(destination, f"VideoCodec_{class_name}_Generated.h"), "w") as out_file:
                out_file.write(body)

            print(f"Video Codec: {value['name']}... Created.")
        else:
            with open(os.path.join(destination, f"VideoCodec_{class_name}_Generated.h"), "r") as existing_file:
                existing_content = existing_file.read()
            if existing_content != body:
                with open(os.path.join(destination, f"VideoCodec_{class_name}_Generated.h"), "w") as out_file:
                    out_file.write(body)
                print(f"Video Codec: {value['name']}... Updated.")
            #else:
            #    print(f"Video Codec: {value['name']}... Skipped (up to date).")

    return data
