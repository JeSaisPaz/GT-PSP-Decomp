// What mods replace of the game's own: pictures/replace/<key>.png, which the GPU renderer shows in place of the
// game's picture of that key (ge/hdtex.hpp), and sounds/replace/<name>.ogg|wav for the game's menu sounds and music,
// by the names of gtts:sound ("ok", "menu-0" for the track "menu:0"). Of two mods the later one wins.
#pragma once

#include <cstddef>
#include <filesystem>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "ge/hdtex.hpp"
#include "mod/profile.hpp"

namespace gt::mod {

// The limits of rust/gtcore/src/picture.rs and sound.rs, which gtmod and the Workshop's scan apply.
inline constexpr std::size_t kReplacePictureBytes = std::size_t{8} << 20;  // one file

struct Replaced {
  std::vector<gt::ge::Replacement> pictures;
  std::map<std::string, std::filesystem::path> sounds;  // by name
};
// What `mods`, in load order, bring; of the files not taken and of those over an earlier mod's, `log` is told.
Replaced find_replacements(const std::vector<ProfileMod>& mods, const std::function<void(const std::string&)>& log);

// The game plays these in place of its own from now on (core hooks); a second call replaces what the first set. Its
// music and effects are read from its disc (sound/sound_packages.hpp disc()).
void replace_sounds(const std::map<std::string, std::filesystem::path>& sounds,
                    const std::function<void(const std::string&)>& log);
// The mod's file in place of the game's music file `file` ("sound_gt/track/0156.at3"), or null.
const std::filesystem::path* replaced_track(const std::string& file);

// What find_replacements found, for the renderer.
std::vector<gt::ge::Replacement>& replaced_pictures();

}  // namespace gt::mod
