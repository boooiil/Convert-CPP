import os
import json
from typing import TypedDict, Dict, List

class AudioCodecDefaults(TypedDict):
    channel: int
    sampleRate: int
    bitDepth: int

class AudioCodec(TypedDict):
    defaults: AudioCodecDefaults
    name: str
    displayName: str
    commonName: str
    aliases: List[str]
    supportedChannels: List[int]
    supportedSampleRates: List[int]
    supportedBitDepths: List[int]
    isHardware: str

AudioCodecs = Dict[str, AudioCodec]


def generate(source: str, destination: str) :
    """
    Populates the destination directory with audio codec information
    from the source file and returns the AudioCodecs.

    Args:
        source (str): The path to the source audio codecs json.
        destination (str): The path to the destination directory.
    
    Returns:
    """
    with open(source) as file:
        data: AudioCodecs = json.load(file)

    for key, value in data.items():

        class_name: str = value['name'].upper()
        defaults: AudioCodecDefaults = value['defaults']
        j: str = ", "

        aliases = j.join([f'"{alias}"' for alias in value['aliases']])
        supportedChannels = j.join([str(n) for n in value['supportedChannels']])
        supportedSampleRates = j.join([str(n) for n in value['supportedSampleRates']])
        supportedBitDepths = j.join([f'"{n}"' for n in value['supportedBitDepths']])

        if 'isHardware' not in value.keys():
            value['isHardware'] = "false"
        else:
            value['isHardware'] = f"{value['isHardware']}".lower()

        if 'commonName' not in value.keys():
            value['commonName'] = value['name']

        body: str = f"""#ifndef AUDIO_CODEC_{class_name}_GENERATED_H
#define AUDIO_CODEC_{class_name}_GENERATED_H

#include "src/program/ffmpeg/codecs/audio/BaseAudioCodec.h"
#include <set>
#include <string>
#include <vector>

class AudioCodec_{class_name}_Generated : public BaseAudioCodec {{
 public:
  AudioCodec_{class_name}_Generated(int channel = {defaults['channel']},
                 int sampleRate = {defaults['sampleRate']},
                 std::string bitDepth = "{defaults['bitDepth']}"):
                 BaseAudioCodec(channel, sampleRate, bitDepth) {{}};

  static auto get_name_static() -> const std::string {{ return "{value['name']}"; }};
  static auto get_display_name_static() -> const std::string {{ return "{value['displayName']}"; }};
  static auto get_aliases_static() -> const std::set<std::string> {{ return {{{aliases}}}; }};
  static auto is_hardware() -> const bool {{ return {value['isHardware']}; }};  
  static auto create() -> AudioCodec_{class_name}_Generated* {{
      return new AudioCodec_{class_name}_Generated(
                  {defaults['channel']},
                  {defaults['sampleRate']},
                  "{defaults['bitDepth']}");
  }}
    static auto get_common_name_static() -> const std::string {{ return "{value['commonName']}"; }};

  auto getName() const -> const std::string override {{ return AudioCodec_{class_name}_Generated::get_name_static(); }};
  auto getDisplayName() const -> const std::string override {{ return AudioCodec_{class_name}_Generated::get_display_name_static(); }};
  auto getAliases() const -> const std::set<std::string> override {{ return AudioCodec_{class_name}_Generated::get_aliases_static(); }};
  auto isHardware() const -> bool override {{ return AudioCodec_{class_name}_Generated::is_hardware(); }};
    auto getCommonName() const -> const std::string override {{ return AudioCodec_{class_name}_Generated::get_common_name_static(); }};
   
  auto supportedChannels() const -> const std::vector<int> override {{ return {{{supportedChannels}}}; }};
  auto supportedSampleRates() const -> const std::vector<int> override {{ return {{{supportedSampleRates}}}; }};
  auto supportedBitDepths() const -> const std::vector<std::string> override {{ return {{{supportedBitDepths}}}; }};

  auto fallbackChannel() const -> const int override {{ return {defaults['channel']}; }};
  auto fallbackSampleRate() const -> const int override {{ return {defaults['sampleRate']}; }};
  auto fallbackBitDepth() const -> const std::string override {{ return "{defaults['bitDepth']}"; }};

}};

#endif // AUDIO_CODEC_{class_name}_GENERATED_H"""

        # check if the file exists
        if (not os.path.exists(os.path.join(destination, f"AudioCodec_{class_name}_Generated.h"))):
            with open(os.path.join(destination, f"AudioCodec_{class_name}_Generated.h"), "w") as out_file:
                out_file.write(body)
            
            print(f"Audio Codec: {value['name']}... Created.")
        else:
            with open(os.path.join(destination, f"AudioCodec_{class_name}_Generated.h"), "r") as existing_file:
                existing_content = existing_file.read()
            if existing_content != body:
                with open(os.path.join(destination, f"AudioCodec_{class_name}_Generated.h"), "w") as out_file:
                    out_file.write(body)
                print(f"Audio Codec: {value['name']}... Updated.")
            #else:
            #    print(f"Audio Codec: {value['name']}... Skipped (up to date).")

    return data
