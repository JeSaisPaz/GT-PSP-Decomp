// The allow list of mod scripts (mod/script_mods.hpp), on compiled fixtures beside this file
// (rebuild with `gtts build <name>.ts -o <name>.adc`).
#include "mod/script_mods.hpp"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>

namespace {

int failures = 0;

// `want`: part of the refusal, or nullptr for a script that loads.
void expect(const std::string& file, const char* want, bool trusted = false) {
  std::ifstream in(std::string(GT_REPO_ROOT) + "/" + file, std::ios::binary);
  const std::vector<std::uint8_t> adc(std::istreambuf_iterator<char>(in), {});
  std::string error;
  const auto out = gt::mod::prepare_mod_script(adc, 0, trusted, error);
  const bool ok = want ? out.empty() && error.find(want) != std::string::npos : !out.empty() && error.empty();
  if (ok && !adc.empty()) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s: %s\n", file.c_str(), error.empty() ? "loaded" : error.c_str());
}

}  // namespace

int main() {
  const std::string dir = "runtime/mod/tests/fixtures/script_mods/";
  expect(dir + "plain.adc", nullptr);
  expect(dir + "file_native.adc", "reaches into the game (main::pdistd::MFile::open)");
  expect(dir + "game_global.adc", "reaches into the game (pdiext)");
  expect(dir + "self_load.adc", "slot that is not its own");
  expect(dir + "require.adc", "instruction mods may not use");
  expect(dir + "file_native.adc", nullptr, true);  // allowed by the player: form alone
  for (const char* sample : {"championship", "custom-menu-page", "dev-overlay", "gameplay-tweak", "prize-randomizer",
                             "welcome-message"})
    expect("mods/samples/" + std::string(sample) + "/build/adc/scripts/main.adc", nullptr);
  return failures != 0;
}
