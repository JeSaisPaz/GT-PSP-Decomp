// Profile-scoped save isolation (C5). MIT licensed.
#include "mod/save_scope.hpp"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <system_error>

namespace gt::save {
namespace fs = std::filesystem;

namespace {

bool valid_profile_id(const std::string& id) {
  if (id.empty() || id.size() > 64) return false;
  auto ok = [](unsigned char c) {
    return std::isalnum(c) || c == '_' || c == '-' || c == '.';
  };
  for (unsigned char c : id) {
    if (!ok(c)) return false;
  }
  return id != "." && id != "..";
}

fs::path normalized_abs(const fs::path& p) {
  std::error_code ec;
  fs::path abs = fs::absolute(p, ec);
  if (ec) abs = p;
  fs::path weak = fs::weakly_canonical(abs, ec);
  return (ec ? abs : weak).lexically_normal();
}

bool is_within(const fs::path& child, const fs::path& parent) {
  auto c = child.begin();
  auto p = parent.begin();
  for (; p != parent.end(); ++p, ++c) {
    if (p->empty()) continue;
    if (c == child.end() || *c != *p) return false;
  }
  return true;
}

}  // namespace

SaveScope SaveScope::vanilla(fs::path standard_memstick_root) {
  SaveScope s;
  s.vanilla_root_ = std::move(standard_memstick_root);
  s.root_ = s.vanilla_root_;
  s.profile_id_ = "vanilla";
  s.mods_enabled_ = false;
  s.uses_vanilla_root_ = true;
  return s;
}

bool SaveScope::from_launch(fs::path standard_memstick_root,
                            std::string profile_id,
                            std::optional<fs::path> save_dir,
                            bool mods_enabled,
                            SaveScope* out,
                            std::string* error) {
  auto fail = [&](std::string msg) {
    if (error) *error = std::move(msg);
    return false;
  };
  if (!out) return fail("null SaveScope output");
  if (profile_id.empty()) profile_id = "vanilla";
  if (!valid_profile_id(profile_id)) {
    return fail("invalid profile id '" + profile_id + "' (allowed: [A-Za-z0-9_.-]{1,64})");
  }
  const fs::path vanilla_norm = normalized_abs(standard_memstick_root);
  fs::path root;
  if (save_dir) {
    root = *save_dir;
  } else if (profile_id == "vanilla" && !mods_enabled) {
    root = standard_memstick_root;
  } else {
    const std::string dir_id = (profile_id == "vanilla") ? "modded" : profile_id;
    // Profiles live as siblings of the vanilla memstick root, never inside it.
    root = standard_memstick_root.parent_path() / "profiles" / dir_id / "memstick";
  }
  const fs::path root_norm = normalized_abs(root);
  if (mods_enabled) {
    // A modded profile may never overlap the vanilla memstick tree or the
    // vanilla SAVEDATA directory (nor be an ancestor of it).
    const fs::path vanilla_save_norm = normalized_abs(vanilla_norm / "PSP" / "SAVEDATA");
    if (root_norm == vanilla_norm || root_norm == vanilla_save_norm ||
        is_within(root_norm, vanilla_norm) || is_within(vanilla_norm, root_norm) ||
        is_within(vanilla_save_norm, root_norm)) {
      return fail("modded save directory overlaps the vanilla save location: " + root.string());
    }
  }
  SaveScope s;
  s.vanilla_root_ = standard_memstick_root;
  s.root_ = root;
  s.profile_id_ = profile_id;
  s.mods_enabled_ = mods_enabled;
  s.uses_vanilla_root_ = normalized_abs(root) == vanilla_norm;
  *out = s;
  return true;
}

fs::path SaveScope::save_dir() const { return root_ / "PSP" / "SAVEDATA"; }

fs::path SaveScope::vanilla_save_dir() const {
  return vanilla_root_ / "PSP" / "SAVEDATA";
}

fs::path SaveScope::sidecar_path() const { return save_dir() / "gt_extended_save.json"; }

bool SaveScope::ensure(std::string* error) const {
  std::error_code ec;
  // For a modded profile create only the scoped directory tree. For vanilla
  // scope the standard memstick SAVEDATA directory is allowed to exist.
  const fs::path target = save_dir();
  fs::create_directories(target, ec);
  if (ec) {
    if (error) *error = "cannot create save directory " + target.string() + ": " + ec.message();
    return false;
  }
  return true;
}

bool SaveScope::resolve_ms0(std::string_view psp_path, fs::path* out, std::string* error) const {
  auto fail = [&](std::string msg) {
    if (error) *error = std::move(msg);
    return false;
  };
  if (!out) return fail("null output path");
  if (psp_path.empty()) return fail("empty path");
  std::string s(psp_path);
  std::string device;
  size_t colon = s.find(':');
  if (colon == std::string::npos) return fail("path has no device: " + s);
  device = s.substr(0, colon);
  std::transform(device.begin(), device.end(), device.begin(), [](unsigned char c) { return std::tolower(c); });
  if (device != "ms0") return fail("path is not on ms0:; " + s);
  std::string rest = s.substr(colon + 1);
  if (rest.find('\0') != std::string::npos) return fail("NUL in path");
  for (char& c : rest) if (c == '\\') c = '/';
  fs::path rel;
  size_t i = 0;
  while (i < rest.size()) {
    size_t j = rest.find('/', i);
    if (j == std::string::npos) j = rest.size();
    std::string part = rest.substr(i, j - i);
    i = j + 1;
    if (part.empty() || part == ".") continue;
    if (part == "..") return fail("path traversal is forbidden: " + s);
    if (part.find(':') != std::string::npos) return fail("colon in path component: " + s);
    rel /= part;
  }
  fs::path candidate = (root_ / rel).lexically_normal();
  const fs::path root_norm = normalized_abs(root_);
  const fs::path cand_norm = normalized_abs(candidate);
  if (!is_within(cand_norm, root_norm)) return fail("path escapes save scope: " + s);
  *out = std::move(candidate);
  return true;
}

bool parse_save_scope_flags(const std::vector<std::string>& args,
                            SaveScopeFlags* out,
                            std::string* error) {
  if (!out) {
    if (error) *error = "null flag output";
    return false;
  }
  SaveScopeFlags f;
  for (size_t i = 0; i < args.size(); ++i) {
    const std::string& a = args[i];
    if (a == "--profile") {
      if (i + 1 >= args.size()) {
        if (error) *error = "--profile requires a value";
        return false;
      }
      f.profile_id = args[++i];
      if (!valid_profile_id(f.profile_id)) {
        if (error) *error = "invalid profile id '" + f.profile_id + "'";
        return false;
      }
    } else if (a == "--save-dir") {
      if (i + 1 >= args.size()) {
        if (error) *error = "--save-dir requires a value";
        return false;
      }
      f.save_dir = fs::path(args[++i]);
    } else if (a == "--mods" || a == "--mods-enabled") {
      f.mods_enabled = true;
    }
  }
  *out = std::move(f);
  return true;
}

}  // namespace gt::save
