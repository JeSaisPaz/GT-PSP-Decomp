// The door's own parts (mod/api/gtts_host.hpp): JSON, what a race changed, and mods that are stopped.
#include "mod/api/gtts_host.hpp"

#include <cstdio>

namespace gt::mod {
std::vector<int> settle_stops();  // gtts_host.cpp
}

namespace {

using namespace gt::mod;
int failures = 0;
void check(bool ok, const char* what) {
  if (ok) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s\n", what);
}

std::string round_trip(std::string_view text) {
  std::string error;
  const auto value = json_parse(text, error);
  return value ? json_write(*value, error).value_or("! " + error) : "! " + error;
}

struct Change final : RaceScope {
  int* back;
  explicit Change(int* b) : back(b) {}
  void restore() noexcept override { ++*back; }
};

}  // namespace

int main() {
  for (const char* same : {"null", "true", "-7", "2147483647", "0.5", "\"\"", "[]", "{}", "[1,[2.5,\"x\"],null]", "{\"a\":{\"b\":[]}}"})
    check(round_trip(same) == same, same);
  check(round_trip(" { \"a\" : \"\\u00e4\\ud83d\\ude00\\n\" } ") == "{\"a\":\"\u00e4\U0001F600\\n\"}", "escapes");
  check(round_trip("1e2") == "100.0" && round_trip("2147483648")[0] != '!', "large numbers and exponents are floats");
  for (const char* bad : {"", "{", "[1,]", "{\"a\"}", "01", "nul", "\"\\x\"", "\"\\ud800\"", "1 2", "[1", "\"a\nb\"", "NaN"})
    check(round_trip(bad)[0] == '!', bad);
  check(round_trip(std::string(100, '['))[0] == '!', "too deep");
  std::string error;
  check(!json_write(Value(GameObject{0x1000}), error), "an object has no text");
  check(!json_write(Value(1e30f * 1e30f), error), "infinity has no text");

  host_mods() = {{.id = "a", .name = "A"}, {.id = "b", .name = "B"}};
  int first = 0, second = 0;
  race_scope(0, std::make_unique<Change>(&first));
  race_scope(1, std::make_unique<Change>(&second));
  stop_mod(0, "a test");
  check(mod_stopped(0) && !mod_stopped(1) && first == 0, "a mod is off at once");
  check(settle_stops() == std::vector<int>{0} && first == 1 && second == 0, "what it changed is put back in the next frame");
  check(settle_stops().empty() && untold_stops() == std::vector<std::string>{"A"}, "once");
  leave_race();
  leave_race();
  check(first == 1 && second == 1, "the end of the race puts the rest back, once");
  std::fprintf(stderr, "gtts_host_tests: %d failure(s)\n", failures);
  return failures != 0;
}
