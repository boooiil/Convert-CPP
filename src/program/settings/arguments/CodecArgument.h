#ifndef A5C7CC30_F815_4EB0_9CB8_092A035DDAC1
#define A5C7CC30_F815_4EB0_9CB8_092A035DDAC1

#include "src/program/ffmpeg/codecs/CodecFactory.h"
#include "src/program/settings/arguments/BaseArgument.h"
#include "src/utils/StringUtils.h"
#include "src/utils/logging/Logger.h"

template <CodecFactory::CodecFactories factory>
class CodecArgument : public BaseArgument<std::string> {
public:
  CodecArgument(std::string _helpMessage, std::string _flag,
                std::string _longFlag, std::string _typeDescriptor,
                std::string data)
      : BaseArgument<std::string>(_helpMessage, _flag, _longFlag,
                                  _typeDescriptor, data) {};

  ~CodecArgument(void) {};

  void parse(std::string argument) override {

    std::string codec = StringUtils::toLowerCase(argument);

    if (argument.empty()) {
      this->setErrored(true);
    } else if (CodecFactory::has<factory>(codec)) {
      this->value = codec;
    } else {
      this->setErrored(true);
      Logger::log(Logger::ERROR, "Not a valid codec:", argument, "for factory",
                  CodecFactory::factory_name<factory>());
    }
  }

  virtual const std::string toString(void) const override {
    return this->value;
  }

  virtual const bool hasData(void) const override {
    return !this->value.empty();
  };

private:
};

#endif /* A5C7CC30_F815_4EB0_9CB8_092A035DDAC1 */
