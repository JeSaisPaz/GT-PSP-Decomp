// B2 runtime mod host: resolved profile -> sandbox + VFS overrides + merged table patches.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "mod/profile.hpp"
#include "mod/sandbox.hpp"
#include "mod/tables/merge.hpp"
#include "vfs/vfs.hpp"

namespace gt::mod {

struct ModHostOptions {
  // Directory containing specdb.json and xml-list.json (default: schemas/patches).
  std::filesystem::path schema_dir = "schemas/patches";
  // Directory that receives generated overrides via write_vfs_overrides
  // (<root>/<generated_mod_name>/GT.VOL/<path>). Empty disables materialising them.
  std::filesystem::path generated_root;
  std::string generated_mod_name = "gtmod-merged";
  // Game data root for sandbox reads and base table lookup.
  std::filesystem::path game_root = "extracted/vol";
  std::filesystem::path profile_data_root;
  std::filesystem::path vanilla_save_root;
  // Optional explicit vanilla table reader; otherwise extracted/vol (and
  // game_root) files are used.
  std::function<bool(const std::string&, std::vector<uint8_t>*)> read_base;
  std::filesystem::path made_dir;  // of the cars the launcher painted
  std::filesystem::path tracks_dir;  // of the tracks the launcher made
  std::vector<tables::Course> known_courses;  // remembered beside the save (courses.hpp)
};

// The tracks of the mods that the launcher has made: for tracks/<track>.gttrack of a mod, <mod>.<track>.txt in
// `tracks_dir` names the folder there that counts. A track without one is not there this time (the launcher said why).
std::vector<tables::Course> made_courses(const std::filesystem::path& tracks_dir, const std::vector<ProfileMod>& mods,
                                         const std::function<void(const std::string&)>& log);

// A file of a mod by its relative path: from the mod's folder, else from what was converted for it. False for a path
// that leaves them.
bool read_mod_asset(const ProfileMod& mod, const std::string& rel, std::vector<std::uint8_t>* out);

// The folder in `made_dir` of the car the launcher painted for a livery of a mod: <mod>.<livery>.txt there names it
// (rust/launcher liveries.rs). Empty when there is no such car.
std::filesystem::path made_car_folder(const std::filesystem::path& made_dir, const std::string& mod, const std::string& livery);

class ModHost {
 public:
  ModHost();
  ModHost(const ModHost&) = delete;
  ModHost& operator=(const ModHost&) = delete;
  ModHost(ModHost&&) = default;
  ModHost& operator=(ModHost&&) = default;

  bool load(const Profile& profile, const ModHostOptions& options, std::string* error = nullptr);
  bool load_file(const std::filesystem::path& resolved_profile_path, const ModHostOptions& options,
                 std::string* error = nullptr);

  // Apply the profile to VFS: ordered mod dirs (mod GT.VOL overrides) followed
  // by generated merged table overrides (highest precedence). Empty profile
  // clears overrides, matching vanilla.
  // `extra` files win over the mods' own and their patches (mod/script_mods.hpp).
  void apply_to_vfs(gt::vfs::Vfs& vfs, std::vector<gt::vfs::Vfs::ModOverride> extra = {}) const;

  const Profile& profile() const { return profile_; }
  const Sandbox& sandbox() const { return sandbox_; }
  const tables::MergeResult& merge() const { return merge_; }
  const std::vector<tables::Course>& courses() const { return courses_; }
  const std::vector<std::filesystem::path>& ordered_mod_dirs() const { return ordered_mod_dirs_; }
  const std::vector<gt::vfs::Vfs::ModOverride>& overrides() const { return overrides_; }
  const std::filesystem::path& generated_overrides_path() const { return generated_overrides_path_; }
  bool loaded() const { return loaded_; }

 private:
  Profile profile_;
  Sandbox sandbox_;
  tables::MergeResult merge_;
  std::vector<std::filesystem::path> ordered_mod_dirs_;
  std::vector<gt::vfs::Vfs::ModOverride> overrides_;
  std::filesystem::path generated_overrides_path_;
  std::vector<tables::Course> courses_;
  std::vector<std::string> track_warnings_;
  bool loaded_ = false;
};

// Reads a vanilla table path from `extracted/vol` or a directory game root
// (game_root/<path>). Returns false if absent.
std::function<bool(const std::string&, std::vector<uint8_t>*)> make_volume_base_reader(
    const std::filesystem::path& game_root);

struct ProfileLaunchArgs {
  std::string profile_id = "vanilla";
  std::filesystem::path resolved_profile;
  bool mods_enabled = false;
};

// Parse runtime launch args for the resolved profile. Supports both C16's
// `--profile <id> --profile-resolved <path> [--mods-enabled]` and B2's
// `--profile <resolved.json>` form. Writes a save-scope-compatible argument
// vector (resolved profile path removed, --profile always a valid id) to
// *save_args when provided. Other arguments are copied unchanged.
bool parse_profile_launch_args(const std::vector<std::string>& args, ProfileLaunchArgs* out,
                               std::vector<std::string>* save_args = nullptr,
                               std::string* error = nullptr);

}  // namespace gt::mod
