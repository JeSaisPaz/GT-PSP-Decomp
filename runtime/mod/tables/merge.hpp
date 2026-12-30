// C4: table patch merge orchestrator, conflict reports and VFS override delivery.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "mod/tables/content.hpp"
#include "mod/tables/courses.hpp"
#include "mod/tables/specdb.hpp"
#include "mod/tables/strdb.hpp"
#include "mod/tables/xml_list.hpp"

namespace gt::mod::tables {

struct PatchFileInput {
  std::string name;  // relative name for diagnostics
  std::string json;
};

struct PatchModInput {
  std::string mod_id;
  std::vector<PatchFileInput> patch_files;  // in deterministic load order
  // Whole-file table overrides (volume-relative paths, e.g. "textdata/gt5m/carlist.xml").
  std::vector<std::pair<std::string, std::vector<uint8_t>>> whole_file_overrides;
  // A file of the mod's folder, for what a gt.content.v1 op names (a logo).
  std::function<bool(const std::string&, std::vector<uint8_t>*)> read_asset;
  // The folder of the car the launcher painted for a livery of the mod, "" when there is none.
  std::function<std::filesystem::path(const std::string&)> made_car;
};

struct MergeInput {
  std::vector<PatchModInput> mods;  // load order, last wins
  // Reads the vanilla bytes of a volume-relative table path; returns false if missing.
  std::function<bool(const std::string&, std::vector<uint8_t>*)> read_base;
  std::function<bool(const std::vector<uint8_t>&, Image*)> decode_png;
  // Numbers the launcher gave new cars and brands (content.hpp).
  std::map<std::string, std::uint32_t> car_numbers, brand_numbers;
  std::vector<Course> courses;  // race tracks (courses.hpp), numbered
};

struct MergeConflict {
  std::string code = "E_PATCH_CONFLICT";
  std::string key;
  std::string mod_id;
  std::optional<std::string> other_mod;
  std::string format;
  std::string table;
  std::string record;
};

struct TableOverride {
  std::string path;  // volume-relative path
  std::vector<uint8_t> bytes;
};

struct MergeResult {
  std::vector<TableOverride> overrides;
  std::vector<MergeConflict> conflicts;
  std::vector<TableError> errors;
  // gt.strdb.v1 patches with symbolic keys against a table the game does not ship (e.g. "ui_strings"):
  // table -> key -> text, merged in load order (last wins). Game tables are never touched by these.
  std::map<std::string, std::map<std::string, std::string>> mod_strings;
  // Cars and brands of the mods (gt.content.v1).
  Content content;
  std::vector<CourseFile> course_files;
  bool ok() const { return errors.empty(); }
};

// Merge all mods' table patches in load order. Record-level conflicts are
// reported and still applied last-wins; codec/patch errors are diagnostics.
MergeResult merge_profile(const MergeInput& input, const SpecdbSchema& specdb_schema,
                          const XmlSchema& xml_schema);

// Writes merged overrides into the existing VFS mod override layout
// (<mods_root>/<mod_name>/GT.VOL/<path>) so Vfs::add_override_dir delivers
// them as synthetic volume entries.
std::vector<TableError> write_vfs_overrides(const std::filesystem::path& mods_root,
                                            std::string_view mod_name,
                                            const std::vector<TableOverride>& overrides);

// Target path helpers shared with diagnostics/tests.
std::string specdb_target_path(std::string_view table);
std::string strdb_target_path(std::string_view table);
bool is_known_patch_format(std::string_view format);

}  // namespace gt::mod::tables
