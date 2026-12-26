// gtts:devtools and gtts:unsafe/{fs,json,mem} runtime interfaces, typed
// adapters, live implementations and test doubles. MIT licensed.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

// ---------------------------------------------------------------------------
// gtts:devtools

constexpr size_t kDevtoolsMaxTextLength = 1024;
constexpr size_t kDevtoolsMaxKeyLength = 64;
// Retention caps: oldest entries are dropped once either bound is exceeded.
constexpr size_t kDevtoolsMaxEntries = 256;
constexpr size_t kDevtoolsMaxRetainedBytes = 256 * 1024;

enum class LogLevel { Debug, Info, Warn, Error };
bool parse_log_level(std::string_view name, LogLevel* out);
const char* log_level_name(LogLevel level);
bool devtools_valid_key(std::string_view key);

struct LogRecord {
  LogLevel level = LogLevel::Info;
  std::string message;
  bool operator==(const LogRecord&) const = default;
};

struct StateSnapshot {
  int frame = 0;
  int logs = 0;
  int marks = 0;
  int failures = 0;
  bool operator==(const StateSnapshot&) const = default;
};

class IDevtoolsState {
 public:
  virtual ~IDevtoolsState() = default;
  virtual bool get(std::string_view key, std::string* out) const = 0;
};

class IDevtools {
 public:
  virtual ~IDevtools() = default;
  virtual Result log(LogLevel level, std::string_view message) = 0;
  virtual Result mark(std::string_view label) = 0;
  virtual Result check(bool condition, std::string_view message) = 0;
  virtual Result state(std::string_view key, std::string* out) = 0;
  virtual Result snapshot(StateSnapshot* out) = 0;
};

class DevtoolsCore final : public IDevtools {
 public:
  explicit DevtoolsCore(const IDevtoolsState* state = nullptr) : state_(state) {}
  void set_state(const IDevtoolsState* state) { state_ = state; }
  Result log(LogLevel level, std::string_view message) override;
  Result mark(std::string_view label) override;
  Result check(bool condition, std::string_view message) override;
  Result state(std::string_view key, std::string* out) override;
  Result snapshot(StateSnapshot* out) override;
  const std::vector<LogRecord>& logs() const { return logs_; }
  const std::vector<std::string>& marks() const { return marks_; }
  const std::vector<std::string>& failures() const { return failures_; }
  size_t dropped_logs() const { return dropped_logs_; }
  size_t dropped_marks() const { return dropped_marks_; }
  size_t dropped_failures() const { return dropped_failures_; }
  size_t dropped() const { return dropped_logs_ + dropped_marks_ + dropped_failures_; }
  void clear();

 private:
  void retain_log(LogRecord record);
  void retain_mark(std::string label);
  void retain_failure(std::string message);
  const IDevtoolsState* state_ = nullptr;
  std::vector<LogRecord> logs_;
  std::vector<std::string> marks_;
  std::vector<std::string> failures_;
  size_t retained_bytes_ = 0;
  size_t dropped_logs_ = 0;
  size_t dropped_marks_ = 0;
  size_t dropped_failures_ = 0;
};

Result call_devtools_log(IDevtools& devtools, std::string_view level, std::string_view message);
Result call_devtools_mark(IDevtools& devtools, std::string_view label);
Result call_devtools_assert(IDevtools& devtools, bool condition, std::string_view message);
Result call_devtools_state(IDevtools& devtools, std::string_view key, std::string* out);
Result call_devtools_snapshot(IDevtools& devtools, StateSnapshot* out);

struct DevtoolsCallRecord {
  std::string op;
  bool ok = true;
  std::string code;
  bool operator==(const DevtoolsCallRecord&) const = default;
};

class DevtoolsDouble final : public IDevtools {
 public:
  DevtoolsDouble() = default;
  Result log(LogLevel level, std::string_view message) override;
  Result mark(std::string_view label) override;
  Result check(bool condition, std::string_view message) override;
  Result state(std::string_view key, std::string* out) override;
  Result snapshot(StateSnapshot* out) override;
  const std::vector<DevtoolsCallRecord>& calls() const { return calls_; }
  const std::vector<LogRecord>& logs() const { return logs_; }
  const std::vector<std::string>& marks() const { return marks_; }
  const std::vector<std::string>& failures() const { return failures_; }
  size_t dropped_logs() const { return dropped_logs_; }
  size_t dropped_marks() const { return dropped_marks_; }
  size_t dropped_failures() const { return dropped_failures_; }
  size_t dropped_calls() const { return dropped_calls_; }
  size_t dropped() const { return dropped_logs_ + dropped_marks_ + dropped_failures_ + dropped_calls_; }
  void clear();
  std::string expect_calls(const std::vector<DevtoolsCallRecord>& expected) const;

 private:
  Result finish(const char* op, const Result& result);
  void retain_log(LogRecord record);
  void retain_mark(std::string label);
  void retain_failure(std::string message);
  std::vector<LogRecord> logs_;
  std::vector<std::string> marks_;
  std::vector<std::string> failures_;
  std::vector<DevtoolsCallRecord> calls_;
  size_t retained_bytes_ = 0;
  size_t retained_call_bytes_ = 0;
  size_t dropped_logs_ = 0;
  size_t dropped_marks_ = 0;
  size_t dropped_failures_ = 0;
  size_t dropped_calls_ = 0;
};

// ---------------------------------------------------------------------------
// gtts:unsafe/fs

constexpr size_t kFsMaxFileBytes = 1048576;
constexpr size_t kFsMaxPathLength = 512;

class IUnsafeFs {
 public:
  virtual ~IUnsafeFs() = default;
  virtual Result read_text(std::string_view path, std::string* out) = 0;
  virtual Result write_text(std::string_view path, std::string_view content) = 0;
  virtual Result list(std::string_view path, std::vector<std::string>* out) = 0;
  virtual Result exists(std::string_view path, bool* out) = 0;
};

struct FsRoots {
  std::string mod_dir;   // read-only own folder
  std::string data_dir;  // read/write own data folder (virtual prefix data/)
  std::string game_dir;  // read-only game data (virtual prefix game/)
  bool permission_granted = false;
};

class FsSandbox final : public IUnsafeFs {
 public:
  explicit FsSandbox(FsRoots roots) : roots_(std::move(roots)) {}
  void set_permission(bool granted) { roots_.permission_granted = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("fs", true)); }
  Result read_text(std::string_view path, std::string* out) override;
  Result write_text(std::string_view path, std::string_view content) override;
  Result list(std::string_view path, std::vector<std::string>* out) override;
  Result exists(std::string_view path, bool* out) override;

 private:
  enum class Access { Read, Write };
  struct Resolved {
    std::string root;
    std::string rel;
    bool is_data = false;
  };
  Result resolve(std::string_view path, Access access, Resolved* out) const;
  FsRoots roots_;
};

Result call_fs_read_text(IUnsafeFs& fs, std::string_view path, std::string* out);
Result call_fs_write_text(IUnsafeFs& fs, std::string_view path, std::string_view content);
Result call_fs_list(IUnsafeFs& fs, std::string_view path, std::vector<std::string>* out);
Result call_fs_exists(IUnsafeFs& fs, std::string_view path, bool* out);

struct FsCallRecord {
  std::string op;
  std::string path;
  bool ok = true;
  std::string code;
  bool operator==(const FsCallRecord&) const = default;
};

class FsDouble final : public IUnsafeFs {
 public:
  FsDouble();
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("fs", true)); }
  Result read_text(std::string_view path, std::string* out) override;
  Result write_text(std::string_view path, std::string_view content) override;
  Result list(std::string_view path, std::vector<std::string>* out) override;
  Result exists(std::string_view path, bool* out) override;
  const std::vector<FsCallRecord>& calls() const { return calls_; }
  const std::vector<std::pair<std::string, std::string>>& files() const { return files_; }
  std::string expect_calls(const std::vector<FsCallRecord>& expected) const;

 private:
  Result finish(const char* op, std::string_view path, const Result& result);
  bool permission_granted_ = false;
  std::vector<std::pair<std::string, std::string>> files_;
  std::vector<FsCallRecord> calls_;
};

// ---------------------------------------------------------------------------
// gtts:unsafe/json

constexpr size_t kJsonMaxBytes = 65536;
constexpr int kJsonMaxDepth = 32;

struct JsonValue {
  enum class Kind { Null, Bool, Number, String, Array, Object };
  Kind kind = Kind::Null;
  bool boolean = false;
  double number = 0.0;
  std::string string;
  std::vector<JsonValue> array;
  std::vector<std::pair<std::string, JsonValue>> object;

  static JsonValue null() { return JsonValue{}; }
  static JsonValue boolean_value(bool v);
  static JsonValue number_value(double v);
  static JsonValue string_value(std::string v);
  static JsonValue array_value(std::vector<JsonValue> v);
  static JsonValue object_value(std::vector<std::pair<std::string, JsonValue>> v);
};

class IJson {
 public:
  virtual ~IJson() = default;
  virtual Result parse(std::string_view text, JsonValue* out) = 0;
  virtual Result stringify(const JsonValue& value, std::string* out) = 0;
};

class JsonCodec final : public IJson {
 public:
  explicit JsonCodec(bool permission_granted = false) : permission_granted_(permission_granted) {}
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("json", true)); }
  Result parse(std::string_view text, JsonValue* out) override;
  Result stringify(const JsonValue& value, std::string* out) override;

 private:
  bool permission_granted_ = false;
};

Result call_json_parse(IJson& json, std::string_view text, JsonValue* out);
Result call_json_stringify(IJson& json, const JsonValue& value, std::string* out);

struct JsonCallRecord {
  std::string op;
  bool ok = true;
  std::string code;
  bool operator==(const JsonCallRecord&) const = default;
};

class JsonDouble final : public IJson {
 public:
  JsonDouble() = default;
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("json", true)); }
  Result parse(std::string_view text, JsonValue* out) override;
  Result stringify(const JsonValue& value, std::string* out) override;
  const std::vector<JsonCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<JsonCallRecord>& expected) const;

 private:
  bool permission_granted_ = false;
  std::vector<JsonCallRecord> calls_;
};

// ---------------------------------------------------------------------------
// gtts:unsafe/mem

constexpr size_t kMemMaxBytesPerRead = 256;
constexpr size_t kMemMaxRangeBytes = 64 * 1024 * 1024;

bool mem_valid_range_name(std::string_view name);

class IUnsafeMem {
 public:
  virtual ~IUnsafeMem() = default;
  virtual Result read_int(std::string_view range, int offset, int* out) = 0;
  virtual Result write_int(std::string_view range, int offset, int value) = 0;
  virtual Result read_bytes(std::string_view range, int offset, int length, std::string* out) = 0;
};

struct MemRange {
  std::string name;
  uint8_t* data = nullptr;
  size_t size = 0;
  bool readable = false;
  bool writable = false;
};

class MemCore final : public IUnsafeMem {
 public:
  explicit MemCore(bool permission_granted = false) : permission_granted_(permission_granted) {}
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("mem", true)); }
  bool add_range(MemRange range);
  void clear_ranges() { ranges_.clear(); }
  Result read_int(std::string_view range, int offset, int* out) override;
  Result write_int(std::string_view range, int offset, int value) override;
  Result read_bytes(std::string_view range, int offset, int length, std::string* out) override;

 private:
  MemRange* find_range(std::string_view name);
  bool permission_granted_ = false;
  std::vector<MemRange> ranges_;
};

Result call_mem_read_int(IUnsafeMem& mem, std::string_view range, int offset, int* out);
Result call_mem_write_int(IUnsafeMem& mem, std::string_view range, int offset, int value);
Result call_mem_read_bytes(IUnsafeMem& mem, std::string_view range, int offset, int length, std::string* out);

struct MemCallRecord {
  std::string op;
  std::string range;
  int offset = 0;
  int length = 0;
  bool ok = true;
  std::string code;
  bool operator==(const MemCallRecord&) const = default;
};

class MemDouble final : public IUnsafeMem {
 public:
  MemDouble();
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("mem", true)); }
  Result read_int(std::string_view range, int offset, int* out) override;
  Result write_int(std::string_view range, int offset, int value) override;
  Result read_bytes(std::string_view range, int offset, int length, std::string* out) override;
  const std::vector<MemCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<MemCallRecord>& expected) const;

 private:
  struct Range {
    std::string name;
    std::vector<uint8_t> bytes;
    bool readable = true;
    bool writable = true;
  };
  Range* find_range(std::string_view name);
  void finish(const char* op, std::string_view range, int offset, int length, const Result& result);
  bool permission_granted_ = false;
  std::vector<Range> ranges_;
  std::vector<MemCallRecord> calls_;
};

}  // namespace gtts
