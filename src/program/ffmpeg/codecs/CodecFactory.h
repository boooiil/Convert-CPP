#ifndef E1C5A778_FE8E_42E1_9307_9AEADBB42CB9
#define E1C5A778_FE8E_42E1_9307_9AEADBB42CB9

#include "src/program/ffmpeg/codecs/attachment/AttachmentFactory.h"
#include "src/program/ffmpeg/codecs/audio/AudioCodecFactory.h"
#include "src/program/ffmpeg/codecs/container/ContainerFactory.h"
#include "src/program/ffmpeg/codecs/subtitle/SubtitleCodecFactory.h"
#include "src/program/ffmpeg/codecs/video/VideoCodecFactory.h"
#include <string>

class CodecFactory {
public:
  enum CodecFactories { AUDIO = 0, ATTACHMENT, CONTAINER, SUBTITLE, VIDEO };
  template <CodecFactories factory> struct FactoryTraits;

  template <CodecFactories factory>
  static auto createFrom(const std::string &codec) {
    using Factory = typename FactoryTraits<factory>::type;
    return Factory::create(codec);
  }

  template <CodecFactories factory> static bool has(const std::string &codec) {
    using Factory = typename FactoryTraits<factory>::type;

    auto &registry = Factory::registry();
    auto keySet = registry.keySet();
    auto values = registry.values();

    return Factory::has(codec);
  }

  template <CodecFactories factory>
  static bool isHardware(const std::string &codec) {
    using Factory = typename FactoryTraits<factory>::type;

    return Factory::has(codec)
               ? Factory::getCodecRegistryMember(codec).isHardware()
               : false;
  }

  template <CodecFactories factory> static std::string factory_name() {
    using Factory = typename FactoryTraits<factory>::type;

    return typeid(Factory).name();
  }

private:
};

template <>
struct CodecFactory::FactoryTraits<CodecFactory::CodecFactories::AUDIO> {
  using type = AudioCodecFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::CodecFactories::ATTACHMENT> {
  using type = AttachmentFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::CodecFactories::CONTAINER> {
  using type = ContainerFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::CodecFactories::SUBTITLE> {
  using type = SubtitleCodecFactory;
};
template <>
struct CodecFactory::FactoryTraits<CodecFactory::CodecFactories::VIDEO> {
  using type = VideoCodecFactory;
};

#endif /* E1C5A778_FE8E_42E1_9307_9AEADBB42CB9 */
