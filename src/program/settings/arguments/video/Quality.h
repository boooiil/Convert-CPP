#ifndef QUALITY_H
#define QUALITY_H

#include <memory>
#include <string>

#include "../../../../utils/RegexUtils.h"
#include "../BaseArgument.h"
#include "src/program/child/media/format/BaseMediaFormat.h"
#include "src/program/child/media/format/MediaFormatFactory.h"

class Quality : public BaseArgument<std::unique_ptr<BaseMediaFormat>> {
public:
  Quality(std::string _helpMessage, std::string _flag, std::string _longFlag,
          std::string _typeDescriptor, std::unique_ptr<BaseMediaFormat> data)
      : BaseArgument(_helpMessage, _flag, _longFlag, _typeDescriptor,
                     std::move(data)) {}

  ~Quality(void) {}

  void parse(std::string argument) override {
    // search if the provided string is a valid quality format
    if (MediaFormatFactory::has(argument)) {
      std::unique_ptr<BaseMediaFormat> mediaFormat(
          MediaFormatFactory::create(argument));

      this->value = std::move(mediaFormat);

    } else if (RegexUtils::isMatch(argument, "[0-9]+p.?")) {

      std::string numberPart = RegexUtils::getFirstMatch(argument, "[0-9]+");

      // Check if all characters in numberPart are digits
      for (char c : numberPart) {
        if (!std::isdigit(c)) {
          throw std::invalid_argument("Invalid quality format: " + argument +
                                      ". Not all numbers.");
        }
      }

      // MediaFormat custom = MediaFormat(argument, 24, 1.0f, 0.8f, 1.2f, 0, 0,
      //  std::string(""), std::string(""));

      LOG_DEBUG(Logger::Priority::INFO,
                "Creating custom quality format with name:", argument,
                "and number part:", numberPart);

      int height = std::stoi(numberPart);

      int width = (height * 16 + 8) / 9; // ceil(height * 16/9)
      width += width % 2;                // make even

      int cropHeight = (width * 5 + 11) / 12; // ceil(width / 2.4)
      cropHeight += cropHeight % 2;

      std::unique_ptr<BaseMediaFormat> custom(new BaseMediaFormat(
          24, 2, 1.6, 3, width, height, width, cropHeight, width, height));

      this->value = std::move(custom);
    } else {
      this->setErrored(true);
    }
  }

  const std::string toString(void) const override {
    return this->value->getName();
  }
  const bool hasData(void) const override { return this->value == nullptr; }
};

#endif // QUALITY_H