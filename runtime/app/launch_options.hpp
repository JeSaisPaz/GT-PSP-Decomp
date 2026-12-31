// Launch contract 1, --builtin and --settings, shared by
// gt_play, gt_headless and gt_native: the flags, the save scope, the disc and memory stick mounts
// and the mods.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "mod/mod_host.hpp"
#include "mod/save_scope.hpp"

namespace gt::app {

struct LaunchOptions {
    std::filesystem::path elf = "build/EBOOT.dec.BIN";
    std::filesystem::path game = "ISO/Gran Turismo.iso";
    std::string log;        // the host's default unless --log
    std::string ge_backend; // "exact" or "gpu"; empty without --ge-backend
    std::uint32_t scale = 2;
    bool scale_given = false;
    bool fullscreen = false;
    std::filesystem::path controls = "controls.ini";
    std::filesystem::path settings; // gt.settings; empty without --settings
    std::optional<std::uint32_t> anisotropy; // GPU renderer, 1..16
    std::optional<std::uint32_t> fps;        // GPU renderer: pictures a second, 0 = the game's own
    std::optional<std::uint32_t> upscale_textures; // GPU renderer: 0 off, 1 text and 2D images, 2 all
    std::optional<std::uint32_t> hd_art;           // GPU renderer: the game's own drawings, 0 off, 1 on
    std::filesystem::path hd_textures; // GPU renderer: an HD texture pack (zip or folder); empty without
    std::filesystem::path hd_tracks;   // GPU renderer: the joined HD tracks store (index.tsv inside); empty without
    std::string gpu; // GPU renderer: part of the graphics card's name; empty picks the fastest kind
    std::uint32_t psp_language = 1; // PSP system language: 1 English, 2 French, 3 Spanish, 4 German, 5 Italian, 6 Dutch,
                                    // 7 Portuguese, 8 Russian; the launcher offers the first three
    std::filesystem::path builtin_dir;
    std::filesystem::path music_dir;  // the player's own music
    std::filesystem::path car_portrait; // --car-portrait OUT.png: write a picture of `car` and end (car_portrait.hpp)
    std::string car = "r34_gtr_v_99.00";
    gt::mod::ProfileLaunchArgs profile;
    gt::save::SaveScopeFlags save;
    // The game as the launcher starts it: the main menu's second page and what is on it (runtime/mod/parts). The
    // recompiled game and the tools that compare with the disc's go without.
    bool parts = false;
    std::filesystem::path made_dir;   // --made-dir: the cars the launcher painted for mods' liveries
    std::filesystem::path tracks_dir; // --tracks-dir: the race tracks the launcher made for mods
    std::filesystem::path mods_list;  // --mods-list: what the launcher wrote for the Mods page
    // A profile with mods: their scripts and table patches load, and the natives they report
    // through are installed.
    bool mods_active() const { return save.mods_enabled || save.profile_id != "vanilla"; }
};

// Reads the contract's flags from argv. argv[0] and every other argument go to *host_argv in order;
// the host parses those and rejects what it does not know.
bool parse_launch_args(int argc, char **argv, LaunchOptions *out, std::vector<char *> *host_argv,
                       std::string *error);

// Mounts disc0:, umd0: and ms0: on gt::core::g_vfs with the built-in directory and the profile's file
// mods and table patches on top, and sets the PSP language the HLE reports. A vanilla launch keeps
// `memstick` as the stick; a modded one gets its own save directory (gt::save::SaveScope).
bool mount_game(const LaunchOptions &options, const std::filesystem::path &memstick, std::string *error);

// The course's name as the game's race page shows it, in the player's language; `label` itself when it has none.
std::string course_name(const std::string &label);

// Exit status of a windowed run: 0 when the window was closed or the game exited, else 3.
int play_exit_status(const std::string &stop_reason);

} // namespace gt::app
