// gtts:devtools and gtts:unsafe/{fs,json,mem} runtime tests: validation,
// sandbox denials (traversal, absolute, symlink, other roots), bounded JSON,
// typed memory ranges and safe devtools semantics.
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#if !defined(_WIN32)
#include <sys/stat.h>
#endif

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

static std::string describe(const Result& r) {
  return r.ok ? "ok" : "error:" + r.code;
}

struct StateStub final : IDevtoolsState {
  std::string frame = "42";
  std::string credits = "1000";
  bool get(std::string_view key, std::string* out) const override {
    if (key == "frame") {
      if (out) *out = frame;
      return true;
    }
    if (key == "credits") {
      if (out) *out = credits;
      return true;
    }
    return false;
  }
};

int main() {
  // devtools: log, mark, assert, state, snapshot and input validation.
  StateStub state_stub;
  DevtoolsCore devtools(&state_stub);
  CHECK(describe(call_devtools_log(devtools, "info", "hello")) == "ok");
  CHECK(describe(call_devtools_log(devtools, "verbose", "hello")) == "error:invalid_level");
  CHECK(describe(call_devtools_log(devtools, "info", "  ")) == "error:invalid_message");
  CHECK(describe(call_devtools_log(devtools, "info", std::string(1025, 'x'))) == "error:text_too_long");
  CHECK(describe(call_devtools_mark(devtools, "frame_start")) == "ok");
  CHECK(describe(call_devtools_mark(devtools, "")) == "error:invalid_message");
  CHECK(describe(call_devtools_assert(devtools, true, "holds")) == "ok");
  CHECK(describe(call_devtools_assert(devtools, false, "broken")) == "error:assertion_failed");
  CHECK(devtools.logs().size() == 1 && devtools.logs()[0].level == LogLevel::Info);
  CHECK(devtools.marks().size() == 1 && devtools.marks()[0] == "frame_start");
  CHECK(devtools.failures().size() == 1 && devtools.failures()[0] == "broken");
  std::string value;
  CHECK(describe(call_devtools_state(devtools, "credits", &value)) == "ok" && value == "1000");
  CHECK(describe(call_devtools_state(devtools, "missing_key", &value)) == "error:unknown_state_key");
  CHECK(describe(call_devtools_state(devtools, "Bad Key", &value)) == "error:invalid_key");
  StateSnapshot snap;
  CHECK(describe(call_devtools_snapshot(devtools, &snap)) == "ok");
  CHECK(snap.frame == 42 && snap.logs == 1 && snap.marks == 1 && snap.failures == 1);
  DevtoolsCore detached;
  CHECK(describe(call_devtools_snapshot(detached, &snap)) == "error:state_unavailable");
  CHECK(describe(call_devtools_state(detached, "frame", &value)) == "error:unknown_state_key");

  // filesystem sandbox on a temporary tree.
  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::path root = fs::temp_directory_path(ec) / "gt-gtts-unsafe-test";
  fs::remove_all(root, ec);
  const fs::path mod_dir = root / "mod";
  const fs::path data_dir = root / "data";
  const fs::path game_dir = root / "game";
  const fs::path outside = root / "outside";
  fs::create_directories(mod_dir, ec);
  fs::create_directories(data_dir, ec);
  fs::create_directories(game_dir, ec);
  fs::create_directories(outside, ec);
  CHECK(!ec);
  auto put = [&](const fs::path& p, const std::string& text) {
    std::ofstream out(p, std::ios::binary);
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    CHECK(out.good());
  };
  put(mod_dir / "readme.txt", "GTTS UI mod");
  put(game_dir / "info.txt", "GT game data");
  put(data_dir / "old.txt", "old");
  put(outside / "secret.txt", "do not read");
  std::error_code link_ec;
  fs::create_symlink(outside / "secret.txt", mod_dir / "escape_link.txt", link_ec);
  const bool symlink_created = !link_ec;
  FsSandbox sandbox(FsRoots{mod_dir.string(), data_dir.string(), game_dir.string(), true});
  std::string text;
  CHECK(describe(call_fs_read_text(sandbox, "readme.txt", &text)) == "ok" && text == "GTTS UI mod");
  CHECK(describe(call_fs_read_text(sandbox, "game/info.txt", &text)) == "ok" && text == "GT game data");
  CHECK(describe(call_fs_read_text(sandbox, "data/old.txt", &text)) == "ok" && text == "old");
  CHECK(describe(call_fs_read_text(sandbox, "missing.txt", &text)) == "error:not_found");
  CHECK(describe(call_fs_read_text(sandbox, "../outside/secret.txt", &text)) == "error:path_denied");
  CHECK(describe(call_fs_read_text(sandbox, "/etc/passwd", &text)) == "error:path_denied");
  CHECK(describe(call_fs_read_text(sandbox, "game/../outside/secret.txt", &text)) == "error:path_denied");
  CHECK(describe(call_fs_read_text(sandbox, "data\\note.txt", &text)) == "error:invalid_path");
  CHECK(describe(call_fs_read_text(sandbox, std::string("a\0b", 3), &text)) == "error:invalid_path");
  CHECK(describe(call_fs_read_text(sandbox, "", &text)) == "error:invalid_path");
  if (symlink_created) {
    CHECK(describe(call_fs_read_text(sandbox, "escape_link.txt", &text)) == "error:path_denied");
    CHECK(describe(call_fs_exists(sandbox, "escape_link.txt", nullptr)) == "error:path_denied");
  }
  CHECK(describe(call_fs_write_text(sandbox, "readme.txt", "x")) == "error:path_denied");
  CHECK(describe(call_fs_write_text(sandbox, "game/info.txt", "x")) == "error:path_denied");
  CHECK(describe(call_fs_write_text(sandbox, "../escape.txt", "x")) == "error:path_denied");
  CHECK(describe(call_fs_write_text(sandbox, "data/sub/note.txt", "hello")) == "ok");
  CHECK(describe(call_fs_read_text(sandbox, "data/sub/note.txt", &text)) == "ok" && text == "hello");
  CHECK(describe(call_fs_write_text(sandbox, "data/note.txt", std::string(kFsMaxFileBytes + 1, 'x'))) == "error:file_too_large");
  put(data_dir / "big.txt", std::string(kFsMaxFileBytes + 1, 'x'));
  CHECK(describe(call_fs_read_text(sandbox, "data/big.txt", &text)) == "error:file_too_large");
  std::vector<std::string> names;
  CHECK(describe(call_fs_list(sandbox, "data", &names)) == "ok");
  CHECK(names.size() == 3 && names[0] == "big.txt" && names[1] == "old.txt" && names[2] == "sub");
  CHECK(describe(call_fs_list(sandbox, "game", &names)) == "ok" && names.size() == 1 && names[0] == "info.txt");
  CHECK(describe(call_fs_list(sandbox, "data/missing", &names)) == "error:not_found");
  bool exists = false;
  CHECK(describe(call_fs_exists(sandbox, "readme.txt", &exists)) == "ok" && exists);
  CHECK(describe(call_fs_exists(sandbox, "missing.txt", &exists)) == "ok" && !exists);
  CHECK(describe(call_fs_exists(sandbox, "../secret.txt", &exists)) == "error:path_denied");
  FsSandbox denied(FsRoots{mod_dir.string(), data_dir.string(), game_dir.string(), false});
  CHECK(describe(call_fs_read_text(denied, "readme.txt", &text)) == "error:permission_denied");
  CHECK(describe(call_fs_write_text(denied, "data/x.txt", "x")) == "error:permission_denied");

  // JSON bounds and round-trip.
  JsonCodec json(true);
  JsonValue parsed;
  CHECK(describe(call_json_parse(json, "{\"answer\": 42, \"ok\": true, \"items\": [1, \"two\", null]}", &parsed)) == "ok");
  CHECK(parsed.kind == JsonValue::Kind::Object && parsed.object.size() == 3);
  std::string encoded;
  CHECK(describe(call_json_stringify(json, parsed, &encoded)) == "ok");
  CHECK(encoded == "{\"answer\":42,\"ok\":true,\"items\":[1,\"two\",null]}");
  JsonValue reparsed;
  CHECK(describe(call_json_parse(json, encoded, &reparsed)) == "ok");
  CHECK(describe(call_json_parse(json, "{", &parsed)) == "error:invalid_json");
  CHECK(describe(call_json_parse(json, "   ", &parsed)) == "error:invalid_input");
  CHECK(describe(call_json_parse(json, "{\"a\":1,}", &parsed)) == "error:invalid_json");
  CHECK(describe(call_json_parse(json, "\"\\u0041\\n\"", &parsed)) == "ok" && parsed.string == "A\n");
  CHECK(describe(call_json_parse(json, std::string(kJsonMaxBytes + 1, ' '), &parsed)) == "error:size_exceeded");
  std::string deep;
  for (int i = 0; i < 33; ++i) deep.push_back('[');
  deep += "1";
  for (int i = 0; i < 33; ++i) deep.push_back(']');
  CHECK(describe(call_json_parse(json, deep, &parsed)) == "error:depth_exceeded");
  std::string ok_deep;
  for (int i = 0; i < 32; ++i) ok_deep.push_back('[');
  ok_deep += "1";
  for (int i = 0; i < 32; ++i) ok_deep.push_back(']');
  CHECK(describe(call_json_parse(json, ok_deep, &parsed)) == "ok");
  CHECK(describe(call_json_stringify(json, JsonValue::number_value(std::nan("")), &encoded)) == "error:unsupported_value");
  CHECK(describe(call_json_stringify(json, JsonValue::string_value(std::string(kJsonMaxBytes, 'x')), &encoded)) == "error:size_exceeded");
  JsonValue big_array = JsonValue::array_value({});
  for (int i = 0; i < 40; ++i) big_array = JsonValue::array_value({std::move(big_array)});
  CHECK(describe(call_json_stringify(json, big_array, &encoded)) == "error:depth_exceeded");

  // Memory: declared ranges, alignment, bounds, permissions and hex reads.
  std::vector<uint8_t> buffer(64, 0);
  MemCore mem(true);
  mem.add_range(MemRange{"test_block", buffer.data(), buffer.size(), true, true});
  std::vector<uint8_t> ro(16, 0xab);
  mem.add_range(MemRange{"ro_block", ro.data(), ro.size(), true, false});
  std::vector<uint8_t> denied_buf(16, 0);
  mem.add_range(MemRange{"denied_block", denied_buf.data(), denied_buf.size(), false, true});
  int int_value = 0;
  CHECK(describe(call_mem_read_int(mem, "test_block", 0, &int_value)) == "ok" && int_value == 0);
  CHECK(describe(call_mem_write_int(mem, "test_block", 0, 0x12345678)) == "ok");
  CHECK(describe(call_mem_read_int(mem, "test_block", 0, &int_value)) == "ok" && int_value == 0x12345678);
  CHECK(describe(call_mem_read_bytes(mem, "test_block", 0, 4, &encoded)) == "ok" && encoded == "78563412");
  CHECK(describe(call_mem_write_int(mem, "test_block", 0, -5)) == "ok");
  CHECK(describe(call_mem_read_int(mem, "test_block", 0, &int_value)) == "ok" && int_value == -5);
  CHECK(describe(call_mem_read_int(mem, "test_block", 2, &int_value)) == "error:misaligned");
  CHECK(describe(call_mem_read_int(mem, "test_block", 64, &int_value)) == "error:out_of_range");
  CHECK(describe(call_mem_read_int(mem, "test_block", -4, &int_value)) == "error:out_of_range");
  CHECK(describe(call_mem_write_int(mem, "ro_block", 0, 1)) == "error:denied");
  CHECK(describe(call_mem_read_int(mem, "denied_block", 0, &int_value)) == "error:denied");
  CHECK(describe(call_mem_read_int(mem, "missing_range", 0, &int_value)) == "error:unknown_range");
  CHECK(describe(call_mem_read_int(mem, "Bad Range", 0, &int_value)) == "error:invalid_range");
  CHECK(describe(call_mem_read_bytes(mem, "test_block", 0, 0, &encoded)) == "error:out_of_range");
  CHECK(describe(call_mem_read_bytes(mem, "test_block", 0, 257, &encoded)) == "error:out_of_range");
  CHECK(describe(call_mem_read_bytes(mem, "ro_block", 0, 4, &encoded)) == "ok" && encoded == "abababab");
  MemCore mem_denied(false);
  mem_denied.add_range(MemRange{"test_block", buffer.data(), buffer.size(), true, true});
  CHECK(describe(call_mem_read_int(mem_denied, "test_block", 0, &int_value)) == "error:denied");

  // V11 C1/C2/L1/L2/L4/M2/M3/M5 regressions.
  {
    ModGrant grant;
    grant.mod_id = "review-regression";
    grant.permissions = {"fs", "json", "mem", "net"};
    grant.unsafe = true;
    grant.player_granted = true;

    // C1: default deny + manifest-derived grant; per-mod native resolution.
    FsSandbox default_fs(FsRoots{mod_dir.string(), data_dir.string(), game_dir.string()});
    CHECK(describe(default_fs.read_text("readme.txt", &text)) == "error:permission_denied");
    default_fs.set_grant(grant);
    CHECK(describe(default_fs.read_text("readme.txt", &text)) == "ok" && text == "GTTS UI mod");
    CHECK(describe(default_fs.read_text("../outside/secret.txt", &text)) == "error:path_denied");
    CHECK(describe(default_fs.write_text("data/../escape.txt", "x")) == "error:path_denied");
    CHECK(describe(default_fs.list("../", &names)) == "error:path_denied");

    ModGrant empty_grant;
    CHECK(resolve_gtts_native(empty_grant, "gtts:events", "on") != nullptr);
    CHECK(resolve_gtts_native(empty_grant, "gtts:unsafe/fs", "readText") == nullptr);
    CHECK(resolve_gtts_native_id(empty_grant, "gtts_unsafe_fs_readText") == nullptr);
    ModGrant no_unsafe;
    no_unsafe.permissions = {"fs"};
    no_unsafe.player_granted = true;
    CHECK(resolve_gtts_native(no_unsafe, "gtts:unsafe/fs", "readText") == nullptr);
    ModGrant no_player;
    no_player.permissions = {"fs"};
    no_player.unsafe = true;
    CHECK(resolve_gtts_native(no_player, "gtts:unsafe/fs", "readText") == nullptr);
    ModGrant fs_only = grant;
    fs_only.permissions = {"fs"};
    const NativeBinding* fs_binding = resolve_gtts_native(fs_only, "gtts:unsafe/fs", "readText");
    CHECK(fs_binding != nullptr && fs_binding->unsafe &&
          std::string(fs_binding->permission ? fs_binding->permission : "") == "fs");
    CHECK(resolve_gtts_native(fs_only, "gtts:unsafe/mem", "readInt") == nullptr);
    CHECK(resolve_gtts_native_id(fs_only, "gtts_unsafe_fs_readText") != nullptr);
    for (const auto& binding : native_bindings()) {
      if (binding.unsafe) {
        CHECK(binding.permission != nullptr && binding.permission[0] != '\0');
      } else {
        CHECK(binding.permission == nullptr);
      }
    }

    // M2/M3/L1: direct adapter validation, Windows reserved names, trailing dots,
    // symlinks never followed, symlink target replaced atomically, FIFO rejected.
    CHECK(describe(call_fs_read_text(sandbox, "CON.txt", &text)) == "error:path_denied");
    CHECK(describe(call_fs_read_text(sandbox, "nul", &text)) == "error:path_denied");
    CHECK(describe(call_fs_read_text(sandbox, "COM1.txt", &text)) == "error:path_denied");
    CHECK(describe(call_fs_read_text(sandbox, "data/trailing.", &text)) == "error:invalid_path");
    CHECK(describe(call_fs_read_text(sandbox, "data/trailing ", &text)) == "error:invalid_path");
    CHECK(describe(call_fs_read_text(sandbox, "data/dir./x", &text)) == "error:invalid_path");
    std::error_code inside_ec;
    fs::create_symlink(mod_dir / "readme.txt", mod_dir / "inside_link.txt", inside_ec);
    if (!inside_ec) {
      CHECK(describe(call_fs_read_text(sandbox, "inside_link.txt", &text)) == "error:path_denied");
    }
    std::error_code data_link_ec;
    fs::create_symlink(outside / "secret.txt", data_dir / "out_link.txt", data_link_ec);
    if (!data_link_ec) {
      CHECK(describe(call_fs_write_text(sandbox, "data/out_link.txt", "replaced")) == "ok");
      std::ifstream secret(outside / "secret.txt", std::ios::binary);
      std::string secret_text((std::istreambuf_iterator<char>(secret)), std::istreambuf_iterator<char>());
      CHECK(secret_text == "do not read");
      CHECK(describe(call_fs_read_text(sandbox, "data/out_link.txt", &text)) == "ok" && text == "replaced");
    }
#if !defined(_WIN32)
    const fs::path fifo_path = mod_dir / "fifo.txt";
    if (::mkfifo(fifo_path.c_str(), 0600) == 0) {
      CHECK(describe(call_fs_read_text(sandbox, "fifo.txt", &text)) == "error:io_error");
    }
#endif
    // L4: JSON permission, invalid UTF-8, NUL, valid surrogate pairs and bounded growth.
    JsonCodec default_json;
    CHECK(describe(default_json.parse("{}", &parsed)) == "error:permission_denied");
    default_json.set_grant(grant);
    CHECK(describe(default_json.parse("{}", &parsed)) == "ok");
    CHECK(describe(call_json_parse(json, "\"\\u0000\"", &parsed)) == "error:invalid_json");
    std::string bad_utf8 = "\"";
    bad_utf8.push_back(static_cast<char>(0xff));
    bad_utf8.push_back('"');
    CHECK(describe(call_json_parse(json, bad_utf8, &parsed)) == "error:invalid_json");
    CHECK(describe(call_json_stringify(json, JsonValue::string_value(std::string("a\0b", 3)), &encoded)) ==
          "error:unsupported_value");
    CHECK(describe(call_json_stringify(json, JsonValue::string_value(std::string(1, static_cast<char>(0xff))), &encoded)) ==
          "error:unsupported_value");
    CHECK(describe(call_json_parse(json, "\"\\uD83D\\uDE00\"", &parsed)) == "ok" && parsed.string == "\xF0\x9F\x98\x80");
    CHECK(describe(call_json_stringify(json, JsonValue::string_value(std::string(12000, 'a')), &encoded)) == "ok" &&
          encoded.size() == 12002);
    JsonValue many = JsonValue::array_value({});
    for (int i = 0; i < 800; ++i) many.array.push_back(JsonValue::string_value(std::string(100, 'a')));
    CHECK(describe(call_json_stringify(json, many, &encoded)) == "error:size_exceeded");

    // L2: MemCore default deny and add_range validation.
    std::vector<uint8_t> range_buf(16, 0);
    MemCore default_mem;
    CHECK(describe(call_mem_read_int(default_mem, "test_block", 0, &int_value)) == "error:denied");
    CHECK(!default_mem.add_range(MemRange{"Bad Name", range_buf.data(), range_buf.size(), true, true}));
    CHECK(!default_mem.add_range(MemRange{"test_block", nullptr, range_buf.size(), true, true}));
    CHECK(!default_mem.add_range(MemRange{"test_block", range_buf.data(), 0, true, true}));
    CHECK(!default_mem.add_range(MemRange{"test_block", range_buf.data(), kMemMaxRangeBytes + 1, true, true}));
    CHECK(default_mem.add_range(MemRange{"test_block", range_buf.data(), range_buf.size(), true, true}));
    CHECK(!default_mem.add_range(MemRange{"test_block", range_buf.data(), range_buf.size(), true, true}));
    default_mem.set_grant(grant);
    CHECK(describe(call_mem_read_int(default_mem, "test_block", 0, &int_value)) == "ok");

    // M5: devtools retention caps, drop counters and clear.
    DevtoolsCore capped;
    for (int i = 0; i < 300; ++i) {
      CHECK(capped.log(LogLevel::Info, "entry-" + std::to_string(i)).ok);
    }
    CHECK(capped.logs().size() == kDevtoolsMaxEntries);
    CHECK(capped.dropped_logs() == 44);
    CHECK(!capped.logs().empty() && capped.logs().front().message == "entry-44");
    capped.clear();
    CHECK(capped.logs().empty() && capped.dropped() == 0);
  }

  fs::remove_all(root, ec);
  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_tests: PASS (devtools/fs/json/mem)\n");
  return 0;
}
