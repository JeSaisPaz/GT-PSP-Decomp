// Where each mod's package lies, by mod id: gtts:sound plays the files in its sounds/ folder.
#pragma once

#include <filesystem>
#include <map>
#include <string>

namespace gt::sound {
inline std::map<std::string, std::filesystem::path>& packages() {
  static std::map<std::string, std::filesystem::path> all;
  return all;
}
}  // namespace gt::sound
