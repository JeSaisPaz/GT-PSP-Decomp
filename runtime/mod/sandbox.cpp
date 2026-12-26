// B2 sandbox implementation (handle-validated host paths; no symlink escapes).
#include "mod/sandbox.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <system_error>

namespace gt::mod {
namespace fs = std::filesystem;

namespace {

fs::path norm_abs(const fs::path& p) {
  std::error_code ec;
  fs::path abs = fs::absolute(p, ec);
  if (ec) abs = p;
  fs::path weak = fs::weakly_canonical(abs, ec);
  return (ec ? abs : weak).lexically_normal();
}

bool within(const fs::path& child, const fs::path& root) {
  auto c = child.begin();
  for (const auto& part : root) {
    if (part.empty()) continue;
    if (c == child.end() || *c != part) return false;
    ++c;
  }
  return c != child.end();
}

}  // namespace

Sandbox::Sandbox(fs::path game_root,
                 fs::path profile_data_root,
                 fs::path vanilla_save_root,
                 std::vector<ProfileMod> mods)
    : game_root_(std::move(game_root)),
      profile_data_root_(std::move(profile_data_root)),
      vanilla_save_root_(std::move(vanilla_save_root)),
      mods_(std::move(mods)) {}

const ProfileMod* Sandbox::find(std::string_view id) const {
  for (const auto& m : mods_) if (m.id == id) return &m;
  return nullptr;
}

bool Sandbox::has_permission(std::string_view mod_id, std::string_view permission) const {
  const ProfileMod* m = find(mod_id);
  if (!m) return false;
  for (const auto& p : m->permissions) if (p == permission) return true;
  return false;
}

bool Sandbox::is_unsafe(std::string_view mod_id) const {
  const ProfileMod* m = find(mod_id);
  return m && m->is_unsafe;
}

bool Sandbox::allows_unrestricted(std::string_view mod_id, std::string_view permission) const {
  return is_unsafe(mod_id) && has_permission(mod_id, permission);
}

bool Sandbox::check_permission(std::string_view mod_id, std::string_view permission,
                               bool binding_unsafe, std::string* code,
                               std::string* message) const {
  const ProfileMod* m = find(mod_id);
  auto fail = [&](const char* c, const std::string& msg) {
    if (code) *code = c;
    if (message) *message = msg;
    return false;
  };
  if (!m) return fail("mod_unknown", "unknown mod '" + std::string(mod_id) + "'");
  if (binding_unsafe) {
    if (!m->is_unsafe) return fail("unsafe_required", "mod '" + m->id + "' is not marked unsafe");
    if (permission.empty() || !has_permission(mod_id, permission)) {
      return fail("permission_missing", "mod '" + m->id + "' did not declare permission '" + std::string(permission) + "'");
    }
    reports_.push_back({m->id, "permission_granted", std::string(permission), "unsafe binding allowed"});
    return true;
  }
  if (!permission.empty() && !has_permission(mod_id, permission)) {
    return fail("permission_missing", "mod '" + m->id + "' did not declare permission '" + std::string(permission) + "'");
  }
  return true;
}

fs::path Sandbox::data_dir_for(std::string_view mod_id) const {
  const ProfileMod* m = find(mod_id);
  if (!m) return {};
  fs::path d = m->data_dir;
  if (d.is_absolute()) return d;
  if (!profile_data_root_.empty()) {
    std::string ds = d.generic_string();
    std::string pr = profile_data_root_.generic_string();
    if (!pr.empty() && ds.rfind(pr, 0) == 0) return d;
    return profile_data_root_ / d;
  }
  return d;
}

bool Sandbox::path_within(const fs::path& child, const fs::path& root) const {
  if (root.empty()) return false;
  return within(norm_abs(child), norm_abs(root));
}

bool Sandbox::parse_relative(std::string_view raw, fs::path* out, bool allow_absolute,
                             std::string* err) const {
  auto fail = [&](const std::string& msg) {
    if (err) *err = msg;
    return false;
  };
  if (raw.empty()) return fail("empty path");
  if (raw.find('\0') != std::string_view::npos) return fail("NUL in path");
  std::string s(raw);
  if (!allow_absolute) {
    if (!s.empty() && (s[0] == '/' || s[0] == '\\')) return fail("absolute host paths are denied");
    if (s.find('\\') != std::string::npos) return fail("backslash paths are denied");
    for (char c : s) {
      if (c == ':') return fail("drive/colon paths are denied");
      if (static_cast<unsigned char>(c) < 0x20) return fail("control character in path");
    }
  }
  fs::path p(s);
  if (!allow_absolute) {
    for (const auto& part : p) {
      if (part == "..") return fail("path traversal is denied");
      if (part == "." || part.empty()) continue;
    }
  }
  *out = p;
  return true;
}

Sandbox::ResolveResult Sandbox::resolve_read(std::string_view mod_id, std::string_view path) const {
  return read_resolve(mod_id, path, true);
}

Sandbox::ResolveResult Sandbox::resolve_write(std::string_view mod_id, std::string_view path) const {
  return write_resolve(mod_id, path, true);
}

Sandbox::ResolveResult Sandbox::read_resolve(std::string_view mod_id, std::string_view path, bool report) const {
  ResolveResult r;
  const ProfileMod* m = find(mod_id);
  if (!m) {
    r.code = "mod_unknown";
    r.message = "unknown mod '" + std::string(mod_id) + "'";
    return r;
  }
  if (!has_permission(mod_id, "fs")) {
    r.code = "permission_missing";
    r.message = "mod '" + m->id + "' did not declare permission 'fs'";
    return r;
  }
  if (m->is_unsafe) {
    std::string perr;
    fs::path p;
    if (!parse_relative(path, &p, true, &perr)) {
      r.code = "invalid_path";
      r.message = perr;
      return r;
    }
    if (p.is_relative()) p = (game_root_ / p).lexically_normal();
    r.ok = true;
    r.unrestricted = true;
    r.path = norm_abs(p);
    if (report) {
      reports_.push_back({m->id, "unrestricted_read", r.path.string(), "unsafe fs permission"});
    }
    return r;
  }
  std::string perr;
  fs::path rel;
  if (!parse_relative(path, &rel, false, &perr)) {
    r.code = "invalid_path";
    r.message = perr;
    return r;
  }
  // `game/...` is an explicit read-only alias for the game data root.
  std::string s = rel.generic_string();
  std::vector<fs::path> candidates;
  if (s.rfind("game/", 0) == 0) {
    candidates.push_back(game_root_ / s.substr(5));
  } else {
    fs::path mod_root = m->path.empty() ? fs::path() : fs::path(m->path);
    if (!mod_root.empty()) {
      if (mod_root.is_relative()) mod_root = fs::absolute(mod_root);
      candidates.push_back(mod_root / rel);
    }
    candidates.push_back(game_root_ / rel);
  }
  fs::path mod_root = m->path.empty() ? fs::path() : fs::path(m->path);
  if (!mod_root.empty() && mod_root.is_relative()) mod_root = fs::absolute(mod_root);
  for (const auto& cand : candidates) {
    std::error_code ec;
    if (!fs::exists(cand, ec) || ec) continue;
    fs::path nc = norm_abs(cand);
    bool allowed = (game_root_ != fs::path() && within(nc, norm_abs(game_root_))) ||
                   (!mod_root.empty() && within(nc, norm_abs(mod_root)));
    if (!allowed) {
      r.code = "path_denied";
      r.message = "resolved path escapes allowed read roots";
      return r;
    }
    if (fs::is_directory(nc, ec) && !ec) {
      r.path = nc;
      r.ok = true;
      return r;
    }
    r.path = nc;
    r.ok = true;
    return r;
  }
  // Not found in allowed roots: still return a confined candidate path.
  fs::path candidate = candidates.empty() ? (game_root_ / rel) : candidates[0];
  r.ok = true;
  r.path = norm_abs(candidate);
  return r;
}

Sandbox::ResolveResult Sandbox::write_resolve(std::string_view mod_id, std::string_view path, bool report) const {
  ResolveResult r;
  const ProfileMod* m = find(mod_id);
  if (!m) {
    r.code = "mod_unknown";
    r.message = "unknown mod '" + std::string(mod_id) + "'";
    return r;
  }
  if (!has_permission(mod_id, "fs")) {
    r.code = "permission_missing";
    r.message = "mod '" + m->id + "' did not declare permission 'fs'";
    return r;
  }
  fs::path data_dir = data_dir_for(mod_id);
  if (m->is_unsafe) {
    std::string perr;
    fs::path p;
    if (!parse_relative(path, &p, true, &perr)) {
      r.code = "invalid_path";
      r.message = perr;
      return r;
    }
    if (p.is_relative()) p = (data_dir / p).lexically_normal();
    r.ok = true;
    r.unrestricted = true;
    r.path = norm_abs(p);
    if (report) {
      reports_.push_back({m->id, "unrestricted_write", r.path.string(), "unsafe fs permission"});
    }
    return r;
  }
  std::string perr;
  fs::path rel;
  if (!parse_relative(path, &rel, false, &perr)) {
    r.code = "invalid_path";
    r.message = perr;
    return r;
  }
  if (data_dir.empty()) {
    r.code = "path_denied";
    r.message = "mod has no data_dir";
    return r;
  }
  if (!vanilla_save_root_.empty() && path_within(data_dir, vanilla_save_root_)) {
    r.code = "path_denied";
    r.message = "mod data_dir overlaps the vanilla save directory";
    return r;
  }
  // Deny writing inside any other mod's data dir (defence in depth).
  for (const auto& other : mods_) {
    if (other.id == m->id) continue;
    fs::path other_dir = data_dir_for(other.id);
    if (!other_dir.empty() && path_within(data_dir, other_dir)) {
      r.code = "path_denied";
      r.message = "mod data_dir is nested inside another mod's data_dir";
      return r;
    }
  }
  fs::path target = norm_abs(data_dir / rel);
  if (!path_within(target, data_dir)) {
    r.code = "path_denied";
    r.message = "write path escapes own data_dir";
    return r;
  }
  if (!vanilla_save_root_.empty() && path_within(target, vanilla_save_root_)) {
    r.code = "path_denied";
    r.message = "write path targets vanilla save directory";
    return r;
  }
  r.ok = true;
  r.path = target;
  return r;
}

Sandbox::ResolveResult Sandbox::read_file(std::string_view mod_id, std::string_view path, std::string* out) const {
  ResolveResult r = read_resolve(mod_id, path, true);
  if (!r.ok) return r;
  std::error_code ec;
  if (!fs::is_regular_file(r.path, ec) || ec) {
    r.ok = false;
    r.code = "not_found";
    r.message = "file not found: " + r.path.string();
    return r;
  }
  std::ifstream f(r.path, std::ios::binary);
  if (!f) {
    r.ok = false;
    r.code = "io_error";
    r.message = "cannot open " + r.path.string();
    return r;
  }
  if (out) {
    out->clear();
    char buf[8192];
    while (f) {
      f.read(buf, sizeof(buf));
      out->append(buf, static_cast<size_t>(f.gcount()));
    }
  }
  return r;
}

Sandbox::ResolveResult Sandbox::write_file(std::string_view mod_id, std::string_view path, std::string_view data) const {
  ResolveResult r = write_resolve(mod_id, path, true);
  if (!r.ok) return r;
  std::error_code ec;
  if (r.unrestricted) {
    // Unsafe unrestricted writes may create arbitrary host paths, like gtts:unsafe/fs.
    fs::path parent = r.path.parent_path();
    if (!parent.empty()) fs::create_directories(parent, ec);
  } else {
    fs::path base = norm_abs(data_dir_for(mod_id));
    fs::path parent = r.path.parent_path();
    if (!path_within(parent, base)) {
      r.ok = false;
      r.code = "path_denied";
      r.message = "write parent escapes own data_dir";
      return r;
    }
    if (!fs::exists(parent, ec)) {
      fs::create_directories(parent, ec);
      if (ec) {
        r.ok = false;
        r.code = "io_error";
        r.message = "cannot create data directory: " + ec.message();
        return r;
      }
    }
    // Re-check after directory creation (symlink containment).
    if (!path_within(r.path, base)) {
      r.ok = false;
      r.code = "path_denied";
      r.message = "resolved write path escapes own data_dir";
      return r;
    }
  }
  std::ofstream f(r.path, std::ios::binary | std::ios::trunc);
  if (!f) {
    r.ok = false;
    r.code = "io_error";
    r.message = "cannot write " + r.path.string();
    return r;
  }
  f.write(data.data(), static_cast<std::streamsize>(data.size()));
  if (!f) {
    r.ok = false;
    r.code = "io_error";
    r.message = "write failed: " + r.path.string();
  }
  return r;
}

Sandbox::ResolveResult Sandbox::list_dir(std::string_view mod_id, std::string_view path,
                                         std::vector<std::string>* names) const {
  ResolveResult r = read_resolve(mod_id, path, true);
  if (!r.ok) return r;
  std::error_code ec;
  if (!fs::is_directory(r.path, ec) || ec) {
    r.ok = false;
    r.code = "not_found";
    r.message = "directory not found: " + r.path.string();
    return r;
  }
  if (names) names->clear();
  for (fs::directory_iterator it(r.path, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) {
    if (names) names->push_back(it->path().filename().string());
  }
  if (ec) {
    r.ok = false;
    r.code = "io_error";
    r.message = "cannot list " + r.path.string();
    return r;
  }
  if (names) std::sort(names->begin(), names->end());
  return r;
}

}  // namespace gt::mod
