#ifndef D6E5385B_68E0_4D6F_87FD_5ADA60F29C0B
#define D6E5385B_68E0_4D6F_87FD_5ADA60F29C0B

#include <string>
#include <vector>

#include "BaseArgument.h"
#include "src/program/ffmpeg/codecs/CodecFactory.h"
#include "src/utils/ListUtils.h"
#include "src/utils/StringUtils.h"
#include "src/utils/logging/Logger.h"

template <CodecFactory::CodecFactories factory>
class VectorCodecArgument : public BaseArgument<std::vector<std::string>> {
public:
  VectorCodecArgument(std::string _helpMessage, std::string _flag,
                      std::string _longFlag, std::string _typeDescriptor,
                      std::vector<std::string> data)
      : BaseArgument<std::vector<std::string>>(_helpMessage, _flag, _longFlag,
                                               _typeDescriptor, data) {};

  ~VectorCodecArgument(void) {};

  void parse(std::string argument) override {
    if (argument.empty()) {
      LOG_DEBUG(Logger::Priority::INFO, typeid(this).name(),
                "argument was empty");
      this->setErrored(true);
      return;
    }

    const std::string &lowercase_arg = StringUtils::toLowerCase(argument);

    for (std::string index : ListUtils::splitv(lowercase_arg, ",")) {
      if (index.empty()) {
        this->setErrored(true);
      } else if (CodecFactory::has<factory>(index)) {
        this->value.push_back(index);
      } else {
        Logger::log(Logger::ERROR,
                    "Unknown codec for type: ", typeid(factory).name(), index);
        this->setErrored(true);
        break;
      }
    }
  };

  // Convert the vector to a string representation
  const std::string toString(void) const override {
    std::string result = "[";
    for (const std::string &val : this->value) {
      result += val;
      result += ", ";
    }
    if (!this->value.empty()) {
      result.pop_back(); // Remove last space
      result.pop_back(); // Remove last comma
    }
    result += "]";
    return result;
  }

  const bool hasData(void) const override { return !this->value.empty(); }
};

#endif /* D6E5385B_68E0_4D6F_87FD_5ADA60F29C0B */
