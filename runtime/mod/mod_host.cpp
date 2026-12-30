#include "mod/mod_host.hpp"
#include "ge/hdtex.hpp"
#include "mod/tables/safe_path.hpp"

#include <cctype>
#include <cstring>
#include <fstream>
#include <iterator>
#include <optional>
#include <set>
#include <utility>

namespace gt::mod {
namespace fs = std::filesystem;

namespace {

// What a mod's files may hold, as the launcher's package check has it (gtcore package.rs entry_limit).
constexpr std::uintmax_t kPatchLimit = 4u << 20, kFileLimit = 64u << 20;

bool larger_than(const fs::path& path, std::uintmax_t limit) {
  std::error_code ec;
  const std::uintmax_t size = fs::file_size(path, ec);
  return !ec && size > limit;
}

// Into a string or a vector of bytes.
template <class Out>
bool read_file(const fs::path& path, Out* out) {
  std::error_code ec;
  if (!fs::is_regular_file(path, ec)) return false;  // reading a directory throws
  std::ifstream in(path, std::ios::binary);
  if (!in) return false;
  out->assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
  return true;
}

// The first game script mod folder `mod` puts into GT.VOL, or empty. The same test as gtcore's
// is_game_script, over the paths the VFS serves (vfs.cpp scan_one_mod_dir, names without case).
std::string game_script_in(const fs::path& mod) {
  std::error_code ec;
  for (fs::recursive_directory_iterator it(mod, fs::directory_options::skip_permission_denied, ec), end;
       !ec && it != end; it.increment(ec)) {
    std::error_code fec;
    if (!it->is_regular_file(fec) || fec) continue;
    const std::string rel = fs::relative(it->path(), mod, fec).generic_string();
    if (fec) continue;
    std::string lower = rel;
    for (char& c : lower) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (!lower.starts_with("gt.vol/")) continue;
    if (lower.ends_with(".adc")) return rel;
    char head[4] = {};
    std::ifstream in(it->path(), std::ios::binary);
    if (!in.read(head, sizeof head)) continue;
    // The last two: the game unpacks such a file (0x0031437c, 0x00321968), so a script may be inside.
    for (const char* mark : {"ADCH", "\xC5\xEE\xF7\xFF", "\x45\xDB\xFD\xFE"})
      if (std::memcmp(head, mark, sizeof head) == 0) return rel;
  }
  return {};
}

}  // namespace

std::vector<tables::Course> made_courses(const fs::path& tracks_dir, const std::vector<ProfileMod>& mods,
                                         const std::function<void(const std::string&)>& log) {
  std::vector<tables::Course> out;
  if (tracks_dir.empty()) return out;
  for (const ProfileMod& mod : mods) {
    // The mod's own tracks, and those converted from the player's disc for it.
    for (const std::string& root : {mod.path, mod.converted}) {
      if (root.empty()) continue;
      std::error_code ec;
      for (fs::directory_iterator it(fs::path(root) / "tracks", ec), end; !ec && it != end; it.increment(ec)) {
        if (it->path().extension() != ".gttrack") continue;
        const std::string id = mod.id + ":" + it->path().stem().string();
        if (!tables::valid_course_id(id)) continue;
        std::string made;
        if (!read_file(tracks_dir / (mod.id + "." + it->path().stem().string() + ".txt"), &made)) continue;
        while (!made.empty() && (made.back() == '\n' || made.back() == '\r')) made.pop_back();
        // Only a name of ours: nothing that leads out of the folder.
        if (made.size() != 64 || made.find_first_not_of("0123456789abcdef") != std::string::npos) continue;
        const fs::path folder = tracks_dir / made;
        std::string json, why = "no track.json";
        tables::Course course;
        if (larger_than(folder / "track.json", 64 * 1024) || !read_file(folder / "track.json", &json) ||
            !tables::read_course(json, id, &course, &why)) {
          log("[mods] track " + id + ": " + why);
          continue;
        }
        course.folder = folder;
        course.track = it->path();
        if (std::string missing; !tables::complete_course(course, &missing)) {
          log("[mods] track " + id + ": " + missing + " is missing");
          continue;
        }
        out.push_back(std::move(course));
      }
    }
  }
  return out;
}

bool read_mod_asset(const ProfileMod& mod, const std::string& rel, std::vector<std::uint8_t>* out) {
  if (!safe_relative_path(rel)) return false;
  // What the launcher converted from the player's disc stands in for a file the mod's folder does not have.
  for (const std::string& root : {mod.path, mod.converted}) {
    std::error_code ec;
    const fs::path file = fs::path(root) / rel;
    if (root.empty() || !fs::exists(file, ec)) continue;
    return !larger_than(file, kFileLimit) && read_file(file, out);
  }
  return false;
}

fs::path made_car_folder(const fs::path& made_dir, const std::string& mod, const std::string& livery) {
  const auto only = [](const std::string& text, const char* allowed) {
    return !text.empty() && text.find_first_not_of(allowed) == std::string::npos;
  };
  std::string key;
  std::error_code ec;
  if (made_dir.empty() || !only(livery, "abcdefghijklmnopqrstuvwxyz0123456789_") || !safe_relative_path(mod) ||
      mod.find('/') != std::string::npos || !read_file(made_dir / (mod + "." + livery + ".txt"), &key) || key.size() != 64 ||
      !only(key, "0123456789abcdef") || !fs::is_regular_file(made_dir / key / "car.gtcar", ec))
    return {};
  return made_dir / key;
}

std::function<bool(const std::string&, std::vector<uint8_t>*)> make_volume_base_reader(
    const fs::path& game_root) {
  std::vector<fs::path> roots;
  if (!game_root.empty() && fs::is_directory(game_root)) roots.push_back(game_root);
  fs::path extracted = "extracted/vol";
  if (fs::is_directory(extracted)) roots.push_back(extracted);
  return [roots](const std::string& path, std::vector<uint8_t>* out) {
    if (!safe_relative_path(path)) return false;
    for (const auto& root : roots) {
      std::error_code ec;
      fs::path candidate = fs::weakly_canonical(root / fs::path(path), ec);
      if (ec) continue;
      fs::path root_norm = fs::weakly_canonical(root, ec);
      if (ec) continue;
      auto ci = candidate.begin();
      bool inside = true;
      for (const auto& part : root_norm) {
        if (part.empty()) continue;
        if (ci == candidate.end() || *ci != part) {
          inside = false;
          break;
        }
        ++ci;
      }
      if (!inside) continue;
      if (read_file(candidate, out)) return true;
    }
    return false;
  };
}

ModHost::ModHost() : sandbox_("", "", "", {}) {}

bool ModHost::load(const Profile& profile, const ModHostOptions& options, std::string* error) {
  auto fail = [&](const std::string& msg) {
    if (error) *error = msg;
    return false;
  };
  loaded_ = false;
  profile_ = profile;
  merge_ = tables::MergeResult{};
  overrides_.clear();
  courses_.clear();
  track_warnings_.clear();
  ordered_mod_dirs_.clear();
  generated_overrides_path_.clear();

  const fs::path schema_dir =
      options.schema_dir.empty() ? fs::path("schemas/patches") : options.schema_dir;
  tables::SpecdbSchema spec_schema;
  auto serr = tables::load_specdb_schema_file((schema_dir / "specdb.json").string(), &spec_schema);
  if (!serr.empty()) return fail("cannot load specdb schema: " + serr.front().message);
  tables::XmlSchema xml_schema;
  auto xerr = tables::load_xml_schema_file((schema_dir / "xml-list.json").string(), &xml_schema);
  if (!xerr.empty()) return fail("cannot load XML schema: " + xerr.front().message);

  tables::MergeInput input;
  input.read_base = options.read_base ? options.read_base : make_volume_base_reader(options.game_root);

  for (const auto& mod : profile_.mods) {
    // The game runs a GT.VOL script unchecked: only a mod the player allowed as unsafe may bring one.
    if (!mod.is_unsafe) {
      if (const std::string script = game_script_in(mod.path); !script.empty())
        return fail("mod " + mod.id + " replaces the game script " + script + " but was not allowed as unsafe");
    }
    ordered_mod_dirs_.emplace_back(mod.path);
    tables::PatchModInput pmi;
    pmi.mod_id = mod.id;
    pmi.made_car = [dir = options.made_dir, id = mod.id](const std::string& livery) { return made_car_folder(dir, id, livery); };
    pmi.read_asset = [mod, made = pmi.made_car](const std::string& rel, std::vector<uint8_t>* out) {
      if (rel.starts_with(tables::kMade)) {
        const fs::path folder = made(rel.substr(tables::kMade.size()));
        return !folder.empty() && read_file(folder / "car.png", out);
      }
      return read_mod_asset(mod, rel, out);
    };
    std::set<std::string> seen_patch_files;
    auto add_patch_file = [&](const std::string& rel, bool required) -> bool {
      if (!safe_relative_path(rel)) return !required ? true : fail("unsafe patch path '" + rel + "' in mod " + mod.id);
      if (!seen_patch_files.insert(rel).second) return true;
      std::string text;
      fs::path path = fs::path(mod.path) / rel;
      if (larger_than(path, kPatchLimit)) return fail("patch file '" + rel + "' in mod " + mod.id + " is larger than 4 MiB");
      if (!read_file(path, &text)) {
        if (required) return fail("missing patch file '" + rel + "' in mod " + mod.id);
        return true;
      }
      pmi.patch_files.push_back({rel, std::move(text)});
      return true;
    };
    for (const auto& rel : mod.patches) {
      if (!add_patch_file(rel, true)) return false;
    }
    // Generated `gtmod build` patches live at build/patches/patches.json and
    // are not listed in the resolved manifest's auto-discovered patches.
    add_patch_file("build/patches/patches.json", false);

    // Whole-file GT.VOL overrides for conflict detection.
    fs::path vol_dir = fs::path(mod.path) / "GT.VOL";
    std::error_code ec;
    if (fs::is_directory(vol_dir, ec) && !ec) {
      for (fs::recursive_directory_iterator it(vol_dir, fs::directory_options::skip_permission_denied, ec), end;
           !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec) || ec) continue;
        fs::path rel = fs::relative(it->path(), vol_dir, ec);
        if (ec) continue;
        std::string rel_s = rel.generic_string();
        if (!safe_relative_path(rel_s)) continue;
        if (larger_than(it->path(), kFileLimit)) return fail("file 'GT.VOL/" + rel_s + "' in mod " + mod.id + " is larger than 64 MiB");
        std::vector<uint8_t> bytes;
        if (read_file(it->path(), &bytes)) pmi.whole_file_overrides.emplace_back(rel_s, std::move(bytes));
      }
    }
    input.mods.push_back(std::move(pmi));
  }

  input.decode_png = [](const std::vector<uint8_t>& png, tables::Image* out) {
    gt::ge::Picture picture;
    std::string why;
    if (png.size() > (5u << 20) || !gt::ge::decode_png(png, picture, &why, false)) return false;
    out->width = picture.width;
    out->height = picture.height;
    out->rgba = std::move(picture.rgba);
    return true;
  };
  input.car_numbers = profile_.car_numbers;
  input.brand_numbers = profile_.brand_numbers;
  courses_ = tables::join_courses(
      made_courses(options.tracks_dir, profile_.mods, [this](const std::string& line) { track_warnings_.push_back(line); }),
      options.known_courses);
  input.courses = courses_;
  merge_ = tables::merge_profile(input, spec_schema, xml_schema);
  merge_.content.warnings.insert(merge_.content.warnings.begin(), track_warnings_.begin(), track_warnings_.end());
  if (!merge_.errors.empty()) {
    return fail("table patch merge failed: " + merge_.errors.front().code + ": " + merge_.errors.front().message);
  }
  if (!options.generated_root.empty()) {
    auto werr = tables::write_vfs_overrides(options.generated_root, options.generated_mod_name, merge_.overrides);
    if (!werr.empty()) return fail("cannot write generated VFS overrides: " + werr.front().message);
    generated_overrides_path_ = options.generated_root / options.generated_mod_name;
  }
  for (const auto& ov : merge_.overrides) {
    overrides_.push_back(gt::vfs::Vfs::ModOverride{ov.path, ov.bytes});
  }

  sandbox_ = Sandbox(options.game_root, options.profile_data_root, options.vanilla_save_root, profile_.mods);
  loaded_ = true;
  return true;
}

bool ModHost::load_file(const fs::path& resolved_profile_path, const ModHostOptions& options,
                        std::string* error) {
  Profile p;
  if (!Profile::load_file(resolved_profile_path, &p, error)) return false;
  return load(p, options, error);
}

void ModHost::apply_to_vfs(gt::vfs::Vfs& vfs, std::vector<gt::vfs::Vfs::ModOverride> extra) const {
  extra.insert(extra.begin(), overrides_.begin(), overrides_.end());
  vfs.set_mods(ordered_mod_dirs_, extra);
}


namespace {

std::string derive_profile_id(const fs::path& resolved) {
  std::error_code ec;
  fs::path parent = fs::weakly_canonical(resolved, ec).parent_path();
  if (!ec && !parent.empty()) {
    std::string name = parent.filename().string();
    if (!name.empty() && name != "." && name != ".." && name != "profiles" && name.size() <= 64) {
      bool valid = true;
      for (unsigned char c : name) {
        if (!(std::isalnum(c) || c == '_' || c == '-' || c == '.')) { valid = false; break; }
      }
      if (valid) return name;
    }
  }
  return "modded";
}

bool looks_like_profile_path(const std::string& value) {
  if (value.size() > 5 && value.compare(value.size() - 5, 5, ".json") == 0) return true;
  std::error_code ec;
  return fs::is_regular_file(value, ec);
}

}  // namespace

bool parse_profile_launch_args(const std::vector<std::string>& args, ProfileLaunchArgs* out,
                               std::vector<std::string>* save_args, std::string* error) {
  if (out == nullptr) {
    if (error) *error = "null ProfileLaunchArgs output";
    return false;
  }
  ProfileLaunchArgs parsed;
  bool has_profile_flag = false;
  bool has_mods_flag = false;
  std::vector<std::string> save;
  std::string profile_value;
  for (size_t i = 0; i < args.size(); ++i) {
    const std::string& a = args[i];
    if (a == "--profile-resolved") {
      if (i + 1 >= args.size()) {
        if (error) *error = "--profile-resolved requires a value";
        return false;
      }
      parsed.resolved_profile = args[++i];
      continue;
    }
    if (a == "--profile") {
      if (i + 1 >= args.size()) {
        if (error) *error = "--profile requires a value";
        return false;
      }
      has_profile_flag = true;
      profile_value = args[++i];
      if (looks_like_profile_path(profile_value)) {
        parsed.resolved_profile = profile_value;
        parsed.profile_id = derive_profile_id(profile_value);
        profile_value = parsed.profile_id;
      } else {
        parsed.profile_id = profile_value;
      }
      continue;
    }
    if (a == "--mods" || a == "--mods-enabled") {
      parsed.mods_enabled = true;
      has_mods_flag = true;
    }
    save.push_back(a);
  }
  if (!parsed.resolved_profile.empty()) {
    if (!has_profile_flag) {
      parsed.profile_id = derive_profile_id(parsed.resolved_profile);
      has_profile_flag = true;
    } else if (parsed.profile_id.empty() || parsed.profile_id == "vanilla") {
      parsed.profile_id = derive_profile_id(parsed.resolved_profile);
    }
    if (parsed.profile_id != "vanilla" && !has_mods_flag) {
      parsed.mods_enabled = true;
      has_mods_flag = true;
    }
    if (has_profile_flag) {
      save.push_back("--profile");
      save.push_back(parsed.profile_id);
    }
    if (has_mods_flag) save.push_back("--mods-enabled");
  } else if (has_profile_flag) {
    save.push_back("--profile");
    save.push_back(profile_value);
  }
  if (save_args != nullptr) *save_args = std::move(save);
  *out = parsed;
  return true;
}

}  // namespace gt::mod
