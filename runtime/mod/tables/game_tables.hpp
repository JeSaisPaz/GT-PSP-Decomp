// The game's database while a start changes it (content.cpp, courses.cpp).
#pragma once

#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "mod/tables/content.hpp"
#include "mod/tables/strdb.hpp"

namespace gt::mod::tables {

using Bytes = std::vector<std::uint8_t>;
inline const std::string kSpecdb = "specdb/GT_PSP_JP2817/";

// The tables a content op changes: each parsed once, written back once.
class Tables {
 public:
  Tables(const ContentFiles& files, std::vector<std::string>* warnings) : files_(files), warnings_(warnings) {}

  DbtTable* dbt(const std::string& name) {
    auto it = dbt_.find(name);
    if (it != dbt_.end()) return &it->second;
    const Bytes* bytes = files_.read(kSpecdb + name + ".dbt");
    DbtTable table;
    std::vector<TableError> errors;
    if (bytes == nullptr) return missing(name);
    if (!parse_dbt(*bytes, &table, &errors)) return damaged(name + ".dbt", errors);
    return &dbt_.emplace(name, std::move(table)).first->second;
  }
  IdiTable* idi(const std::string& name) {
    auto it = idi_.find(name);
    if (it != idi_.end()) return &it->second;
    const Bytes* bytes = files_.read(kSpecdb + name + ".idi");
    IdiTable table;
    std::vector<TableError> errors;
    if (bytes == nullptr) return missing(name);
    if (!parse_idi(*bytes, &table, &errors)) return damaged(name + ".idi", errors);
    return &idi_.emplace(name, std::move(table)).first->second;
  }
  std::optional<std::uint32_t> key_of(const std::string& table, std::string_view name) {
    IdiTable* t = idi(table);
    return t ? idi_lookup_name(*t, name) : std::nullopt;
  }
  StrTable* strings(const std::string& name) {
    auto it = str_.find(name);
    if (it != str_.end()) return &it->second;
    const Bytes* bytes = files_.read(kSpecdb + name + ".sdb");
    StrTable table;
    std::vector<TableError> errors;
    if (bytes == nullptr) return nullptr;
    if (!parse_sdb(*bytes, &table, &errors)) return damaged(name + ".sdb", errors);
    return &str_.emplace(name, std::move(table)).first->second;
  }

  // Rows stay sorted by key, a new row after those of the same key.
  void add_row(const std::string& name, std::uint32_t key, Bytes data) {
    DbtTable* table = dbt(name);
    const auto at = std::upper_bound(table->rows.begin(), table->rows.end(), key,
                                     [](std::uint32_t k, const DbtRow& r) { return k < r.key; });
    table->rows.insert(at, DbtRow{key, std::move(data)});
    table->dirty = true;
  }
  // Names stay sorted by length, then by bytes: the game finds them by halving.
  void add_name(const std::string& table, const std::string& name, std::uint32_t key) {
    IdiTable* t = idi(table);
    const auto at = std::lower_bound(t->entries.begin(), t->entries.end(), name,
                                     [](const IdiEntry& e, const std::string& n) {
                                       return e.name.size() != n.size() ? e.name.size() < n.size() : e.name < n;
                                     });
    t->entries.insert(at, IdiEntry{name, key});
    dirty_idi_.insert(table);
  }
  void changed_strings(const std::string& name) { dirty_str_.insert(name); }

  void write() {
    for (auto& [name, table] : dbt_)
      if (table.dirty) files_.write(kSpecdb + name + ".dbt", encode_dbt(table));
    for (const auto& name : dirty_idi_) files_.write(kSpecdb + name + ".idi", encode_idi(idi_[name]));
    for (const auto& name : dirty_str_) {
      StrTable& table = str_[name];
      table.dirty = true;
      files_.write(kSpecdb + name + ".sdb", encode_sdb(table));
    }
  }

 private:
  std::nullptr_t missing(const std::string& table) {
    warnings_->push_back("table " + table + " cannot be read");
    return nullptr;
  }
  std::nullptr_t damaged(const std::string& file, const std::vector<TableError>& errors) {
    warnings_->push_back(files_.name(kSpecdb + file) + ": " + errors.front().message);
    return nullptr;
  }

  const ContentFiles& files_;
  std::vector<std::string>* warnings_;
  std::map<std::string, DbtTable> dbt_;
  std::map<std::string, IdiTable> idi_;
  std::map<std::string, StrTable> str_;
  std::set<std::string> dirty_idi_, dirty_str_;
};

}  // namespace gt::mod::tables
