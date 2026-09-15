#ifndef DBFAFB3A_71D0_4953_BB99_DAACB4B97333
#define DBFAFB3A_71D0_4953_BB99_DAACB4B97333

#include <set>
#include <string>

// TODO: do i even need this class?
class BaseCodec {
public:
  virtual ~BaseCodec() = default;
  BaseCodec() = default;

  virtual auto getName() const -> const std::string { return "BaseCodec"; };
  virtual auto getCommonName() const -> const std::string {
    return "BaseCodec";
  };
  virtual auto getDisplayName() const -> const std::string {
    return "Base Codec";
  };
  virtual auto getAliases() const -> const std::set<std::string> { return {}; };
  virtual auto isHardware() const -> bool { return false; }

private:
};

#endif /* DBFAFB3A_71D0_4953_BB99_DAACB4B97333 */
