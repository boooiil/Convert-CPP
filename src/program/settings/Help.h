#ifndef HELP_H
#define HELP_H

#include "src/program/child/media/format/BaseMediaFormat.h"
#include "src/program/child/media/format/MediaFormatFactory.h"
#include "src/program/child/media/format/MediaFormatRegistryMember.h"
#include "src/program/context/Arguments.h"
#include "src/program/registry/Registry.h"
#include "src/program/settings/arguments/GenericArgument.h"
#include "src/program/settings/enums/Command_N.h"
#include "src/utils/ListUtils.h"
#include "src/utils/NumberUtils.h"
#include "src/utils/logging/Logger.h"

#include <memory>
#include <string>
#include <vector>

// NOLINTBEGIN(modernize-return-braced-init-list)
inline auto tab(int spaces) -> std::string {
  return std::string(spaces * 2, ' ');
}
// NOLINTEND(modernize-return-braced-init-list)

class Help {
public:
  static void print(Arguments &arguments) {

    const Registry<Command_N::Command, GenericArgument> &registry =
        arguments.argumentRegistry;

    std::cout << "Usage: convert [options]\n\n  Options:\n";

    for (std::reference_wrapper<const GenericArgument> &arg :
         registry.values()) {
      std::cout << std::left << "    " << std::setw(10) << arg.get().getFlag()
                << std::setw(18) << arg.get().getLongFlag() << std::setw(22)
                << arg.get().getTypeDescriptor() << arg.get().getHelpMessage()
                << std::endl;
    }

    std::cout << "\nResolutions:" << std::endl;

    for (auto &key : MediaFormatFactory::registry().keySet()) {

      auto member = MediaFormatFactory::registry().get(key);

      // guard against duplicate entries
      if (key != member.get_name()) {
        LOG(Logger::INFO, key, member.get_name());
        continue;
      }

      std::unique_ptr<BaseMediaFormat> format(member.create());

      std::vector<std::string> crop =
          ListUtils::splitv(format->get_crop_string(), ":");
      int pad = 10;
      int crop_width = std::stoi(crop[0]);
      int crop_height = std::stoi(crop[1]);
      int gcd = std::gcd(crop_width, crop_height);

      std::cout << tab(1) << "[" + format->getName() + "]" << std::endl;
      std::cout << std::left << tab(2) << std::setw(pad)
                << "CRF:" << format->get_crf() << std::endl;
      std::cout << std::left << tab(2) << std::setw(pad) << "BITRATE:"
                << NumberUtils::formatNumber(format->get_bitrate_constant(),
                                             2) +
                       "M"
                << std::endl;
      std::cout << std::left << tab(2) << std::setw(pad) << "MIN:"
                << NumberUtils::formatNumber(format->get_bitrate_min(), 2) + "M"
                << std::endl;
      std::cout << std::left << tab(2) << std::setw(pad) << "MAX:"
                << NumberUtils::formatNumber(format->get_bitrate_max(), 2) + "M"
                << std::endl;
      std::cout << std::left << tab(2) << std::setw(pad) << "RES:"
                << std::to_string(format->get_width()) + ":" +
                       std::to_string(format->get_height())
                << std::endl;
      std::cout << std::left << tab(2) << std::setw(pad)
                << "CROP:" << format->get_crop_string() << " " << "("
                << (crop_width / gcd) << ":" << (crop_height / gcd) << ")"
                << std::endl;
      std::cout << std::endl;
    }
  };
};

#endif // HELP_H