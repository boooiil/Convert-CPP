#ifndef BASE_ARGUMENT_H
#define BASE_ARGUMENT_H

#include <cassert>
#include <string>

#include "../../../utils/logging/Logger.h"
#include "GenericArgument.h"

template <typename T> class BaseArgument : public GenericArgument {
public:
  // using value_type = T;

  BaseArgument(std::string _helpMessage, std::string _flag,
               std::string _longFlag, std::string _typeDescriptor, T data)
      : GenericArgument(), helpMessage(_helpMessage), flag(_flag),
        longFlag(_longFlag), typeDescriptor(_typeDescriptor),
        value(std::move(data)) {
    LOG_DEBUG(Logger::Priority::INFO, "Creating BaseArgument with flag: " +
                                          _flag + ", longFlag: " + _longFlag +
                                          ", helpMessage: " + _helpMessage);
    assert(_flag[0] == '-');
    assert(_longFlag[0] == '-');
  }

  ~BaseArgument(void) {}

  virtual const T &get(void) const { return value; };
  virtual void set(T provided) { value = std::move(provided); };

  virtual std::string getHelpMessage(void) const override {
    return helpMessage;
  };
  virtual std::string getLongFlag(void) const override { return longFlag; };
  virtual std::string getFlag(void) const override { return flag; };
  virtual std::string getTypeDescriptor(void) const override {
    return typeDescriptor;
  }

  virtual operator const T &(void) const { return value; };

protected:
  /// @brief Help message for the argument.
  std::string helpMessage;
  std::string flag;
  std::string longFlag;
  std::string typeDescriptor;
  /// @brief Value of provided argument.
  T value;
};

#endif // BASE_ARGUMENT_H