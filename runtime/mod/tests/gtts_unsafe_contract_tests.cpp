// Shared contract tests: live devtools/fs/json/mem implementations and their
// standalone doubles must produce identical results/observations and matching
// call records for the same scenarios.
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "mod/api/gtts_unsafe.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gtts;

struct Observation {
  std::vector<std::string> outcomes;
  bool operator==(const Observation&) const = default;
};

static std::string describe(const Result& r) {
  return r.ok ? "ok" : "error:" + r.code;
}

static void note(Observation& obs, const Result& r, const std::string& value = {}) {
  obs.outcomes.push_back(describe(r) + (value.empty() ? "" : ":" + value));
}

struct StateStub final : IDevtoolsState {
  bool get(std::string_view key, std::string* out) const override {
    if (key == "frame" || key == "credits") {
      if (out) *out = "0";
      return true;
    }
    return false;
  }
};

static Observation devtools_scenario(IDevtools& devtools) {
  Observation obs;
  note(obs, call_devtools_log(devtools, "info", "race start"));
  note(obs, call_devtools_log(devtools, "verbose", "x"));
  note(obs, call_devtools_log(devtools, "info", "  "));
  note(obs, call_devtools_mark(devtools, "frame_start"));
  note(obs, call_devtools_mark(devtools, ""));
  note(obs, call_devtools_assert(devtools, true, "holds"));
  note(obs, call_devtools_assert(devtools, false, "broken"));
  std::string value;
  note(obs, call_devtools_state(devtools, "frame", &value), value);
  note(obs, call_devtools_state(devtools, "missing_key", &value));
  StateSnapshot snap;
  Result r = call_devtools_snapshot(devtools, &snap);
  note(obs, r, r.ok ? std::to_string(snap.frame) + "," + std::to_string(snap.logs) + "," +
                          std::to_string(snap.marks) + "," + std::to_string(snap.failures) : "");
  return obs;
}

static Observation fs_scenario(IUnsafeFs& fs) {
  Observation obs;
  std::string text;
  std::vector<std::string> names;
  bool present = false;
  Result r;
  r = call_fs_read_text(fs, "readme.txt", &text);
  note(obs, r, r.ok ? text : "");
  r = call_fs_read_text(fs, "missing.txt", &text);
  note(obs, r);
  r = call_fs_read_text(fs, "../secret.txt", &text);
  note(obs, r);
  r = call_fs_read_text(fs, "game/info.txt", &text);
  note(obs, r, r.ok ? text : "");
  r = call_fs_write_text(fs, "data/note.txt", "hello");
  note(obs, r);
  r = call_fs_read_text(fs, "data/note.txt", &text);
  note(obs, r, r.ok ? text : "");
  r = call_fs_write_text(fs, "readme.txt", "x");
  note(obs, r);
  r = call_fs_list(fs, "data", &names);
  std::string joined;
  for (size_t i = 0; i < names.size(); ++i) {
    if (i) joined += ",";
    joined += names[i];
  }
  note(obs, r, joined);
  r = call_fs_list(fs, "missing_dir", &names);
  note(obs, r);
  r = call_fs_exists(fs, "readme.txt", &present);
  note(obs, r, present ? "true" : "false");
  r = call_fs_exists(fs, "missing.txt", &present);
  note(obs, r, present ? "true" : "false");
  r = call_fs_exists(fs, "../secret.txt", &present);
  note(obs, r);
  return obs;
}

static Observation json_scenario(IJson& json) {
  Observation obs;
  JsonValue parsed;
  std::string encoded;
  Result r;
  r = call_json_parse(json, "{\"b\":2,\"a\":[1,true,null,\"x\"]}", &parsed);
  note(obs, r);
  r = call_json_stringify(json, parsed, &encoded);
  note(obs, r, r.ok ? encoded : "");
  r = call_json_parse(json, "{", &parsed);
  note(obs, r);
  r = call_json_parse(json, "", &parsed);
  note(obs, r);
  std::string deep;
  for (int i = 0; i < 33; ++i) deep.push_back('[');
  deep += "1";
  for (int i = 0; i < 33; ++i) deep.push_back(']');
  r = call_json_parse(json, deep, &parsed);
  note(obs, r);
  r = call_json_parse(json, std::string(kJsonMaxBytes + 1, ' '), &parsed);
  note(obs, r);
  r = call_json_stringify(json, JsonValue::number_value(std::nan("")), &encoded);
  note(obs, r);
  JsonValue nested = JsonValue::array_value({});
  for (int i = 0; i < 40; ++i) nested = JsonValue::array_value({std::move(nested)});
  r = call_json_stringify(json, nested, &encoded);
  note(obs, r);
  r = call_json_stringify(json, JsonValue::string_value(std::string(kJsonMaxBytes, 'x')), &encoded);
  note(obs, r);
  return obs;
}

static Observation mem_scenario(IUnsafeMem& mem) {
  Observation obs;
  int value = 0;
  std::string hex;
  Result r;
  r = call_mem_read_int(mem, "test_block", 0, &value);
  note(obs, r, r.ok ? std::to_string(value) : "");
  note(obs, call_mem_write_int(mem, "test_block", 4, 0x12345678));
  r = call_mem_read_int(mem, "test_block", 4, &value);
  note(obs, r, r.ok ? std::to_string(value) : "");
  r = call_mem_read_bytes(mem, "test_block", 4, 4, &hex);
  note(obs, r, r.ok ? hex : "");
  note(obs, call_mem_read_int(mem, "test_block", 2, &value));
  note(obs, call_mem_read_int(mem, "test_block", 64, &value));
  r = call_mem_read_int(mem, "ro_block", 0, &value);
  note(obs, r, r.ok ? std::to_string(value) : "");
  note(obs, call_mem_write_int(mem, "ro_block", 0, 1));
  note(obs, call_mem_read_int(mem, "denied_block", 0, &value));
  note(obs, call_mem_read_int(mem, "missing_range", 0, &value));
  note(obs, call_mem_write_int(mem, "missing_range", 0, 1));
  note(obs, call_mem_read_bytes(mem, "missing_range", 0, 1, &hex));
  note(obs, call_mem_read_int(mem, "Bad Range", 0, &value));
  return obs;
}

static void add_devtools(std::vector<DevtoolsCallRecord>& out, const char* op, bool ok, const char* code) {
  out.push_back(DevtoolsCallRecord{op, ok, code});
}
static void add_fs(std::vector<FsCallRecord>& out, const char* op, const char* path, bool ok, const char* code) {
  out.push_back(FsCallRecord{op, path, ok, code});
}
static void add_json(std::vector<JsonCallRecord>& out, const char* op, bool ok, const char* code) {
  out.push_back(JsonCallRecord{op, ok, code});
}
static void add_mem(std::vector<MemCallRecord>& out, const char* op, const char* range, int offset, int length,
                    bool ok, const char* code) {
  out.push_back(MemCallRecord{op, range, offset, length, ok, code});
}

int main() {
  // devtools: core with fixture state vs double.
  StateStub state_stub;
  DevtoolsCore devtools_core(&state_stub);
  DevtoolsDouble devtools_dbl;
  const Observation d_live = devtools_scenario(devtools_core);
  const Observation d_dbl = devtools_scenario(devtools_dbl);
  CHECK(d_live == d_dbl);
  std::vector<DevtoolsCallRecord> d_expected;
  add_devtools(d_expected, "log", true, "");
  add_devtools(d_expected, "mark", true, "");
  add_devtools(d_expected, "assert", true, "");
  add_devtools(d_expected, "assert", false, "assertion_failed");
  add_devtools(d_expected, "state", true, "");
  add_devtools(d_expected, "state", false, "unknown_state_key");
  add_devtools(d_expected, "snapshot", true, "");
  CHECK(devtools_dbl.expect_calls(d_expected).empty());
  if (!devtools_dbl.expect_calls(d_expected).empty()) {
    std::fprintf(stderr, "devtools calls: %s\n", devtools_dbl.expect_calls(d_expected).c_str());
  }

  // fs: sandbox temp tree vs double.
  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::path root = fs::temp_directory_path(ec) / "gt-gtts-unsafe-contract";
  fs::remove_all(root, ec);
  const fs::path mod_dir = root / "mod";
  const fs::path data_dir = root / "data";
  const fs::path game_dir = root / "game";
  fs::create_directories(mod_dir, ec);
  fs::create_directories(data_dir, ec);
  fs::create_directories(game_dir, ec);
  auto put = [](const fs::path& p, const std::string& text) {
    std::ofstream out(p, std::ios::binary);
    out << text;
  };
  put(mod_dir / "readme.txt", "GTTS UI mod");
  put(game_dir / "info.txt", "GT game data");
  put(data_dir / "state.txt", "saved");
  FsSandbox fs_core(FsRoots{mod_dir.string(), data_dir.string(), game_dir.string(), true});
  FsDouble fs_dbl;
  fs_dbl.set_permission(true);
  const Observation f_live = fs_scenario(fs_core);
  const Observation f_dbl = fs_scenario(fs_dbl);
  CHECK(f_live == f_dbl);
  if (!(f_live == f_dbl)) {
    for (size_t i = 0; i < f_live.outcomes.size() && i < f_dbl.outcomes.size(); ++i) {
      if (f_live.outcomes[i] != f_dbl.outcomes[i]) {
        std::fprintf(stderr, "fs observation %zu: live=%s double=%s\n", i, f_live.outcomes[i].c_str(),
                     f_dbl.outcomes[i].c_str());
      }
    }
  }
  std::vector<FsCallRecord> f_expected;
  add_fs(f_expected, "readText", "readme.txt", true, "");
  add_fs(f_expected, "readText", "missing.txt", false, "not_found");
  add_fs(f_expected, "readText", "game/info.txt", true, "");
  add_fs(f_expected, "writeText", "data/note.txt", true, "");
  add_fs(f_expected, "readText", "data/note.txt", true, "");
  add_fs(f_expected, "writeText", "readme.txt", false, "path_denied");
  add_fs(f_expected, "list", "data", true, "");
  add_fs(f_expected, "list", "missing_dir", false, "not_found");
  add_fs(f_expected, "exists", "readme.txt", true, "");
  add_fs(f_expected, "exists", "missing.txt", true, "");
  CHECK(fs_dbl.expect_calls(f_expected).empty());
  if (!fs_dbl.expect_calls(f_expected).empty()) {
    std::fprintf(stderr, "fs calls: %s\n", fs_dbl.expect_calls(f_expected).c_str());
  }
  fs::remove_all(root, ec);

  // json: codec vs double.
  JsonCodec json_core(true);
  JsonDouble json_dbl;
  json_dbl.set_permission(true);
  const Observation j_live = json_scenario(json_core);
  const Observation j_dbl = json_scenario(json_dbl);
  CHECK(j_live == j_dbl);
  if (!(j_live == j_dbl)) {
    for (size_t i = 0; i < j_live.outcomes.size() && i < j_dbl.outcomes.size(); ++i) {
      if (j_live.outcomes[i] != j_dbl.outcomes[i]) {
        std::fprintf(stderr, "json observation %zu: live=%s double=%s\n", i, j_live.outcomes[i].c_str(),
                     j_dbl.outcomes[i].c_str());
      }
    }
  }
  std::vector<JsonCallRecord> j_expected;
  add_json(j_expected, "parse", true, "");
  add_json(j_expected, "stringify", true, "");
  add_json(j_expected, "parse", false, "invalid_json");
  add_json(j_expected, "parse", false, "invalid_input");
  add_json(j_expected, "parse", false, "depth_exceeded");
  add_json(j_expected, "parse", false, "size_exceeded");
  add_json(j_expected, "stringify", false, "unsupported_value");
  add_json(j_expected, "stringify", false, "depth_exceeded");
  add_json(j_expected, "stringify", false, "size_exceeded");
  CHECK(json_dbl.expect_calls(j_expected).empty());
  if (!json_dbl.expect_calls(j_expected).empty()) {
    std::fprintf(stderr, "json calls: %s\n", json_dbl.expect_calls(j_expected).c_str());
  }

  // mem: core vs double.
  std::vector<uint8_t> test_block(64, 0), ro_block(64, 0), denied_block(16, 0);
  MemCore mem_core(true);
  mem_core.add_range(MemRange{"test_block", test_block.data(), test_block.size(), true, true});
  mem_core.add_range(MemRange{"ro_block", ro_block.data(), ro_block.size(), true, false});
  mem_core.add_range(MemRange{"denied_block", denied_block.data(), denied_block.size(), false, true});
  MemDouble mem_dbl;
  mem_dbl.set_permission(true);
  const Observation m_live = mem_scenario(mem_core);
  const Observation m_dbl = mem_scenario(mem_dbl);
  CHECK(m_live == m_dbl);
  if (!(m_live == m_dbl)) {
    for (size_t i = 0; i < m_live.outcomes.size() && i < m_dbl.outcomes.size(); ++i) {
      if (m_live.outcomes[i] != m_dbl.outcomes[i]) {
        std::fprintf(stderr, "mem observation %zu: live=%s double=%s\n", i, m_live.outcomes[i].c_str(),
                     m_dbl.outcomes[i].c_str());
      }
    }
  }
  std::vector<MemCallRecord> m_expected;
  add_mem(m_expected, "readInt", "test_block", 0, 4, true, "");
  add_mem(m_expected, "writeInt", "test_block", 4, 4, true, "");
  add_mem(m_expected, "readInt", "test_block", 4, 4, true, "");
  add_mem(m_expected, "readBytes", "test_block", 4, 4, true, "");
  add_mem(m_expected, "readInt", "test_block", 2, 4, false, "misaligned");
  add_mem(m_expected, "readInt", "test_block", 64, 4, false, "out_of_range");
  add_mem(m_expected, "readInt", "ro_block", 0, 4, true, "");
  add_mem(m_expected, "writeInt", "ro_block", 0, 4, false, "denied");
  add_mem(m_expected, "readInt", "denied_block", 0, 4, false, "denied");
  add_mem(m_expected, "readInt", "missing_range", 0, 4, false, "unknown_range");
  add_mem(m_expected, "writeInt", "missing_range", 0, 4, false, "unknown_range");
  add_mem(m_expected, "readBytes", "missing_range", 0, 1, false, "unknown_range");
  CHECK(mem_dbl.expect_calls(m_expected).empty());
  if (!mem_dbl.expect_calls(m_expected).empty()) {
    std::fprintf(stderr, "mem calls: %s\n", mem_dbl.expect_calls(m_expected).c_str());
  }

  // V11 C1 regression: every core and double defaults to permission denied.
  {
    FsSandbox default_fs(FsRoots{mod_dir.string(), data_dir.string(), game_dir.string(), false});
    FsDouble default_fs_dbl;
    std::string denied_text;
    CHECK(describe(default_fs.read_text("readme.txt", &denied_text)) == "error:permission_denied");
    CHECK(describe(default_fs_dbl.read_text("readme.txt", &denied_text)) == "error:permission_denied");
    JsonCodec default_json;
    JsonDouble default_json_dbl;
    JsonValue default_value;
    CHECK(describe(default_json.parse("{}", &default_value)) == "error:permission_denied");
    CHECK(describe(default_json_dbl.parse("{}", &default_value)) == "error:permission_denied");
    MemCore default_mem;
    MemDouble default_mem_dbl;
    int default_int = 0;
    CHECK(describe(call_mem_read_int(default_mem, "test_block", 0, &default_int)) == "error:denied");
    CHECK(describe(call_mem_read_int(default_mem_dbl, "test_block", 0, &default_int)) == "error:denied");

    ModGrant full_grant;
    full_grant.mod_id = "contract";
    full_grant.permissions = {"fs", "json", "mem"};
    full_grant.unsafe = true;
    full_grant.player_granted = true;
    FsDouble granted_fs;
    granted_fs.set_grant(full_grant);
    CHECK(describe(granted_fs.read_text("readme.txt", &denied_text)) == "ok");
    JsonDouble granted_json;
    granted_json.set_grant(full_grant);
    CHECK(describe(granted_json.parse("{}", &default_value)) == "ok");
    CHECK(describe(granted_json.parse("\"\\u0000\"", &default_value)) == "error:invalid_json");
    std::string bad_utf8 = "\"";
    bad_utf8.push_back(static_cast<char>(0xff));
    bad_utf8.push_back('"');
    CHECK(describe(granted_json.parse(bad_utf8, &default_value)) == "error:invalid_json");
    MemDouble granted_mem;
    granted_mem.set_grant(full_grant);
    CHECK(describe(call_mem_read_int(granted_mem, "test_block", 0, &default_int)) == "ok");
    DevtoolsDouble capped_dbl;
    for (int i = 0; i < 300; ++i) {
      CHECK(capped_dbl.log(LogLevel::Info, "entry-" + std::to_string(i)).ok);
    }
    CHECK(capped_dbl.logs().size() == kDevtoolsMaxEntries);
    CHECK(capped_dbl.dropped_logs() == 44);
    CHECK(capped_dbl.calls().size() == kDevtoolsMaxEntries);
    CHECK(capped_dbl.dropped_calls() == 44);
    capped_dbl.clear();
    CHECK(capped_dbl.calls().empty() && capped_dbl.logs().empty() && capped_dbl.dropped() == 0);
  }

  // Tampered expectation is detected by each double's call contract.
  auto bad_devtools = d_expected;
  bad_devtools[0].ok = false;
  CHECK(!devtools_dbl.expect_calls(bad_devtools).empty());
  auto bad_fs = f_expected;
  bad_fs[0].path = "other";
  CHECK(!fs_dbl.expect_calls(bad_fs).empty());
  auto bad_json = j_expected;
  bad_json[0].code = "other";
  CHECK(!json_dbl.expect_calls(bad_json).empty());
  auto bad_mem = m_expected;
  bad_mem[0].offset = 8;
  CHECK(!mem_dbl.expect_calls(bad_mem).empty());

  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_contract_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_contract_tests: PASS (devtools/fs/json/mem live vs double)\n");
  return 0;
}
