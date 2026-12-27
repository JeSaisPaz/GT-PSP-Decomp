// The allow list of mod scripts (mod/script_mods.hpp), on compiled fixtures beside this file
// (rebuild with `gtts build <name>.ts -o <name>.adc`).
#include "ge/texture.hpp"
#include "mod/pictures.hpp"
#include "mod/script_mods.hpp"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include "mod/api/gtts_host.hpp"

// The host table is not linked in here: as with a game started without the launcher.
namespace gt::mod {
bool scripts_awake() { return false; }
std::vector<std::filesystem::path> mods_list_folders() { return {}; }
std::string mod_icon(std::size_t i) { return {}; }
}  // namespace gt::mod

namespace {

int failures = 0;

// `want`: part of the refusal, or nullptr for a script that loads.
void expect(const std::string& file, const char* want, bool trusted = false) {
  std::ifstream in(std::string(GT_REPO_ROOT) + "/" + file, std::ios::binary);
  const std::vector<std::uint8_t> adc(std::istreambuf_iterator<char>(in), {});
  std::string error;
  const auto out = gt::mod::prepare_mod_script(adc, 0, trusted, "a mod's source", error);
  const bool ok = want ? out.empty() && error.find(want) != std::string::npos : !out.empty() && error.empty();
  if (ok && !adc.empty()) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s: %s\n", file.c_str(), error.empty() ? "loaded" : error.c_str());
}

void check(bool ok, const char* what) {
  if (ok) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s\n", what);
}

std::uint32_t word(const std::vector<std::uint8_t>& file, std::size_t at) {
  std::uint32_t v;
  std::memcpy(&v, &file[at], 4);
  return v;
}

// A mod's pictures: files the game can load, and the PNG under the key of what it then draws.
void pictures() {
  namespace fs = std::filesystem;
  const fs::path root = fs::temp_directory_path() / "gt_script_mods_pictures";
  fs::remove_all(root);
  fs::create_directories(root / "pictures");
  const fs::path sample = std::string(GT_REPO_ROOT) + "/mods/samples/trophy-room";
  fs::create_directories(root / "scripts");
  fs::copy_file(sample / "build/adc/scripts/main.adc", root / "scripts/main.adc");
  fs::copy_file(sample / "pictures/trophy.png", root / "pictures/trophy.png");
  fs::copy_file(sample / "pictures/trophy.png", root / "pictures/Bad Name.png");
  std::ofstream(root / "pictures/broken.png") << "no picture";
  gt::mod::ProfileMod mod;
  mod.id = "pictures";
  mod.path = root.string();
  mod.scripts = {"scripts/main.adc"};
  gt::mod::hd_pictures().clear();
  std::string log;
  const auto files = gt::mod::script_overrides({mod}, [&](const std::string& line) { log += line + "\n"; });
  int made = 0;
  for (const auto& file : files) {
    if (file.path.find("gtmod/0_") == std::string::npos) continue;
    ++made;
    const std::uint32_t image = word(file.bytes, 0x1c);
    const std::uint32_t width = word(file.bytes, image + 12) & 0xffff, height = word(file.bytes, image + 12) >> 16;
    std::vector<std::uint32_t> rgba(std::size_t{width} * height);
    check(word(file.bytes, 4) == file.bytes.size() && word(file.bytes, image) + word(file.bytes, image + 4) == file.bytes.size(),
          "the sizes in a texture file");
    check(gt::ge::decode_texture_level(gt::ge::TexFormat::Rgba8888, true, &file.bytes[word(file.bytes, image)], width, height,
                                       word(file.bytes, 0x8c) & 0xffff, nullptr, rgba.data()),
          "a texture file decodes");
    const std::string key = gt::ge::texture_key(rgba.data(), width, height);
    bool known = false;
    for (const auto& own : gt::mod::hd_pictures()) known = known || own.key == key;
    check(known, "the renderer knows the picture by what the game draws");
  }
  check(made == 4, "a picture has its four sizes and the refused ones have none");
  check(log.find("broken.png") != std::string::npos && log.find("Bad Name.png") != std::string::npos,
        "refused pictures are named");
  fs::remove_all(root);
}

}  // namespace

int main() {
  pictures();
  const std::string dir = "runtime/mod/tests/fixtures/script_mods/";
  expect(dir + "plain.adc", nullptr);
  expect(dir + "ui_tiles.adc", nullptr);
  expect(dir + "cars_spec.adc", nullptr);
  expect(dir + "file_native.adc", "reaches into the game (main::pdistd::MFile::open)");
  expect(dir + "game_global.adc", "reaches into the game (pdiext)");
  expect(dir + "self_load.adc", "slot that is not its own");
  expect(dir + "require.adc", "instruction mods may not use");
  expect(dir + "file_native.adc", nullptr, true);  // allowed by the player: form alone
  expect(dir + "gameplay_launch.adc", nullptr);
  for (const char* sample : {"championship", "custom-menu-page", "dev-overlay", "gameplay-tweak", "microcar-race",
                             "prize-randomizer", "trophy-room", "welcome-message"})
    expect("mods/samples/" + std::string(sample) + "/build/adc/scripts/main.adc", nullptr);
  return failures != 0;
}
