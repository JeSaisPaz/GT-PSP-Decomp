// gtts:save safe profile-scoped mod save data core and test double.
// Values are stored per mod inside the active profile's extended-save sidecar;
// the core never touches vanilla save files and needs no permission.
#pragma once

#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

constexpr size_t kSaveMaxKeyLength = 64;
constexpr size_t kSaveMaxStringLength = 4096;
constexpr size_t kSaveMaxRecordFields = 16;
constexpr size_t kSaveMaxRecordBytes = 4096;
constexpr size_t kSaveMaxKeys = 128;
constexpr size_t kSaveMaxTotalBytes = 65536;

enum class SaveValueKind { String, Int, Bool };

struct SaveValue {
  SaveValueKind kind = SaveValueKind::String;
  std::string text;
  int integer = 0;
  bool boolean = false;

  static SaveValue make_string(std::string value) {
    return SaveValue{SaveValueKind::String, std::move(value), 0, false};
  }
  static SaveValue make_int(int value) {
    return SaveValue{SaveValueKind::Int, {}, value, false};
  }
  static SaveValue make_bool(bool value) {
    return SaveValue{SaveValueKind::Bool, {}, 0, value};
  }
  bool operator==(const SaveValue&) const = default;
};

struct SaveRecord {
  std::map<std::string, SaveValue> fields;
  bool operator==(const SaveRecord&) const = default;
};

struct SaveCallRecord {
  std::string op;
  std::string key;
  bool ok = true;
  std::string code;
  bool operator==(const SaveCallRecord&) const = default;
};

class ISave {
 public:
  virtual ~ISave() = default;
  virtual Result get_string(std::string_view key, std::string* out) = 0;
  virtual Result set_string(std::string_view key, std::string_view value) = 0;
  virtual Result get_int(std::string_view key, int* out) = 0;
  virtual Result set_int(std::string_view key, int value) = 0;
  virtual Result get_record(std::string_view key, SaveRecord* out) = 0;
  virtual Result set_record(std::string_view key, const SaveRecord& record) = 0;
  virtual Result remove(std::string_view key) = 0;
  virtual Result keys(std::vector<std::string>* out) = 0;
};

class SaveCore final : public ISave {
 public:
  explicit SaveCore(std::string mod_id = "mod", std::string profile_id = "profile")
      : mod_id_(std::move(mod_id)), profile_id_(std::move(profile_id)) {}
  Result get_string(std::string_view key, std::string* out) override;
  Result set_string(std::string_view key, std::string_view value) override;
  Result get_int(std::string_view key, int* out) override;
  Result set_int(std::string_view key, int value) override;
  Result get_record(std::string_view key, SaveRecord* out) override;
  Result set_record(std::string_view key, const SaveRecord& record) override;
  Result remove(std::string_view key) override;
  Result keys(std::vector<std::string>* out) override;

  const std::string& mod_id() const { return mod_id_; }
  const std::string& profile_id() const { return profile_id_; }
  // Sidecar record namespace for this mod inside the profile's sidecar.
  std::string namespace_id() const { return "gtts:" + mod_id_; }
  size_t stored_bytes() const;

 private:
  enum class EntryKind { String, Int, Record };
  struct Entry {
    EntryKind kind = EntryKind::String;
    std::string text;
    int integer = 0;
    SaveRecord record;
  };
  Result check_key(std::string_view key) const;
  size_t entry_bytes(const std::string& key, const Entry& entry) const;
  std::string mod_id_;
  std::string profile_id_;
  std::map<std::string, Entry> entries_;
};

class SaveDouble final : public ISave {
 public:
  explicit SaveDouble(std::string mod_id = "mod", std::string profile_id = "profile")
      : mod_id_(std::move(mod_id)), profile_id_(std::move(profile_id)) {}
  Result get_string(std::string_view key, std::string* out) override;
  Result set_string(std::string_view key, std::string_view value) override;
  Result get_int(std::string_view key, int* out) override;
  Result set_int(std::string_view key, int value) override;
  Result get_record(std::string_view key, SaveRecord* out) override;
  Result set_record(std::string_view key, const SaveRecord& record) override;
  Result remove(std::string_view key) override;
  Result keys(std::vector<std::string>* out) override;

  const std::vector<SaveCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<SaveCallRecord>& expected) const;

 private:
  enum class EntryKind { String, Int, Record };
  struct Entry {
    EntryKind kind = EntryKind::String;
    std::string text;
    int integer = 0;
    SaveRecord record;
  };
  Result check_key(std::string_view key) const;
  size_t entry_bytes(const std::string& key, const Entry& entry) const;
  void log(const char* op, std::string_view key, const Result& r);
  std::string mod_id_;
  std::string profile_id_;
  std::map<std::string, Entry> entries_;
  std::vector<SaveCallRecord> calls_;
};

}  // namespace gtts
