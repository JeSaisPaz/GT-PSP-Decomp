// Profile-scoped save isolation (C5): computes the per-profile ms0: root and
// sidecar locations so modded profiles can never open/write vanilla saves.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gt::save {

struct SaveScope {
  std::filesystem::path vanilla_root_;
  std::filesystem::path root_;
  std::string profile_id_ = "vanilla";
  bool mods_enabled_ = false;
  bool uses_vanilla_root_ = false;

  // Canonical vanilla-compatible scope using the standard memstick root.
  static SaveScope vanilla(std::filesystem::path standard_memstick_root);

  // Build from launch settings. `mods_enabled` forces a distinct profile root
  // (never the vanilla root); `save_dir` is the `--save-dir` override.
  // Returns false with an error for invalid profile ids or a modded root that
  // overlaps the vanilla save location.
  static bool from_launch(std::filesystem::path standard_memstick_root,
                          std::string profile_id,
                          std::optional<std::filesystem::path> save_dir,
                          bool mods_enabled,
                          SaveScope* out,
                          std::string* error = nullptr);

  const std::filesystem::path& vanilla_root() const { return vanilla_root_; }
  const std::filesystem::path& ms0_root() const { return root_; }
  const std::string& profile_id() const { return profile_id_; }
  bool mods_enabled() const { return mods_enabled_; }
  bool uses_vanilla_root() const { return uses_vanilla_root_; }

  // `<root>/PSP/SAVEDATA` — the game's save directory under this profile.
  std::filesystem::path save_dir() const;
  std::filesystem::path vanilla_save_dir() const;
  // Versioned extended-save sidecar next to the profile's saves.
  std::filesystem::path sidecar_path() const;

  // Create the scoped PSP/SAVEDATA directory (never touches the vanilla save
  // files during a modded run).
  bool ensure(std::string* error = nullptr) const;

  // Resolve a `ms0:` guest path under this scope's root. Rejects traversal,
  // NUL bytes and non-ms0 devices.
  bool resolve_ms0(std::string_view psp_path,
                   std::filesystem::path* out,
                   std::string* error = nullptr) const;
};

struct SaveScopeFlags {
  std::string profile_id = "vanilla";
  std::optional<std::filesystem::path> save_dir;
  bool mods_enabled = false;
};

// Parse only the save-related launch flags (`--profile <id>`, `--save-dir
// <dir>`, `--mods`/`--mods-enabled`). Other arguments are ignored so apps can
// share one parse pass.
bool parse_save_scope_flags(const std::vector<std::string>& args,
                            SaveScopeFlags* out,
                            std::string* error = nullptr);

}  // namespace gt::save
