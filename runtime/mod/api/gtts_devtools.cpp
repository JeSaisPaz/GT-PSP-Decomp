// gtts:devtools live implementation: structured logs, marks, assertions and
// read-only curated state queries. Never mutates game state. MIT licensed.
#include "mod/api/gtts_unsafe.hpp"

#include <cstdlib>

namespace gtts {

namespace {

bool is_blank_text(std::string_view text) {
  for (char c : text) {
    if (c != ' ' && c != '\t' && c != '\n' && c != '\r') return false;
  }
  return true;
}

size_t entry_count(const std::vector<LogRecord>& logs, const std::vector<std::string>& marks,
                   const std::vector<std::string>& failures) {
  return logs.size() + marks.size() + failures.size();
}

void evict_devtools(std::vector<LogRecord>& logs, std::vector<std::string>& marks,
                    std::vector<std::string>& failures, size_t& retained_bytes,
                    size_t& dropped_logs, size_t& dropped_marks, size_t& dropped_failures) {
  while (entry_count(logs, marks, failures) > kDevtoolsMaxEntries ||
         retained_bytes > kDevtoolsMaxRetainedBytes) {
    if (!logs.empty()) {
      retained_bytes -= logs.front().message.size();
      logs.erase(logs.begin());
      ++dropped_logs;
    } else if (!marks.empty()) {
      retained_bytes -= marks.front().size();
      marks.erase(marks.begin());
      ++dropped_marks;
    } else if (!failures.empty()) {
      retained_bytes -= failures.front().size();
      failures.erase(failures.begin());
      ++dropped_failures;
    } else {
      break;
    }
  }
}

Result validate_text(const char* field, std::string_view text) {
  if (text.empty() || is_blank_text(text)) {
    return Result::fail("invalid_message", std::string(field) + " must not be empty");
  }
  if (text.size() > kDevtoolsMaxTextLength) {
    return Result::fail("text_too_long", std::string(field) + " must be at most 1024 characters");
  }
  return Result::success();
}

bool parse_int_text(std::string_view text, int* out) {
  if (text.empty()) return false;
  size_t i = 0;
  bool negative = false;
  if (text[0] == '-') {
    negative = true;
    i = 1;
    if (i == text.size()) return false;
  }
  long long value = 0;
  for (; i < text.size(); ++i) {
    char c = text[i];
    if (c < '0' || c > '9') return false;
    value = value * 10 + (c - '0');
    if (value > 2147483648LL) return false;
  }
  if (negative) value = -value;
  if (value < -2147483648LL || value > 2147483647LL) return false;
  if (out) *out = static_cast<int>(value);
  return true;
}

}  // namespace

bool parse_log_level(std::string_view name, LogLevel* out) {
  if (name == "debug") {
    if (out) *out = LogLevel::Debug;
    return true;
  }
  if (name == "info") {
    if (out) *out = LogLevel::Info;
    return true;
  }
  if (name == "warn") {
    if (out) *out = LogLevel::Warn;
    return true;
  }
  if (name == "error") {
    if (out) *out = LogLevel::Error;
    return true;
  }
  return false;
}

const char* log_level_name(LogLevel level) {
  switch (level) {
    case LogLevel::Debug: return "debug";
    case LogLevel::Info: return "info";
    case LogLevel::Warn: return "warn";
    case LogLevel::Error: return "error";
  }
  return "info";
}

bool devtools_valid_key(std::string_view key) {
  if (key.empty() || key.size() > kDevtoolsMaxKeyLength) return false;
  for (char c : key) {
    bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '-';
    if (!ok) return false;
  }
  return true;
}

void DevtoolsCore::retain_log(LogRecord record) {
  retained_bytes_ += record.message.size();
  logs_.push_back(std::move(record));
  evict_devtools(logs_, marks_, failures_, retained_bytes_, dropped_logs_, dropped_marks_,
                 dropped_failures_);
}

void DevtoolsCore::retain_mark(std::string label) {
  retained_bytes_ += label.size();
  marks_.push_back(std::move(label));
  evict_devtools(logs_, marks_, failures_, retained_bytes_, dropped_logs_, dropped_marks_,
                 dropped_failures_);
}

void DevtoolsCore::retain_failure(std::string message) {
  retained_bytes_ += message.size();
  failures_.push_back(std::move(message));
  evict_devtools(logs_, marks_, failures_, retained_bytes_, dropped_logs_, dropped_marks_,
                 dropped_failures_);
}

void DevtoolsCore::clear() {
  logs_.clear();
  marks_.clear();
  failures_.clear();
  retained_bytes_ = 0;
  dropped_logs_ = dropped_marks_ = dropped_failures_ = 0;
}

Result DevtoolsCore::log(LogLevel level, std::string_view message) {
  retain_log(LogRecord{level, std::string(message)});
  return Result::success();
}

Result DevtoolsCore::mark(std::string_view label) {
  retain_mark(std::string(label));
  return Result::success();
}

Result DevtoolsCore::check(bool condition, std::string_view message) {
  if (!condition) {
    retain_failure(std::string(message));
    return Result::fail("assertion_failed", std::string(message));
  }
  return Result::success();
}

Result DevtoolsCore::state(std::string_view key, std::string* out) {
  if (!state_ || !state_->get(key, out)) {
    return Result::fail("unknown_state_key", "unknown state key: " + std::string(key));
  }
  return Result::success();
}

Result DevtoolsCore::snapshot(StateSnapshot* out) {
  if (!state_) {
    return Result::fail("state_unavailable", "runtime state adapter is not attached");
  }
  StateSnapshot snap;
  std::string frame_text;
  if (state_->get("frame", &frame_text)) {
    int frame = 0;
    if (parse_int_text(frame_text, &frame)) snap.frame = frame;
  }
  snap.logs = static_cast<int>(logs_.size());
  snap.marks = static_cast<int>(marks_.size());
  snap.failures = static_cast<int>(failures_.size());
  if (out) *out = snap;
  return Result::success();
}

Result call_devtools_log(IDevtools& devtools, std::string_view level, std::string_view message) {
  LogLevel parsed;
  if (!parse_log_level(level, &parsed)) {
    return Result::fail("invalid_level", "unknown log level: " + std::string(level));
  }
  Result r = validate_text("message", message);
  if (!r.ok) return r;
  return devtools.log(parsed, message);
}

Result call_devtools_mark(IDevtools& devtools, std::string_view label) {
  Result r = validate_text("label", label);
  if (!r.ok) return r;
  return devtools.mark(label);
}

Result call_devtools_assert(IDevtools& devtools, bool condition, std::string_view message) {
  Result r = validate_text("message", message);
  if (!r.ok) return r;
  return devtools.check(condition, message);
}

Result call_devtools_state(IDevtools& devtools, std::string_view key, std::string* out) {
  if (!devtools_valid_key(key)) {
    return Result::fail("invalid_key", "key must match [a-z0-9_.-]{1,64}");
  }
  return devtools.state(key, out);
}

Result call_devtools_snapshot(IDevtools& devtools, StateSnapshot* out) {
  return devtools.snapshot(out);
}

// DevtoolsDouble -------------------------------------------------------------

void DevtoolsDouble::retain_log(LogRecord record) {
  retained_bytes_ += record.message.size();
  logs_.push_back(std::move(record));
  evict_devtools(logs_, marks_, failures_, retained_bytes_, dropped_logs_, dropped_marks_,
                 dropped_failures_);
}

void DevtoolsDouble::retain_mark(std::string label) {
  retained_bytes_ += label.size();
  marks_.push_back(std::move(label));
  evict_devtools(logs_, marks_, failures_, retained_bytes_, dropped_logs_, dropped_marks_,
                 dropped_failures_);
}

void DevtoolsDouble::retain_failure(std::string message) {
  retained_bytes_ += message.size();
  failures_.push_back(std::move(message));
  evict_devtools(logs_, marks_, failures_, retained_bytes_, dropped_logs_, dropped_marks_,
                 dropped_failures_);
}

void DevtoolsDouble::clear() {
  logs_.clear();
  marks_.clear();
  failures_.clear();
  calls_.clear();
  retained_bytes_ = 0;
  retained_call_bytes_ = 0;
  dropped_logs_ = dropped_marks_ = dropped_failures_ = dropped_calls_ = 0;
}

Result DevtoolsDouble::finish(const char* op, const Result& result) {
  DevtoolsCallRecord record{op, result.ok, result.ok ? "" : result.code};
  const size_t bytes = record.op.size() + record.code.size();
  if (calls_.size() >= kDevtoolsMaxEntries || retained_call_bytes_ + bytes > kDevtoolsMaxRetainedBytes) {
    while (!calls_.empty() &&
           (calls_.size() >= kDevtoolsMaxEntries ||
            retained_call_bytes_ + bytes > kDevtoolsMaxRetainedBytes)) {
      retained_call_bytes_ -= calls_.front().op.size() + calls_.front().code.size();
      calls_.erase(calls_.begin());
      ++dropped_calls_;
    }
  }
  retained_call_bytes_ += bytes;
  calls_.push_back(std::move(record));
  return result;
}

Result DevtoolsDouble::log(LogLevel level, std::string_view message) {
  retain_log(LogRecord{level, std::string(message)});
  return finish("log", Result::success());
}

Result DevtoolsDouble::mark(std::string_view label) {
  retain_mark(std::string(label));
  return finish("mark", Result::success());
}

Result DevtoolsDouble::check(bool condition, std::string_view message) {
  if (!condition) {
    retain_failure(std::string(message));
    return finish("assert", Result::fail("assertion_failed", std::string(message)));
  }
  return finish("assert", Result::success());
}

Result DevtoolsDouble::state(std::string_view key, std::string* out) {
  if (key == "frame" || key == "credits") {
    if (out) *out = "0";
    return finish("state", Result::success());
  }
  return finish("state", Result::fail("unknown_state_key", "unknown state key: " + std::string(key)));
}

Result DevtoolsDouble::snapshot(StateSnapshot* out) {
  if (out) {
    out->frame = 0;
    out->logs = static_cast<int>(logs_.size());
    out->marks = static_cast<int>(marks_.size());
    out->failures = static_cast<int>(failures_.size());
  }
  return finish("snapshot", Result::success());
}

std::string DevtoolsDouble::expect_calls(const std::vector<DevtoolsCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op +
             " ok=" + (expected[i].ok ? "1" : "0") + " code=" + expected[i].code + ", got " +
             calls_[i].op + " ok=" + (calls_[i].ok ? "1" : "0") + " code=" + calls_[i].code;
    }
  }
  return {};
}

}  // namespace gtts
