// B2: resolved profile loader (`profile.resolved.json`).
#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace gt::mod {

struct ProfileScriptPatch {
  std::string target;
  std::string level;       // module | function | method
  std::string class_name;  // optional
  std::string symbol;      // optional
  std::string script;
  std::string export_name;
};

struct ProfileRawHook {
  std::string function;
  std::string mode;        // before | after | replace
  std::string script;
  std::string export_name;
};

struct ProfileMod {
  std::string id;
  std::string name;
  std::string version;
  std::string path;
  std::string converted;  // tracks the launcher converted from the player's disc for this mod, "" without any
  uint32_t order = 0;
  bool is_unsafe = false;
  bool enhancement = false;
  std::vector<std::string> permissions;
  std::vector<std::string> scripts;
  std::vector<std::string> patches;
  std::vector<ProfileScriptPatch> script_patches;
  std::vector<ProfileRawHook> raw_hooks;
  std::vector<std::string> recipes;
  std::string data_dir;
};

class Profile {
 public:
  uint32_t version = 1;
  std::string game;
  std::string api_version;
  std::vector<ProfileMod> mods;  // sorted by order (load order)
  // New cars and brands that do not have the number their id gives (rust/gtcore car_numbers.rs).
  std::map<std::string, std::uint32_t> car_numbers, brand_numbers;

  static constexpr uint32_t kProfileVersion = 1;
  static constexpr const char* kGameId = "UCES01245@2.00";
  static constexpr const char* kApiVersion =
#include "../../api/gtts-version.inc"
      ;

  // Load and validate a resolved profile JSON file. On failure returns false
  // and sets *error; on success mods are in deterministic load order.
  static bool load_file(const std::filesystem::path& path, Profile* out,
                        std::string* error = nullptr);
  static bool load_json(std::string_view json, Profile* out,
                        std::string* error = nullptr);

  bool empty() const { return mods.empty(); }
  const ProfileMod* find_mod(std::string_view id) const;
  ProfileMod* find_mod(std::string_view id);
};

}  // namespace gt::mod
