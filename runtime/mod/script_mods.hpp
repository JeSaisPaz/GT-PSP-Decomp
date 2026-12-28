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
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "mod/page_files.hpp"
#include "mod/profile.hpp"
#include "vfs/vfs.hpp"

namespace gt::mod {

inline constexpr std::size_t kScriptSlots = 32;  // of mods; the parts of the game have theirs before them

// The compiled mod script `adc` as slot `slot` takes it (module "gtmod<slot>"), with `source` as the name
// of its source file. Empty with `error` set when it cannot run. `trusted` skips the allow list. A script read again
// gets a `generation` above 0, so that its names are none of the old one's.
std::vector<std::uint8_t> prepare_mod_script(std::span<const std::uint8_t> adc, std::size_t slot,
                                             bool trusted, const std::string& source, std::string& error,
                                             unsigned generation = 0);

// The gtts scripts the loader requires at the start, in order; null past the last.
const char* library_script(std::size_t i);

// The files that make the game run the mods' scripts, as volume paths; with `parts` those of the game written as mods
// are (runtime/mod/parts), too. Empty when no script can run, so that game stays as it is. `log` gets one line per script. `read` reads the disc's volume,
// for the pages mods open (page_files.hpp); without it none opens.
std::vector<gt::vfs::Vfs::ModOverride> script_overrides(const std::vector<ProfileMod>& mods,
                                                        const std::function<void(const std::string&)>& log,
                                                        const ReadVolume& read = {}, bool parts = false);

// Reading a mod again while the game runs (the test connection's `reload`). Set before script_overrides() where there
// is a connection: it then notes what a reload cannot read again, to say when a restart is needed.
inline bool g_mods_may_reload = false;

// The answer of a reload, once the game has done it: "ok ..." or "error: ...".
using ReloadAnswer = std::function<std::optional<std::string>()>;
// Reads the scripts, pictures and texts of the mod `id` again (its sounds are read when next played) and hands the new
// files to `put` (Vfs::put_aside). The old one is then cleared away as a stopped mod is, and the library runs the new one
// (core.reload, host_core.cpp). Saved data stays. A script that cannot run leaves the mod off. When the mod's files in
// pictures/replace or sounds/replace changed, `replaced` gets all mods of the game to read theirs again (replace.hpp).
ReloadAnswer reload_mod(const std::string& id, const std::function<void(const std::string&)>& log,
                        const std::function<bool(const std::string&, const std::vector<std::uint8_t>&)>& put,
                        const std::function<void(const std::vector<ProfileMod>&)>& replaced = {});
// For the library: [mod, slot...] to run again, empty when there is nothing; then that it ran.
std::vector<int> take_reload();
void reload_done(int mod);

}  // namespace gt::mod
