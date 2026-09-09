#ifndef DBFAFB3A_71D0_4953_BB99_DAACB4B97333
#define DBFAFB3A_71D0_4953_BB99_DAACB4B97333

#include <set>
#include <string>

class BaseCodec {
public:
  virtual ~BaseCodec() = default;
  BaseCodec() = default;

  virtual auto getName() const -> const std::string { return "BaseCodec"; };
  virtual auto getDisplayName() const -> const std::string {
    return "Base Codec";
  };
  virtual auto getAliases() const -> const std::set<std::string> { return {}; };

private:
};

#endif /* DBFAFB3A_71D0_4953_BB99_DAACB4B97333 */
