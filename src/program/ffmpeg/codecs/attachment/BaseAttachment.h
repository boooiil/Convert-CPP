#ifndef E22A1483_AF8A_4C83_A7FF_85A71F530D51
#define E22A1483_AF8A_4C83_A7FF_85A71F530D51

#include "src/program/ffmpeg/codecs/BaseCodec.h"
#include "src/utils/logging/Logger.h"
#include <set>
#include <string>
#include <vector>

class BaseAttachment : public BaseCodec {
public:
  virtual ~BaseAttachment() = default;
  BaseAttachment() {};

  auto getName() const -> const std::string override {
    return "BaseAttachment";
  };
  auto getDisplayName() const -> const std::string override {
    return "Base Attachment";
  };
  auto getAliases() const -> const std::set<std::string> override {
    return {};
  };
  auto getCommonName() const -> const std::string override {
    return "BaseAttachment";
  }

  void setIndex(const int &idx) { this->index = idx; }
  const int getIndex() const { return this->index; }

  void setMapIndex(const int &idx) { this->mapIndex = idx; }
  const int getMapIndex() const { return this->mapIndex; }

  auto buildFFmpegArgument() const -> const std::vector<std::string> {

    std::vector<std::string> result;

    int att_index = this->getIndex();
    int att_map_index = this->getMapIndex();

    LOG_DEBUG(Logger::Priority::INFO, "Attachment index [", att_index,
              "] mapped at [", att_map_index, "] using attachment (",
              this->getName(), ")");

    result.push_back("-map 0:t:" + std::to_string(att_map_index));
    result.push_back("-c:t:" + std::to_string(att_index) + " copy");

    return result;
  };

private:
  int index;
  int mapIndex;
};

#endif /* E22A1483_AF8A_4C83_A7FF_85A71F530D51 */
