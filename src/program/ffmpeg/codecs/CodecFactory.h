#ifndef E1C5A778_FE8E_42E1_9307_9AEADBB42CB9
#define E1C5A778_FE8E_42E1_9307_9AEADBB42CB9

#include "src/program/ffmpeg/codecs/CodecRegistryMember.h"
#include "src/program/ffmpeg/codecs/attachment/AttachmentFactory.h"
#include "src/program/ffmpeg/codecs/attachment/BaseAttachment.h"
#include "src/program/ffmpeg/codecs/audio/AudioCodecFactory.h"
#include "src/program/ffmpeg/codecs/audio/BaseAudioCodec.h"
#include "src/program/ffmpeg/codecs/container/BaseContainer.h"
#include "src/program/ffmpeg/codecs/container/ContainerFactory.h"
#include "src/program/ffmpeg/codecs/subtitle/BaseSubtitleCodec.h"
#include "src/program/ffmpeg/codecs/subtitle/SubtitleCodecFactory.h"
#include "src/program/ffmpeg/codecs/video/BaseVideoCodec.h"
#include "src/program/ffmpeg/codecs/video/VideoCodecFactory.h"
#include "src/utils/logging/Logger.h"
#include <concepts>
#include <string>

template <typename T>
concept FactoryLike = requires(const std::string &codec) {
  { T::create(codec) };
  { T::has(codec) } -> std::convertible_to<bool>;
  {
    T::getCodecRegistryMember(codec)
  } -> std::same_as<const CodecRegistryMember &>;
  { T::registry() };
};

class CodecFactory {
public:
  enum Factories { AUDIO = 0, ATTACHMENT, CONTAINER, SUBTITLE, VIDEO };
  template <Factories factory> struct FactoryTraits;
  struct Creator {
    std::string codec;

    template <typename T> operator T() const { return build<T>(codec); }
  };

  template <Factories factory,
            FactoryLike Factory = typename FactoryTraits<factory>::type>
  static auto create(const std::string &codec) {
    return Factory::create(codec);
  }

  static Creator create(const std::string &codec) { return Creator{codec}; }

  template <Factories factory,
            FactoryLike Factory = typename FactoryTraits<factory>::type>
  static bool has(const std::string &codec) {
    auto &registry = Factory::registry();
    auto keySet = registry.keySet();
    auto values = registry.values();

    return Factory::has(codec);
  }

  template <Factories factory,
            FactoryLike Factory = typename FactoryTraits<factory>::type>
  static const CodecRegistryMember &get(const std::string &codec) {
    return Factory::getCodecRegistryMember(codec);
  }

  template <Factories factory,
            FactoryLike Factory = typename FactoryTraits<factory>::type>
  static bool isHardware(const std::string &codec) {
    return Factory::has(codec)
               ? Factory::getCodecRegistryMember(codec).isHardware()
               : false;
  }

  template <Factories factory,
            FactoryLike Factory = typename FactoryTraits<factory>::type>
  static std::string factory_name() {
    return typeid(Factory).name();
  }

  static void initialize() {
    AudioCodecFactory::initialize();
    LOG_DEBUG(Logger::INFO, "Initialized Audio Factory with (",
              AudioCodecFactory::registry().size(), ") members.");
    AttachmentFactory::initialize();
    LOG_DEBUG(Logger::INFO, "Initialized Attachment Factory with (",
              AttachmentFactory::registry().size(), ") members.");
    ContainerFactory::initialize();
    LOG_DEBUG(Logger::INFO, "Initialized Container Factory with (",
              ContainerFactory::registry().size(), ") members.");
    SubtitleCodecFactory::initialize();
    LOG_DEBUG(Logger::INFO, "Initialized Subtitle Factory with (",
              SubtitleCodecFactory::registry().size(), ") members.");
    VideoCodecFactory::initialize();
    LOG_DEBUG(Logger::INFO, "Initialized Video Factory with (",
              VideoCodecFactory::registry().size(), ") members.");
  }

private:
  template <typename T> static T build(const std::string &codec) {
    if constexpr (std::same_as<T, BaseAttachment *>) {
      return AttachmentFactory::create(codec);
    } else if constexpr (std::same_as<T, BaseAudioCodec *>) {
      return AudioCodecFactory::create(codec);
    } else if constexpr (std::same_as<T, BaseContainer *>) {
      return ContainerFactory::create(codec);
    } else if constexpr (std::same_as<T, BaseSubtitleCodec *>) {
      return SubtitleCodecFactory::create(codec);
    } else if constexpr (std::same_as<T, BaseVideoCodec *>) {
      return VideoCodecFactory::create(codec);
    }
  }
};

template <> struct CodecFactory::FactoryTraits<CodecFactory::Factories::AUDIO> {
  using type = AudioCodecFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::Factories::ATTACHMENT> {
  using type = AttachmentFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::Factories::CONTAINER> {
  using type = ContainerFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::Factories::SUBTITLE> {
  using type = SubtitleCodecFactory;
};
template <> struct CodecFactory::FactoryTraits<CodecFactory::Factories::VIDEO> {
  using type = VideoCodecFactory;
};

#endif /* E1C5A778_FE8E_42E1_9307_9AEADBB42CB9 */
