#ifndef E22A1483_AF8A_4C83_A7FF_85A71F530D51
#define E22A1483_AF8A_4C83_A7FF_85A71F530D51

#include "src/program/ffmpeg/codecs/BaseCodec.h"
#include <set>
#include <string>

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

private:
  int index;
  int mapIndex;
};

#endif /* E22A1483_AF8A_4C83_A7FF_85A71F530D51 */
