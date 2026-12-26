// B2: per-mod file sandbox (script file operations).
#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

#include "mod/profile.hpp"

namespace gt::mod {

struct SandboxReport {
  std::string mod_id;
  std::string kind;
  std::string path;
  std::string message;
};

class Sandbox {
 public:
  struct ResolveResult {
    bool ok = false;
    bool unrestricted = false;
    std::string code;
    std::string message;
    std::filesystem::path path;
  };

  Sandbox(std::filesystem::path game_root,
          std::filesystem::path profile_data_root,
          std::filesystem::path vanilla_save_root,
          std::vector<ProfileMod> mods);

  // Binding permission check: declared permissions only; unsafe bindings also
  // require unsafe=true. Reports are recorded for unrestricted grants.
  bool check_permission(std::string_view mod_id, std::string_view permission,
                        bool binding_unsafe, std::string* code = nullptr,
                        std::string* message = nullptr) const;

  bool has_permission(std::string_view mod_id, std::string_view permission) const;
  bool is_unsafe(std::string_view mod_id) const;
  bool allows_unrestricted(std::string_view mod_id, std::string_view permission) const;

  // Script file operations. Only mods declaring the `fs` permission pass;
  // unsafe+fs mods are unrestricted (and reported); other fs mods are confined
  // to read own mod folder + game data and write own data_dir. Undeclared
  // permission is denied (permission_missing).
  ResolveResult resolve_read(std::string_view mod_id, std::string_view path) const;
  ResolveResult resolve_write(std::string_view mod_id, std::string_view path) const;
  ResolveResult read_file(std::string_view mod_id, std::string_view path, std::string* out) const;
  ResolveResult write_file(std::string_view mod_id, std::string_view path, std::string_view data) const;
  ResolveResult list_dir(std::string_view mod_id, std::string_view path,
                         std::vector<std::string>* names) const;

  const std::vector<SandboxReport>& reports() const { return reports_; }
  std::filesystem::path data_dir_for(std::string_view mod_id) const;
  const std::filesystem::path& game_root() const { return game_root_; }
  const std::filesystem::path& vanilla_save_root() const { return vanilla_save_root_; }

 private:
  const ProfileMod* find(std::string_view id) const;
  bool parse_relative(std::string_view raw, std::filesystem::path* out,
                      bool allow_absolute, std::string* err) const;
  ResolveResult read_resolve(std::string_view mod_id, std::string_view path, bool report) const;
  ResolveResult write_resolve(std::string_view mod_id, std::string_view path, bool report) const;
  bool path_within(const std::filesystem::path& child, const std::filesystem::path& root) const;

  std::filesystem::path game_root_;
  std::filesystem::path profile_data_root_;
  std::filesystem::path vanilla_save_root_;
  std::vector<ProfileMod> mods_;
  mutable std::vector<SandboxReport> reports_;
};

}  // namespace gt::mod
