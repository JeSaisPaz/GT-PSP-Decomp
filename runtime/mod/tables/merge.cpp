// C4: deterministic merge of table patches across mods, conflict reports,
// and delivery through the VFS synthetic GT.VOL mod override layout.
#include "mod/tables/merge.hpp"

#include <algorithm>
#include <fstream>
#include <map>
#include <set>
#include <system_error>

namespace gt::mod::tables {
namespace {

std::string to_dec(uint64_t v) {
  std::string s = std::to_string(v);
  return s;
}

std::string normalise_override_path(std::string path) {
  while (!path.empty() && (path.front() == '/' || path.front() == '\\')) path.erase(path.begin());
  if (path.rfind("GT.VOL/", 0) == 0) path.erase(0, 7);
  for (char& c : path) if (c == '\\') c = '/';
  return path;
}

struct PatchRef {
  std::string mod_id;
  std::string format;
  std::string table;
  std::string record;
  std::string path;
};

Json make_group(const Json& format_val, const Json& table_val, const Json& ops_val) {
  Json g;
  g.type = Json::Type::Object;
  g.object.emplace_back("format", format_val);
  g.object.emplace_back("table", table_val);
  g.object.emplace_back("ops", ops_val);
  return g;
}

struct LoadedGroup {
  std::string format;
  std::string table;
  std::string path;
  SpecdbPatch specdb;
  XmlPatch xml;
  StrPatch strdb;
  const XmlTableSchema* xml_schema = nullptr;
};

void collect_group(const Json& group_json, std::vector<Json>* groups) {
  if (!group_json.is_object()) return;
  const Json* format = group_json.get("format");
  if (format && format->is_string() && format->string == "gt.patches.v1") {
    const Json* patches = group_json.get("patches");
    if (patches && patches->is_array()) {
      for (const auto& p : patches->array) collect_group(p, groups);
    }
    return;
  }
  groups->push_back(Json(group_json));
}

}  // namespace

std::string specdb_target_path(std::string_view table) {
  if (table.rfind("specdb/", 0) == 0) return std::string(table);
  return "specdb/GT_PSP_JP2817/" + std::string(table) + ".dbt";
}

std::string strdb_target_path(std::string_view table) {
  if (table.rfind("specdb/", 0) == 0) return std::string(table);
  return "specdb/GT_PSP_JP2817/" + std::string(table) + ".sdb";
}

bool is_known_patch_format(std::string_view format) {
  return format == "gt.specdb.row.v1" || format == "gt.xmllist.v1" || format == "gt.strdb.v1" ||
         format == "gt.content.v1" || format == "gt.patches.v1";
}

MergeResult merge_profile(const MergeInput& input, const SpecdbSchema& specdb_schema,
                          const XmlSchema& xml_schema) {
  MergeResult result;
  std::map<std::string, std::vector<uint8_t>> current;
  std::map<std::string, bool> loaded;
  std::set<std::string> touched;
  std::vector<PatchRef> patch_refs;
  std::map<std::string, std::vector<std::string>> whole_override_mods;
  std::vector<ContentOp> content_ops;
  // The mods whose files or patches made the bytes of a path, to name them when those cannot be read.
  std::map<std::string, std::set<std::string>> writers;
  auto file_name = [&](const std::string& path) {
    std::string name = "GT.VOL/" + path;
    if (const auto it = writers.find(path); it != writers.end()) {
      const char* separator = " (from mod ";
      for (const auto& id : it->second) {
        name += separator + id;
        separator = ", ";
      }
      name += ")";
    }
    return name;
  };
  auto prefix_errors = [&](size_t from, const std::string& what) {
    for (size_t i = from; i < result.errors.size(); ++i) result.errors[i].message = what + ": " + result.errors[i].message;
  };

  auto ensure_loaded = [&](const std::string& path) -> bool {
    if (loaded[path]) return true;
    if (!input.read_base) {
      result.errors.push_back({"E_MISSING_BASE", "no base reader for table path " + path});
      return false;
    }
    std::vector<uint8_t> bytes;
    if (!input.read_base(path, &bytes)) {
      result.errors.push_back({"E_MISSING_BASE", "base table not found: " + path});
      return false;
    }
    current[path] = std::move(bytes);
    loaded[path] = true;
    return true;
  };

  for (const auto& mod : input.mods) {
    // 1. Whole-file table overrides for this mod replace everything earlier.
    for (const auto& [raw_path, bytes] : mod.whole_file_overrides) {
      std::string path = normalise_override_path(raw_path);
      current[path] = bytes;
      loaded[path] = true;
      touched.insert(path);
      whole_override_mods[path].push_back(mod.mod_id);
      writers[path].insert(mod.mod_id);
    }

    // 2. Record patches in file and op order.
    for (const auto& file : mod.patch_files) {
      size_t errors_before = result.errors.size();
      Json root;
      std::string error;
      const std::string patch_name = "mod " + mod.mod_id + ": " + file.name;
      if (!parse_json(file.json, &root, &error) || !root.is_object()) {
        result.errors.push_back({"E_PATCH_FORMAT", patch_name + ": invalid JSON: " + error});
        continue;
      }
      if (const Json* m = root.get("mod"); m && m->is_string() && m->string != mod.mod_id) {
        result.errors.push_back({"E_PATCH_MOD", patch_name + ": patch mod '" + m->string +
                                             "' does not match mod '" + mod.mod_id + "'"});
        continue;
      }
      std::vector<Json> groups;
      collect_group(root, &groups);
      if (groups.empty()) {
        result.errors.push_back({"E_PATCH_FORMAT", patch_name + ": patch file contains no patch groups"});
        continue;
      }
      for (const auto& group_json : groups) {
        const Json* format_val = group_json.get("format");
        const Json* table_val = group_json.get("table");
        const Json* ops_val = group_json.get("ops");
        if (!format_val || !format_val->is_string() || !table_val || !table_val->is_string() ||
            !ops_val || !ops_val->is_array()) {
          result.errors.push_back({"E_PATCH_FORMAT", "malformed patch group"});
          continue;
        }
        if (format_val->string == "gt.content.v1") {
          const size_t before = content_ops.size();
          if (!parse_content_patch(group_json, &content_ops, &result.errors)) continue;
          for (size_t i = before; i < content_ops.size(); ++i) {
            content_ops[i].mod_id = mod.mod_id;
            content_ops[i].read_asset = mod.read_asset;
            content_ops[i].made_car = mod.made_car;
            // Brands and their dealers are shared: only cars can clash.
            if (content_ops[i].kind == "car")
              patch_refs.push_back({mod.mod_id, format_val->string, content_ops[i].kind, content_ops[i].id, {}});
          }
          continue;
        }
        LoadedGroup group;
        group.format = format_val->string;
        group.table = table_val->string;
        Json canonical = make_group(*format_val, *table_val, *ops_val);
        if (group.format == "gt.specdb.row.v1") {
          if (!parse_specdb_patch(canonical, &group.specdb, &result.errors)) continue;
          group.path = specdb_target_path(group.specdb.table);
        } else if (group.format == "gt.strdb.v1") {
          if (!parse_strdb_patch(canonical, &group.strdb, &result.errors)) continue;
          group.path = strdb_target_path(group.strdb.table);
        } else if (group.format == "gt.xmllist.v1") {
          if (!parse_xml_patch(canonical, &group.xml, &result.errors)) continue;
          group.xml_schema = resolve_xml_table(xml_schema, group.xml.table);
          if (!group.xml_schema) {
            result.errors.push_back({"E_XML_TABLE", "no XML table schema for '" + group.xml.table + "'"});
            continue;
          }
          group.path = expand_xml_path(*group.xml_schema, group.xml.table);
        } else {
          result.errors.push_back({"E_PATCH_FORMAT", "unknown patch format '" + group.format + "'"});
          continue;
        }
        if (group.path.empty()) continue;

        // Record-level conflict keys (same canonical shape as gtmod check).
        if (group.format == "gt.specdb.row.v1") {
          for (const auto& op : group.specdb.ops) {
            std::string record = op.row_is_name ? op.row_name : to_dec(op.row_key);
            patch_refs.push_back({mod.mod_id, group.format, group.specdb.table, record, group.path});
          }
        } else if (group.format == "gt.strdb.v1") {
          for (const auto& op : group.strdb.ops) {
            patch_refs.push_back({mod.mod_id, group.format, group.strdb.table, op.key, group.path});
          }
        } else {
          for (const auto& op : group.xml.ops) {
            patch_refs.push_back({mod.mod_id, group.format, group.xml.table, op.key, group.path});
          }
        }

        // Apply each op sequentially and keep the encoded bytes.
        const std::string& path = group.path;
        if (group.format == "gt.strdb.v1" && !(loaded.count(path) && loaded[path])) {
          std::vector<uint8_t> probe;
          const bool all_symbolic = std::all_of(group.strdb.ops.begin(), group.strdb.ops.end(),
                                                [](const auto& op) { return op.symbolic; });
          if (all_symbolic && !input.read_base(path, &probe)) {
            auto& strings = result.mod_strings[group.strdb.table];
            for (const auto& op : group.strdb.ops) {
              if (op.op == "delete") strings.erase(op.key);
              else strings[op.key] = op.value;
            }
            continue;
          }
        }
        bool have_base = ensure_loaded(path);
        if (!have_base) continue;
        if (group.format == "gt.specdb.row.v1") {
          // Ops naming their row ("ka_01") resolve the key through the sibling GTID .idi,
          // read through the same base/override chain as the .dbt (never rewritten).
          IdiTable idi;
          const IdiTable* idi_ptr = nullptr;
          const bool named = std::any_of(group.specdb.ops.begin(), group.specdb.ops.end(),
                                         [](const auto& op) { return op.row_is_name; });
          if (named && path.size() > 4 && path.compare(path.size() - 4, 4, ".dbt") == 0) {
            const std::string idi_path = path.substr(0, path.size() - 4) + ".idi";
            if (ensure_loaded(idi_path)) {
              const size_t before = result.errors.size();
              if (parse_idi(current[idi_path], &idi, &result.errors)) idi_ptr = &idi;
              prefix_errors(before, file_name(idi_path));
            }
          }
          for (const auto& op : group.specdb.ops) {
            size_t before = result.errors.size();
            std::vector<uint8_t> bytes = current[path];
            DbtTable table;
            bool changed = false;
            if (parse_dbt(bytes, &table, &result.errors)) {
              SpecdbPatch one;
              one.table = group.specdb.table;
              one.ops.push_back(op);
              changed = apply_specdb_patch(&table, one, specdb_schema, idi_ptr, bytes, &result.errors);
            }
            if (result.errors.size() != before) {
              prefix_errors(before, file_name(path));
              continue;
            }
            if (changed) {
              current[path] = encode_dbt(table);
              touched.insert(path);
              writers[path].insert(mod.mod_id);
            }
          }
        } else if (group.format == "gt.strdb.v1") {
          for (const auto& op : group.strdb.ops) {
            size_t before = result.errors.size();
            StrTable table;
            bool changed = false;
            if (parse_sdb(current[path], &table, &result.errors)) {
              StrPatch one;
              one.table = group.strdb.table;
              one.ops.push_back(op);
              changed = apply_strdb_patch(&table, one, &result.errors);
            }
            if (result.errors.size() != before) {
              prefix_errors(before, file_name(path));
              continue;
            }
            if (changed) {
              current[path] = encode_sdb(table);
              touched.insert(path);
              writers[path].insert(mod.mod_id);
            }
          }
        } else {
          for (const auto& op : group.xml.ops) {
            size_t before = result.errors.size();
            XmlPatch one;
            one.table = group.xml.table;
            one.ops.push_back(op);
            std::vector<uint8_t> out;
            if (!apply_xml_patch(*group.xml_schema, current[path], one, &out, &result.errors) ||
                result.errors.size() != before) {
              prefix_errors(before, file_name(path));
              continue;
            }
            current[path] = std::move(out);
            touched.insert(path);
            writers[path].insert(mod.mod_id);
          }
        }
      }
      prefix_errors(errors_before, patch_name);
    }
  }

  // New cars and brands, from the tables as the patches left them.
  if (!content_ops.empty() || !input.courses.empty()) {
    ContentFiles files;
    files.read = [&](const std::string& path) -> const std::vector<uint8_t>* {
      if (loaded[path]) return &current[path];
      std::vector<uint8_t> bytes;
      if (!input.read_base || !input.read_base(path, &bytes)) return nullptr;
      loaded[path] = true;
      return &(current[path] = std::move(bytes));
    };
    files.write = [&](const std::string& path, std::vector<uint8_t> bytes) {
      current[path] = std::move(bytes);
      loaded[path] = true;
      touched.insert(path);
    };
    files.decode_png = input.decode_png;
    files.name = file_name;
    result.content = apply_content(content_ops, specdb_schema, files, input.car_numbers, input.brand_numbers);
    result.course_files = add_courses(input.courses, files, &result.content.warnings);
  }

  // Conflict detection: duplicate record keys across/in mods.
  std::map<std::string, std::vector<PatchRef>> by_record;
  for (const auto& ref : patch_refs) {
    by_record[ref.format + ":" + ref.table + ":" + ref.record].push_back(ref);
  }
  for (const auto& [key, refs] : by_record) {
    if (refs.size() <= 1) continue;
    MergeConflict c;
    c.key = key;
    c.mod_id = refs[0].mod_id;
    for (const auto& r : refs) {
      if (r.mod_id != c.mod_id) { c.other_mod = r.mod_id; break; }
    }
    c.format = refs[0].format;
    c.table = refs[0].table;
    c.record = refs[0].record;
    result.conflicts.push_back(c);
  }

  // Whole-file override vs another mod's record patch on the same table path.
  std::set<std::string> conflict_keys;
  for (const auto& c : result.conflicts) conflict_keys.insert(c.key);
  for (const auto& [path, override_mods] : whole_override_mods) {
    for (const auto& ref : patch_refs) {
      if (ref.path != path) continue;
      for (const auto& override_mod : override_mods) {
        if (override_mod == ref.mod_id) continue;
        std::string key = "vfs:" + path;
        if (!conflict_keys.insert(key).second) continue;
        MergeConflict c;
        c.key = key;
        c.mod_id = override_mod;
        c.other_mod = ref.mod_id;
        c.format = "vfs";
        c.table = path;
        c.record = "whole-file";
        result.conflicts.push_back(c);
      }
    }
  }

  // Overrides: deterministic path order, zero touches => empty list.
  for (const auto& path : touched) {
    auto it = current.find(path);
    if (it == current.end()) continue;
    result.overrides.push_back({path, it->second});
  }
  return result;
}

std::vector<TableError> write_vfs_overrides(const std::filesystem::path& mods_root,
                                            std::string_view mod_name,
                                            const std::vector<TableOverride>& overrides) {
  std::vector<TableError> errors;
  if (mod_name.empty() || mod_name.find('/') != std::string_view::npos ||
      mod_name.find('\\') != std::string_view::npos || mod_name == "." || mod_name == "..") {
    errors.push_back({"E_IO", "invalid synthetic mod name"});
    return errors;
  }
  std::filesystem::path mod_dir = mods_root / std::string(mod_name);
  std::error_code ec;
  std::filesystem::remove_all(mod_dir, ec);
  if (overrides.empty()) return errors;  // zero patches generates nothing
  for (const auto& ov : overrides) {
    std::string rel = normalise_override_path(ov.path);
    if (rel.empty() || rel.find("..") != std::string::npos) {
      errors.push_back({"E_IO", "unsafe override path: " + ov.path});
      continue;
    }
    std::filesystem::path target = mod_dir / "GT.VOL" / rel;
    std::filesystem::create_directories(target.parent_path(), ec);
    if (ec) {
      errors.push_back({"E_IO", "cannot create directory for " + rel + ": " + ec.message()});
      continue;
    }
    std::ofstream out(target, std::ios::binary | std::ios::trunc);
    if (!out) {
      errors.push_back({"E_IO", "cannot open override file " + target.string()});
      continue;
    }
    out.write(reinterpret_cast<const char*>(ov.bytes.data()),
              static_cast<std::streamsize>(ov.bytes.size()));
    if (!out) errors.push_back({"E_IO", "failed writing override file " + target.string()});
  }
  return errors;
}

}  // namespace gt::mod::tables
