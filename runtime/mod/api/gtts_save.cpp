// gtts:save safe save data implementation and standalone test double.
#include "mod/api/gtts_save.hpp"

#include <utility>

namespace gtts {
namespace {

bool valid_key(std::string_view key) {
  if (key.empty() || key.size() > kSaveMaxKeyLength) return false;
  for (char c : key) {
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    c == '_' || c == '.' || c == '-';
    if (!ok) return false;
  }
  return true;
}

bool valid_field(std::string_view name) {
  if (name.empty() || name.size() > 32) return false;
  char first = name[0];
  if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') || first == '_')) return false;
  for (size_t i = 1; i < name.size(); ++i) {
    char c = name[i];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) return false;
  }
  return true;
}

size_t value_bytes(const SaveValue& v) {
  if (v.kind == SaveValueKind::String) return v.text.size();
  if (v.kind == SaveValueKind::Int) return sizeof(int);
  return 1;
}

Result validate_record(const SaveRecord& record) {
  if (record.fields.empty() || record.fields.size() > kSaveMaxRecordFields) {
    return Result::fail("invalid_value", "record must have 1 to 16 fields");
  }
  size_t total = 0;
  for (const auto& [name, value] : record.fields) {
    if (!valid_field(name)) return Result::fail("invalid_value", "invalid record field: " + name);
    if (value.kind == SaveValueKind::String && value.text.size() > kSaveMaxStringLength) {
      return Result::fail("invalid_value", "record field string too long: " + name);
    }
    total += name.size() + value_bytes(value);
    if (total > kSaveMaxRecordBytes) {
      return Result::fail("invalid_value", "record exceeds 4096 byte limit");
    }
  }
  return Result::success();
}

Result check_key_common(std::string_view key) {
  if (!valid_key(key)) {
    return Result::fail("invalid_key", "key must match [A-Za-z0-9_.-]{1,64}");
  }
  return Result::success();
}

}  // namespace

Result SaveCore::check_key(std::string_view key) const { return check_key_common(key); }

size_t SaveCore::entry_bytes(const std::string& key, const Entry& entry) const {
  size_t size = key.size() + 1;
  if (entry.kind == EntryKind::String) size += entry.text.size();
  else if (entry.kind == EntryKind::Int) size += sizeof(int);
  else {
    for (const auto& [name, value] : entry.record.fields) size += name.size() + value_bytes(value);
  }
  return size;
}

size_t SaveCore::stored_bytes() const {
  size_t total = 0;
  for (const auto& [key, entry] : entries_) total += entry_bytes(key, entry);
  return total;
}

Result SaveCore::get_string(std::string_view key, std::string* out) {
  Result r = check_key(key);
  if (!r.ok) return r;
  auto it = entries_.find(std::string(key));
  if (it == entries_.end()) return Result::fail("key_not_found", "missing key: " + std::string(key));
  if (it->second.kind != EntryKind::String) return Result::fail("type_mismatch", "key is not a string: " + std::string(key));
  if (out) *out = it->second.text;
  return Result::success();
}

Result SaveCore::set_string(std::string_view key, std::string_view value) {
  Result r = check_key(key);
  if (!r.ok) return r;
  if (value.size() > kSaveMaxStringLength) return Result::fail("invalid_value", "string exceeds 4096 bytes");
  Entry entry;
  entry.kind = EntryKind::String;
  entry.text = std::string(value);
  auto it = entries_.find(std::string(key));
  size_t next_total = stored_bytes();
  if (it != entries_.end()) {
    next_total -= entry_bytes(it->first, it->second);
    it->second = entry;
    next_total += entry_bytes(it->first, entry);
  } else {
    if (entries_.size() >= kSaveMaxKeys) return Result::fail("save_limit", "at most 128 keys per mod");
    next_total += entry_bytes(std::string(key), entry);
    entries_.emplace(std::string(key), entry);
  }
  if (next_total > kSaveMaxTotalBytes) {
    if (it == entries_.end()) entries_.erase(std::string(key));
    return Result::fail("save_limit", "mod save data exceeds 65536 bytes");
  }
  return Result::success();
}

Result SaveCore::get_int(std::string_view key, int* out) {
  Result r = check_key(key);
  if (!r.ok) return r;
  auto it = entries_.find(std::string(key));
  if (it == entries_.end()) return Result::fail("key_not_found", "missing key: " + std::string(key));
  if (it->second.kind != EntryKind::Int) return Result::fail("type_mismatch", "key is not an int: " + std::string(key));
  if (out) *out = it->second.integer;
  return Result::success();
}

Result SaveCore::set_int(std::string_view key, int value) {
  Result r = check_key(key);
  if (!r.ok) return r;
  Entry entry;
  entry.kind = EntryKind::Int;
  entry.integer = value;
  auto it = entries_.find(std::string(key));
  size_t next_total = stored_bytes();
  if (it != entries_.end()) {
    next_total -= entry_bytes(it->first, it->second);
    it->second = entry;
    next_total += entry_bytes(it->first, entry);
  } else {
    if (entries_.size() >= kSaveMaxKeys) return Result::fail("save_limit", "at most 128 keys per mod");
    next_total += entry_bytes(std::string(key), entry);
    entries_.emplace(std::string(key), entry);
  }
  if (next_total > kSaveMaxTotalBytes) {
    if (it == entries_.end()) entries_.erase(std::string(key));
    return Result::fail("save_limit", "mod save data exceeds 65536 bytes");
  }
  return Result::success();
}

Result SaveCore::get_record(std::string_view key, SaveRecord* out) {
  Result r = check_key(key);
  if (!r.ok) return r;
  auto it = entries_.find(std::string(key));
  if (it == entries_.end()) return Result::fail("key_not_found", "missing key: " + std::string(key));
  if (it->second.kind != EntryKind::Record) return Result::fail("type_mismatch", "key is not a record: " + std::string(key));
  if (out) *out = it->second.record;
  return Result::success();
}

Result SaveCore::set_record(std::string_view key, const SaveRecord& record) {
  Result r = check_key(key);
  if (!r.ok) return r;
  r = validate_record(record);
  if (!r.ok) return r;
  Entry entry;
  entry.kind = EntryKind::Record;
  entry.record = record;
  auto it = entries_.find(std::string(key));
  size_t next_total = stored_bytes();
  if (it != entries_.end()) {
    next_total -= entry_bytes(it->first, it->second);
    it->second = entry;
    next_total += entry_bytes(it->first, entry);
  } else {
    if (entries_.size() >= kSaveMaxKeys) return Result::fail("save_limit", "at most 128 keys per mod");
    next_total += entry_bytes(std::string(key), entry);
    entries_.emplace(std::string(key), entry);
  }
  if (next_total > kSaveMaxTotalBytes) {
    if (it == entries_.end()) entries_.erase(std::string(key));
    return Result::fail("save_limit", "mod save data exceeds 65536 bytes");
  }
  return Result::success();
}

Result SaveCore::remove(std::string_view key) {
  Result r = check_key(key);
  if (!r.ok) return r;
  auto it = entries_.find(std::string(key));
  if (it == entries_.end()) return Result::fail("key_not_found", "missing key: " + std::string(key));
  entries_.erase(it);
  return Result::success();
}

Result SaveCore::keys(std::vector<std::string>* out) {
  if (out) {
    out->clear();
    for (const auto& [key, entry] : entries_) out->push_back(key);
  }
  return Result::success();
}

// --- test double -----------------------------------------------------------

Result SaveDouble::check_key(std::string_view key) const { return check_key_common(key); }

size_t SaveDouble::entry_bytes(const std::string& key, const Entry& entry) const {
  size_t size = key.size() + 1;
  if (entry.kind == EntryKind::String) size += entry.text.size();
  else if (entry.kind == EntryKind::Int) size += sizeof(int);
  else {
    for (const auto& [name, value] : entry.record.fields) size += name.size() + value_bytes(value);
  }
  return size;
}

void SaveDouble::log(const char* op, std::string_view key, const Result& r) {
  calls_.push_back(SaveCallRecord{op, std::string(key), r.ok, r.code});
}

Result SaveDouble::get_string(std::string_view key, std::string* out) {
  Result r = check_key(key);
  if (r.ok) {
    auto it = entries_.find(std::string(key));
    if (it == entries_.end()) r = Result::fail("key_not_found", "missing key: " + std::string(key));
    else if (it->second.kind != EntryKind::String) r = Result::fail("type_mismatch", "key is not a string: " + std::string(key));
    else if (out) *out = it->second.text;
  }
  log("getString", key, r);
  return r;
}

Result SaveDouble::set_string(std::string_view key, std::string_view value) {
  Result r = check_key(key);
  if (r.ok && value.size() > kSaveMaxStringLength) r = Result::fail("invalid_value", "string exceeds 4096 bytes");
  if (r.ok) {
    Entry entry;
    entry.kind = EntryKind::String;
    entry.text = std::string(value);
    auto it = entries_.find(std::string(key));
    size_t next_total = 0;
    for (const auto& [k, e] : entries_) next_total += entry_bytes(k, e);
    if (it != entries_.end()) {
      next_total -= entry_bytes(it->first, it->second);
      next_total += entry_bytes(it->first, entry);
    } else {
      if (entries_.size() >= kSaveMaxKeys) r = Result::fail("save_limit", "at most 128 keys per mod");
      else next_total += entry_bytes(std::string(key), entry);
    }
    if (r.ok && next_total > kSaveMaxTotalBytes) r = Result::fail("save_limit", "mod save data exceeds 65536 bytes");
    if (r.ok) {
      if (it != entries_.end()) it->second = entry;
      else entries_.emplace(std::string(key), entry);
    }
  }
  log("setString", key, r);
  return r;
}

Result SaveDouble::get_int(std::string_view key, int* out) {
  Result r = check_key(key);
  if (r.ok) {
    auto it = entries_.find(std::string(key));
    if (it == entries_.end()) r = Result::fail("key_not_found", "missing key: " + std::string(key));
    else if (it->second.kind != EntryKind::Int) r = Result::fail("type_mismatch", "key is not an int: " + std::string(key));
    else if (out) *out = it->second.integer;
  }
  log("getInt", key, r);
  return r;
}

Result SaveDouble::set_int(std::string_view key, int value) {
  Result r = check_key(key);
  if (r.ok) {
    Entry entry;
    entry.kind = EntryKind::Int;
    entry.integer = value;
    auto it = entries_.find(std::string(key));
    size_t next_total = 0;
    for (const auto& [k, e] : entries_) next_total += entry_bytes(k, e);
    if (it != entries_.end()) {
      next_total -= entry_bytes(it->first, it->second);
      next_total += entry_bytes(it->first, entry);
    } else {
      if (entries_.size() >= kSaveMaxKeys) r = Result::fail("save_limit", "at most 128 keys per mod");
      else next_total += entry_bytes(std::string(key), entry);
    }
    if (r.ok && next_total > kSaveMaxTotalBytes) r = Result::fail("save_limit", "mod save data exceeds 65536 bytes");
    if (r.ok) {
      if (it != entries_.end()) it->second = entry;
      else entries_.emplace(std::string(key), entry);
    }
  }
  log("setInt", key, r);
  return r;
}

Result SaveDouble::get_record(std::string_view key, SaveRecord* out) {
  Result r = check_key(key);
  if (r.ok) {
    auto it = entries_.find(std::string(key));
    if (it == entries_.end()) r = Result::fail("key_not_found", "missing key: " + std::string(key));
    else if (it->second.kind != EntryKind::Record) r = Result::fail("type_mismatch", "key is not a record: " + std::string(key));
    else if (out) *out = it->second.record;
  }
  log("getRecord", key, r);
  return r;
}

Result SaveDouble::set_record(std::string_view key, const SaveRecord& record) {
  Result r = check_key(key);
  if (r.ok) r = validate_record(record);
  if (r.ok) {
    Entry entry;
    entry.kind = EntryKind::Record;
    entry.record = record;
    auto it = entries_.find(std::string(key));
    size_t next_total = 0;
    for (const auto& [k, e] : entries_) next_total += entry_bytes(k, e);
    if (it != entries_.end()) {
      next_total -= entry_bytes(it->first, it->second);
      next_total += entry_bytes(it->first, entry);
    } else {
      if (entries_.size() >= kSaveMaxKeys) r = Result::fail("save_limit", "at most 128 keys per mod");
      else next_total += entry_bytes(std::string(key), entry);
    }
    if (r.ok && next_total > kSaveMaxTotalBytes) r = Result::fail("save_limit", "mod save data exceeds 65536 bytes");
    if (r.ok) {
      if (it != entries_.end()) it->second = entry;
      else entries_.emplace(std::string(key), entry);
    }
  }
  log("setRecord", key, r);
  return r;
}

Result SaveDouble::remove(std::string_view key) {
  Result r = check_key(key);
  if (r.ok) {
    auto it = entries_.find(std::string(key));
    if (it == entries_.end()) r = Result::fail("key_not_found", "missing key: " + std::string(key));
    else entries_.erase(it);
  }
  log("remove", key, r);
  return r;
}

Result SaveDouble::keys(std::vector<std::string>* out) {
  if (out) {
    out->clear();
    for (const auto& [key, entry] : entries_) out->push_back(key);
  }
  const Result r = Result::success();
  log("keys", "", r);
  return r;
}

std::string SaveDouble::expect_calls(const std::vector<SaveCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].key +
             ", got " + calls_[i].op + "/" + calls_[i].key;
    }
  }
  return {};
}

}  // namespace gtts
