import os
import sys
from ffmpeg_codecs import audio_codec, container, video_codec, subtitle_codec, factory, attachment
from format import media_format

if (len(sys.argv) != 2):
    print("Usage: python populate_ffmpeg_types.py <root_directory>")
    sys.exit()

root: str = sys.argv[1]

ffmpeg_path = os.path.join(root, "src", "program", "ffmpeg", "codecs")
ffmpeg_data_path = os.path.join(root, "scripts", "data", "ffmpeg_codecs")

media_format_path = os.path.join(root, "src", "program", "child", "media")
media_format_data_path = os.path.join(root, "scripts", "data", "format")

# Generate MediaFormats
mediaFormats = media_format.generate(
    os.path.join(media_format_data_path, "media_format.json"),
    os.path.join(media_format_path, "format")
)

# Generate Audio Codecs
audioCodecs = audio_codec.generate(
    os.path.join(ffmpeg_data_path, "audio_codecs.json"), 
    os.path.join(ffmpeg_path, "audio"))

# Generate Containers
containers = container.generate(
    os.path.join(ffmpeg_data_path, "containers.json"), 
    os.path.join(ffmpeg_path, "container"))

# Generate Video Codecs
videoCodecs = video_codec.generate(
    os.path.join(ffmpeg_data_path, "video_codecs.json"), 
    os.path.join(ffmpeg_path, "video"))

# Generate Subtitle Codecs
subtitleCodecs = subtitle_codec.generate(
    os.path.join(ffmpeg_data_path, "subtitle_codecs.json"), 
    os.path.join(ffmpeg_path, "subtitle"))

# Generate Attachments
attachment = attachment.generate(
    os.path.join(ffmpeg_data_path, "attachments.json"), 
    os.path.join(ffmpeg_path, "attachment"))

# Generate MediaFormat Factory
factory.generate(
    "MediaFormat",
    "BaseMediaFormat",
    "MediaFormatRegistryMember",
    "src/program/child/media/format/MediaFormatRegistryMember.h",
    list(mediaFormats.keys()),
    os.path.join(media_format_path, "format")
)

# Generate Audio Codec Factory
factory.generate(
    "AudioCodec", 
    "BaseAudioCodec",
    "CodecRegistryMember",
    "src/program/ffmpeg/codecs/CodecRegistryMember.h",
    list(audioCodecs.keys()), 
    os.path.join(ffmpeg_path, "audio")
)

# Generate Container Factory
factory.generate(
    "Container", 
    "BaseContainer",
    "CodecRegistryMember",
    "src/program/ffmpeg/codecs/CodecRegistryMember.h",
    list(containers.keys()), 
    os.path.join(ffmpeg_path, "container")
)

# Generate Video Codec Factory
factory.generate(
    "VideoCodec", 
    "BaseVideoCodec",
    "CodecRegistryMember",
    "src/program/ffmpeg/codecs/CodecRegistryMember.h",
    list(videoCodecs.keys()), 
    os.path.join(ffmpeg_path, "video")
)

# Generate Subtitle Codec Factory
factory.generate(
    "SubtitleCodec", 
    "BaseSubtitleCodec",
    "CodecRegistryMember",
    "src/program/ffmpeg/codecs/CodecRegistryMember.h",
    list(subtitleCodecs.keys()), 
    os.path.join(ffmpeg_path, "subtitle")
)

factory.generate(
    "Attachment", 
    "BaseAttachment",
    "CodecRegistryMember",
    "src/program/ffmpeg/codecs/CodecRegistryMember.h",
    list(attachment.keys()), 
    os.path.join(ffmpeg_path, "attachment")
)

print("Types OK.")