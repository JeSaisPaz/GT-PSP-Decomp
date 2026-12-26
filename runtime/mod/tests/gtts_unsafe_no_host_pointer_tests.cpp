// gtts_unsafe_no_host_pointer: proves public unsafe/devtools values and
// declarations never serialize or mention host pointers/addresses.
#include <cstdio>
#include <fstream>
#include <sstream>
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

static std::string read_file(const std::string& path) {
  std::ifstream in(path);
  std::stringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

static std::string module_block(const std::string& text, const std::string& id) {
  const std::string marker = "\"id\": \"" + id + "\"";
  const size_t start = text.find(marker);
  if (start == std::string::npos) return {};
  const size_t next = text.find("\"id\": \"gtts:", start + marker.size());
  return text.substr(start, next == std::string::npos ? std::string::npos : next - start);
}

static bool contains_forbidden_type(const std::string& line) {
  const char* bad[] = {"GuestPtr", "HObject", "HValue", "AdhocGame", "uintptr", "void*", "pointer",
                       "handle"};
  for (const char* token : bad) {
    if (line.find(token) != std::string::npos) return true;
  }
  return false;
}

int main() {
  const std::string root = GT_REPO_ROOT;
  const std::string decl = read_file(root + "/api/gtts.d.ts");
  CHECK(!decl.empty());

  // Strip comments and check every public declaration line in devtools/unsafe
  // sections for pointer/handle vocabulary.
  std::string stripped;
  {
    bool in_block = false;
    std::istringstream lines(decl);
    std::string line;
    while (std::getline(lines, line)) {
      std::string cleaned;
      for (size_t i = 0; i < line.size(); ++i) {
        if (in_block) {
          if (i + 1 < line.size() && line[i] == '*' && line[i + 1] == '/') {
            in_block = false;
            ++i;
          }
          continue;
        }
        if (i + 1 < line.size() && line[i] == '/' && line[i + 1] == '*') {
          in_block = true;
          ++i;
          continue;
        }
        if (i + 1 < line.size() && line[i] == '/' && line[i + 1] == '/') break;
        cleaned.push_back(line[i]);
      }
      stripped += cleaned + "\n";
    }
  }
  for (const char* mod_id : {"gtts:devtools", "gtts:unsafe/fs", "gtts:unsafe/json", "gtts:unsafe/mem"}) {
    const std::string marker = std::string("declare module \"") + mod_id + "\"";
    const size_t start = stripped.find(marker);
    CHECK(start != std::string::npos);
    if (start == std::string::npos) continue;
    const size_t next = stripped.find("declare module \"", start + marker.size());
    const std::string block = stripped.substr(start, next == std::string::npos ? std::string::npos : next - start);
    std::istringstream lines(block);
    std::string line;
    while (std::getline(lines, line)) {
      if (line.find("export ") == std::string::npos && line.find("readonly ") == std::string::npos) continue;
      CHECK(!contains_forbidden_type(line));
      if (contains_forbidden_type(line)) {
        std::fprintf(stderr, "forbidden type text in %s: %s\n", mod_id, line.c_str());
      }
      if (line.find("export function") != std::string::npos) {
        CHECK(line.find('*') == std::string::npos);
      }
    }
  }

  // Registry: unsafe modules carry unsafe=true, declarations and permissions.
  const std::string registry = read_file(root + "/api/gtts-registry.json");
  CHECK(!registry.empty());
  const struct {
    const char* id;
    const char* permission;
  } unsafe_mods[] = {
      {"gtts:unsafe/fs", "fs"},
      {"gtts:unsafe/json", "json"},
      {"gtts:unsafe/mem", "mem"},
  };
  for (const auto& m : unsafe_mods) {
    const std::string block = module_block(registry, m.id);
    CHECK(!block.empty());
    CHECK(block.find("\"unsafe\": true") != std::string::npos);
    CHECK(block.find(std::string("\"") + m.permission + "\"") != std::string::npos);
  }
  const std::string dev_block = module_block(registry, "gtts:devtools");
  CHECK(!dev_block.empty());
  CHECK(dev_block.find("\"unsafe\": false") != std::string::npos);
  CHECK(dev_block.find("\"permissions\": []") != std::string::npos);

  // Public values never serialize a host pointer address.
  std::vector<uint8_t> buffer = {0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0};
  MemCore mem(true);
  mem.add_range(MemRange{"test_block", buffer.data(), buffer.size(), true, true});
  int int_value = 0;
  std::string hex;
  CHECK(call_mem_read_int(mem, "test_block", 0, &int_value).ok);
  CHECK(call_mem_read_bytes(mem, "test_block", 0, 4, &hex).ok);
  CHECK(hex == "11223344");
  CHECK(hex.find_first_not_of("0123456789abcdef") == std::string::npos);
  CHECK(call_mem_write_int(mem, "test_block", 4, 7).ok);

  // Host address representation must not appear in any public value text.
  const unsigned long long addr = static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(buffer.data()));
  char addr_hex[32];
  std::snprintf(addr_hex, sizeof(addr_hex), "%llx", addr);
  char addr_dec[32];
  std::snprintf(addr_dec, sizeof(addr_dec), "%llu", addr);
  std::vector<std::string> public_values = {
      std::to_string(int_value),
      hex,
      std::to_string(0),
      "test_block",
  };
  for (const std::string& value : public_values) {
    CHECK(value.find(addr_hex) == std::string::npos);
    CHECK(value.find(addr_dec) == std::string::npos);
    CHECK(value.find("0x") == std::string::npos);
  }

  // JSON stringify of public values never embeds a pointer and only returns
  // plain text; devtools strings are caller-supplied only.
  JsonCodec json(true);
  std::string encoded;
  CHECK(call_json_stringify(json, JsonValue::object_value({
                                        {"hex", JsonValue::string_value(hex)},
                                        {"value", JsonValue::number_value(int_value)},
                                    }),
                            &encoded)
            .ok);
  CHECK(encoded.find(addr_hex) == std::string::npos);
  CHECK(encoded.find(addr_dec) == std::string::npos);
  CHECK(encoded.find("0x") == std::string::npos);

  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_no_host_pointer_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_no_host_pointer_tests: PASS\n");
  return 0;
}
