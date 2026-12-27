// GTTS script mods in the game's own script VM. Each mod's compiled script goes to one of the slots
// the loader (runtime/mod/gtts/loader.ts) reads; the loader takes the place of the config script
// the game requires at boot.
//
// A script runs in the game's VM, where every native the game's scripts use is in reach, so it is
// checked first and anything this code does not understand rejects it: it may use the gtts
// functions that exist, its own names and the members of kMembers. Unsafe mods, which the launcher
// only resolves after the player agreed, are checked for form alone.
#pragma once

#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

#include "mod/profile.hpp"
#include "vfs/vfs.hpp"

namespace gt::mod {

inline constexpr std::size_t kScriptSlots = 8;

// The compiled mod script `adc` as slot `slot` takes it (module "gtmod<slot>"), with `source` as the name
// of its source file. Empty with `error` set when it cannot run. `trusted` skips the allow list.
std::vector<std::uint8_t> prepare_mod_script(std::span<const std::uint8_t> adc, std::size_t slot,
                                             bool trusted, const std::string& source, std::string& error);

// The files that make the game run the mods' scripts, as volume paths. Empty when no script can
// run, so a game without script mods stays as it is. `log` gets one line per script.
std::vector<gt::vfs::Vfs::ModOverride> script_overrides(const std::vector<ProfileMod>& mods,
                                                        const std::function<void(const std::string&)>& log);

}  // namespace gt::mod
