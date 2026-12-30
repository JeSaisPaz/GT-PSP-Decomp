// Where each mod's package lies, by mod id: gtts:sound plays the files in its sounds/ folder.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <vector>
#include <map>
#include <string>

namespace gt::sound {
inline std::map<std::string, std::filesystem::path>& packages() {
  static std::map<std::string, std::filesystem::path> all;
  return all;
}
// What the launcher converted from the player's disc for a mod, by mod id.
inline std::map<std::string, std::filesystem::path>& converted() {
  static std::map<std::string, std::filesystem::path> all;
  return all;
}
// A file of a mod by its relative path; a converted one stands in for a file the mod does not have (read_mod_asset).
inline std::filesystem::path mod_file(const std::string& mod, const std::string& file) {
  const auto package = packages().find(mod), made = converted().find(mod);
  std::filesystem::path own = package != packages().end() ? package->second / std::filesystem::path(file) : std::filesystem::path();
  std::error_code ec;
  return made == converted().end() || std::filesystem::exists(own, ec) ? own : made->second / std::filesystem::path(file);
}
// The player's own music: a folder `music` in the data folder (--music-dir).
inline std::filesystem::path& music_dir() {
  static std::filesystem::path dir;
  return dir;
}
// Reads a file of the game's GT.VOL; false when there is none. Set at the start of the game.
inline std::function<bool(const std::string&, std::vector<std::uint8_t>*)>& disc() {
  static std::function<bool(const std::string&, std::vector<std::uint8_t>*)> read;
  return read;
}
// The game's music by the names gtts:sound's tracks() gives it, "<group>:<number>": its file on the disc.
const std::map<std::string, std::string>& game_tracks();
}  // namespace gt::sound
