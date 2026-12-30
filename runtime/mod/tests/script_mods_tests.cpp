// The allow list of mod scripts (mod/script_mods.hpp), on compiled fixtures beside this file
// (rebuild with `gtts build <name>.ts -o <name>.adc`, but never old_*.adc: they are what 0.3.0 built; two_files.adc is
// two_files.ts as `scripts/main.ts` of a mod, with a function `twice` in `scripts/lib/numbers.ts`, by `gtmod build`).
#include "ge/texture.hpp"
#include "mod/pictures.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/script_mods.hpp"
#include "mod/sound_packages.hpp"

#include <algorithm>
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
  // The pixels of the texture file `bytes`; empty when the file is not sound.
  const auto pixels = [](const std::vector<std::uint8_t>& bytes) {
    const std::uint32_t image = word(bytes, 0x1c);
    const std::uint32_t width = word(bytes, image + 12) & 0xffff, height = word(bytes, image + 12) >> 16;
    std::vector<std::uint32_t> rgba(std::size_t{width} * height);
    check(word(bytes, 4) == bytes.size() && word(bytes, image) + word(bytes, image + 4) == bytes.size(), "the sizes in a texture file");
    check(gt::ge::decode_texture_level(gt::ge::TexFormat::Rgba8888, true, &bytes[word(bytes, image)], width, height,
                                       word(bytes, 0x8c) & 0xffff, nullptr, rgba.data()),
          "a texture file decodes");
    return rgba;
  };
  int made = 0;
  for (const auto& file : files) {
    if (file.path.find("gtmod/0_") == std::string::npos) continue;
    ++made;
    check(file.aside && file.bytes.empty() && static_cast<bool>(file.make), "made when the game looks it up");
    // Original: the picture itself. With the GPU renderer: its mark, and the renderer is told the file.
    gt::mod::g_pictures_marked = false;
    gt::mod::new_pictures();
    const std::vector<std::uint8_t> own = file.make();
    check(own.size() == file.size, "the size said before it is made");
    const std::vector<std::uint32_t> picture = pixels(own);
    check(std::any_of(picture.begin(), picture.end(), [](std::uint32_t p) { return p >> 24 != 0; }), "the picture is seen");
    check(gt::mod::new_pictures().empty(), "nothing for the renderer without one");
    gt::mod::g_pictures_marked = true;
    const std::vector<std::uint32_t> marked = pixels(file.make());
    const std::vector<gt::ge::OwnPicture> told = gt::mod::new_pictures();
    check(told.size() == 1 && marked.size() == picture.size() && marked[0] == gt::ge::kOwnMark && marked[1] == told[0].mark &&
              told[0].file == root / "pictures/trophy.png" && std::size_t{told[0].width} * told[0].height == marked.size(),
          "the mark in the file is the one the renderer was told");
    gt::mod::g_pictures_marked = false;
  }
  check(made == 4, "a picture has its four sizes and the refused ones have none");
  check(std::any_of(files.begin(), files.end(), [](const auto& f) { return f.path == "piece_gt5m/gtmod/gtts_tile_c.img"; }),
        "the picture of a tile without one is there, without the game's own parts");
  check(log.find("broken.png") != std::string::npos && log.find("Bad Name.png") != std::string::npos,
        "refused pictures are named");

  // What was converted from the disc for the mod stands beside its own pictures, which win.
  fs::create_directories(root / "converted/pictures");
  for (const char* name : {"trophy.png", "disc.png"}) fs::copy_file(sample / "pictures/trophy.png", root / "converted/pictures" / name);
  mod.converted = (root / "converted").string();
  const auto both = gt::mod::script_overrides({mod}, [](const std::string&) {});
  check(std::count_if(both.begin(), both.end(), [](const auto& f) { return f.path.find("gtmod/0_disc") != std::string::npos; }) == 4 &&
            std::count_if(both.begin(), both.end(), [](const auto& f) { return f.path.find("gtmod/0_trophy") != std::string::npos; }) == 4,
        "a converted picture is one of the mod's");
  mod.converted.clear();
  // And a converted sound.
  gt::sound::packages()["pictures"] = root;
  gt::sound::converted()["pictures"] = root / "converted";
  check(gt::sound::mod_file("pictures", "pictures/trophy.png") == root / "pictures/trophy.png" &&
            gt::sound::mod_file("pictures", "pictures/disc.png") == root / "converted/pictures/disc.png",
        "a converted file stands in for one the mod does not have");
  gt::sound::converted().clear();

  // 1000 pictures, one more is refused.
  for (std::size_t i = 0; i <= gt::mod::kModPictures; ++i) {
    char name[16];
    std::snprintf(name, sizeof name, "n%04zu.png", i);
    fs::copy_file(sample / "pictures/trophy.png", root / "pictures" / name);
  }
  log.clear();
  const auto many = gt::mod::script_overrides({mod}, [&](const std::string& line) { log += line + "\n"; });
  check(std::count_if(many.begin(), many.end(), [](const auto& f) { return f.path.find("gtmod/0_") != std::string::npos; }) ==
            static_cast<std::ptrdiff_t>(4 * gt::mod::kModPictures),
        "a mod has its thousand pictures and no more");
  check(log.find("one picture more than the 1000") != std::string::npos, "the one too many is named");
  fs::remove_all(root);
}

// A new car's pictures: made when asked, from the mod's PNG or the donor's, the first colour for a number it has not.
void car_pictures() {
  using Bytes = std::vector<std::uint8_t>;
  // A small picture of the game: 16 by 8 pixels of 8 bits, swizzled, with its palette.
  Bytes small(0x60 + 128 * 8 + 1024, 0);
  std::memcpy(small.data(), "3SXT", 4);
  for (const auto& [at, value] : {std::pair<std::size_t, std::uint32_t>{0x1c, 0x40}, {0x40, 0x60}, {0x44, 128 * 8},
                                  {0x4c, 16 | 8 << 16}, {0x2c, 0x50}, {0x54, 0x60 + 128 * 8}})
    std::memcpy(&small[at], &value, 4);
  const Bytes large = {'d', 'o', 'n', 'o', 'r'};
  const std::filesystem::path png = std::string(GT_REPO_ROOT) + "/mods/samples/trophy-room/pictures/trophy.png";
  int asked = 0;
  gt::mod::tables::CarPictures car{"m", "painted", "donor", {"", "cars/painted.1.png", "cars/broken.png"}, {}};
  car.read_asset = [&](const std::string& path, Bytes* out) {
    ++asked;
    std::ifstream in(png, std::ios::binary);
    if (path == "cars/painted.1.png") out->assign(std::istreambuf_iterator<char>(in), {});
    else *out = {'n', 'o'};
    return true;
  };
  std::string log;
  std::vector<gt::vfs::Vfs::ModOverride> files;
  gt::mod::new_pictures();
  gt::mod::add_car_pictures({&car, 1}, [&](const std::string& path, Bytes* out) {
    if (path == "car/thumbnail/donor.00") *out = small;
    else if (path == "car/thumbnail_L/donor.00") *out = large;
    else return false;
    return true;
  }, true, files, [&](const std::string& line) { log += line + "\n"; });
  check(files.size() == 64 && asked == 0, "two files of each of 32 colour numbers, and no PNG read yet");
  const auto made = [&](const std::string& path) {
    for (const auto& file : files)
      if (file.path == path && file.make) {
        Bytes out = file.make();
        check(out.size() == file.size, "a picture has the size the volume was told");
        return out;
      }
    check(false, "a picture's file is missing");
    return Bytes{};
  };
  check(made("car/thumbnail/painted.00") == small && made("car/thumbnail_L/painted.00") == large, "without a PNG the donor's");
  const Bytes own_small = made("car/thumbnail/painted.01"), own_large = made("car/thumbnail_L/painted.01");
  check(own_small != small, "the small picture shows the PNG");
  const auto shown = gt::mod::new_pictures();
  check(shown.size() == 2 && shown[1].width == 224 && shown[1].height == 168 && shown[1].pad, "the renderer is told of both");
  if (shown.size() == 2 && own_large.size() > 0x140) {
    std::vector<std::uint32_t> rgba(224 * 168);
    check(gt::ge::decode_texture_level(gt::ge::TexFormat::Rgba8888, true, &own_large[word(own_large, 0x11c)], 224, 168,
                                       word(own_large, 0x8c) & 0xffff, nullptr, rgba.data()) &&
              gt::ge::texture_key(rgba.data(), 224, 168) == shown[1].key,
          "the renderer knows the large picture by what the game draws");
  }
  check(made("car/thumbnail/painted.02") == small && log.find("cars/broken.png") != std::string::npos,
        "a damaged PNG: the donor's picture, and it is named");
  check(made("car/thumbnail/painted.11") == small && made("car/thumbnail_L/painted.31") == large,
        "a colour the car does not have shows the first");
}

// The test connection's reload: the old mod is cleared away before the new one runs, a broken one leaves it off with
// its reason, a repaired one comes back, and a changed mod.toml is said to need a restart.
void reading_again() {
  namespace fs = std::filesystem;
  const fs::path root = fs::temp_directory_path() / "gt_script_mods_reload";
  fs::remove_all(root);
  fs::create_directories(root / "scripts");
  const fs::path adc = std::string(GT_REPO_ROOT) + "/runtime/mod/tests/fixtures/script_mods/plain.adc";
  fs::copy_file(adc, root / "scripts/main.adc");
  std::ofstream(root / "mod.toml") << "one";
  gt::mod::ProfileMod mod;
  mod.id = "again";
  mod.path = root.string();
  mod.scripts = {"scripts/main.adc"};
  std::vector<std::uint8_t> loaded;
  const auto nothing = [](const std::string&) {};
  const auto put = [&](const std::string& path, const std::vector<std::uint8_t>& bytes) {
    if (path == "scripts/gtmod/slot0.adc") loaded = bytes;
    return true;
  };
  gt::mod::g_mods_may_reload = true;
  const auto files = gt::mod::script_overrides({mod}, nothing);
  const auto first = std::find_if(files.begin(), files.end(), [](const auto& f) { return f.path == "scripts/gtmod/slot0.adc"; });

  auto answer = gt::mod::reload_mod("again", nothing, put);
  check(!answer() && gt::mod::mod_stopped(0) && !loaded.empty() && first != files.end() && loaded != first->bytes,
        "the old one is off and its names are not the new one's");
  check(gt::mod::reload_mod("again", nothing, put)().value_or("").starts_with("error: a reload"), "one at a time");
  gt::mod::settle_stops();
  check(gt::mod::take_reload() == std::vector<int>{0, 0} && !gt::mod::mod_stopped(0), "then the new one runs");
  gt::mod::reload_done(0);
  check(answer() == "ok reloaded again", "reloaded");

  std::ofstream(root / "scripts/main.adc") << "junk";
  const std::string broken = gt::mod::reload_mod("again", nothing, put)().value_or("");
  check(broken.starts_with("error: again: scripts/main.adc: it is not a compiled script") && gt::mod::mod_stopped(0) &&
            gt::mod::mod_fault(0).find("not a compiled script") != std::string::npos,
        "a broken one leaves the mod off with the reason");

  fs::copy_file(adc, root / "scripts/main.adc", fs::copy_options::overwrite_existing);
  std::ofstream(root / "mod.toml") << "two";
  answer = gt::mod::reload_mod("again", nothing, put);
  gt::mod::settle_stops();
  gt::mod::take_reload();
  gt::mod::reload_done(0);
  check(answer() == "ok reloaded again; restart the game to see the changes to mod.toml" && !gt::mod::mod_stopped(0) &&
            gt::mod::mod_fault(0).empty(),
        "repaired, and mod.toml needs a restart");
  check(gt::mod::reload_mod("nobody", nothing, put)() == "error: no mod nobody is on in this game", "no such mod");
  // A mod of pictures alone: read again only when they changed, without a script to run.
  mod.scripts.clear();
  gt::mod::script_overrides({mod}, nothing);
  std::size_t read = 0;
  const auto again = [&](const std::vector<gt::mod::ProfileMod>& mods) { read += mods.size(); };
  check(gt::mod::reload_mod("again", nothing, put, again)() == "ok reloaded again" && read == 0, "nothing changed");
  fs::create_directories(root / "pictures/replace");
  std::ofstream(root / "pictures/replace/a.png") << "new";
  check(gt::mod::reload_mod("again", nothing, put, again)() == "ok reloaded again" && read == 1, "a new picture");
  check(gt::mod::reload_mod("again", nothing, put, again)() == "ok reloaded again" && read == 1, "read once");
  gt::mod::g_mods_may_reload = false;
  fs::remove_all(root);
}

std::string word(std::uint32_t v) { return {reinterpret_cast<const char*>(&v), 4}; }
std::string op(int code, const std::string& operands = "") { return word(1) + static_cast<char>(code) + operands; }  // on line 1

// A function's code: its sizes and what it does. `slots`: where the game puts its parameters.
struct Function {
  std::vector<std::string> code;
  std::uint32_t stack = 2, locals = 1, statics = 0, self = 0;
  std::vector<std::uint32_t> slots{}, captured{};

  std::string bytes() const {
    std::string out = {1, 12, 0, 0};  // with lines, version 12, source, no rest
    for (const auto* list : {&slots, &captured}) {
      out += word(static_cast<std::uint32_t>(list->size()));
      for (const std::uint32_t slot : *list) out += '\0' + word(slot);
    }
    out += word(self) + word(stack) + word(locals) + word(statics) + word(static_cast<std::uint32_t>(code.size()));
    for (const std::string& each : code) out += each;
    return out;
  }
};

const std::string kNil = op(0x16), kReturn = op(0x37, "\1"), kPop = op(0x36), kList = op(0x32, word(0));
std::string jump(int code, std::uint32_t to) { return op(code, word(to)); }

// What the loader says of a mod whose main() is `f`, "" when it takes it; an unsafe mod must be told the same.
std::string told(const Function& f) {
  std::string file("ADCH012\0\2\1m\4main", 16);  // two symbols: the module and source, and main
  Function root{{op(0x15, word(1) + '\0')}, 8};
  for (std::size_t i = f.slots.size() + f.captured.size(); i > 0; --i) root.code.push_back(kNil);
  root.code.push_back(op(0x0a, '\1' + f.bytes()));
  root.code.insert(root.code.end(), 2, op(0x37, std::string(1, '\0')));
  file += root.bytes();
  std::string errors[2];
  for (const bool trusted : {false, true})
    gt::mod::prepare_mod_script({reinterpret_cast<const std::uint8_t*>(file.data()), file.size()}, 0, trusted, "a mod's source",
                                errors[trusted]);
  check(errors[0] == errors[1], "an unsafe mod's code must be well formed, too");
  return errors[0];
}

// Numbers that do not fit the code: the game's machine would write outside the function's own places.
void malformed() {
  const auto refused = [](const Function& f, const char* want, const char* what) {
    const std::string error = told(f);
    if (error.find(want) != std::string::npos) return;
    ++failures;
    std::fprintf(stderr, "FAIL %s: %s\n", what, error.empty() ? "loaded" : error.c_str());
  };
  const auto fine = [](const Function& f, const char* what) {
    const std::string error = told(f);
    if (error.empty()) return;
    ++failures;
    std::fprintf(stderr, "FAIL %s: %s\n", what, error.c_str());
  };
  const std::string add = op(0x33), call = op(0x06, word(1)), scope = op(0x31, word(0) + word(1));
  fine({{kNil, kReturn}}, "the shortest function");
  fine({{kNil, kReturn}, 1, 2, 0, 0, {1}, {}}, "a parameter");
  fine({{kNil, jump(0x0f, 4), kNil, kReturn, kNil, kReturn}}, "two ends");
  fine({{jump(0x0d, 0)}}, "a loop without an end, which the game stops");
  fine({{kList, kNil, jump(0x0f, 5), kNil, jump(0x0d, 6), kNil, add, kReturn}}, "a list with a chosen item");
  fine({{kNil, jump(0x3f, 3), kNil, kReturn}}, "a value that is left out when false");

  const char *end = "without an end; build it again", *room = "more room than it asks for; build it again",
             *more = "more values than it has", *frame = "outside its frame", *memory = "too much memory";
  refused({{kNil}}, end, "no return");
  refused({{}}, end, "no code");
  refused({{kNil, jump(0x0f, 4), kNil, kReturn}}, end, "a jump to the end");
  refused({{kNil, jump(0x0f, 5), kNil, kReturn}}, "jumps out of its code", "a jump past the end");
  refused({{kNil, kReturn}, 0}, room, "no stack");
  refused({{kNil, kNil, kNil, kReturn}}, room, "a stack that is too small");
  refused({{jump(0x0d, 1), kNil, jump(0x0d, 0)}}, "different numbers of values", "a loop that fills the stack");
  refused({{kPop, kNil, kReturn}}, more, "a pop below the stack");
  refused({{kNil, op(0x06, word(5000)), kReturn}}, more, "a call with 5000 arguments");
  refused({{kNil, op(0x06, word(0xffffffff)), kReturn}}, more, "a call with -1 arguments");
  refused({{kNil, call, kReturn}}, more, "a call without its function");
  refused({{kNil, op(0x2c), kReturn}}, more, "an assignment of nothing");
  refused({{kNil, kReturn}, 1, 1, 0, 0, {200000}, {}}, frame, "a parameter outside");
  refused({{kNil, kReturn}, 1, 1, 0, 0, {0xffffffff}, {}}, frame, "a parameter below");
  refused({{kNil, kReturn}, 1, 1, 0, 0, {}, {0xfffffffe}}, frame, "a captured value below");
  refused({{kNil, kReturn}, 1, 1, 0, 7}, frame, "`self` outside");
  refused({{op(0x26, word(1) + std::string(1, '\0') + word(9)), kReturn}}, "not its own", "a variable outside");
  refused({{kNil, kReturn}, 1, 0x40000000}, memory, "locals without end");
  refused({{kNil, kReturn}, 1, 0xffffffff, 0xffffffff}, memory, "counts whose sum wraps round");
  refused({{op(0x32, word(0x40000000)), kReturn}}, memory, "a list with room without end");
  refused({{kNil, kNil, add, kReturn}}, "a list that is none", "an item added to nil");
  refused({{kNil, jump(0x0f, 4), kList, jump(0x0d, 5), kNil, kNil, add, kReturn}}, "a list that is none", "an item added to what may be nil");
  refused({{op(0x31, word(1) + word(1)), kNil, kReturn}}, "has not entered", "leaving a class that is none");
  refused({{op(0x31, word(0xffffffff) + word(1)), kNil, kReturn}}, "has not entered", "leaving the function itself");
  refused({{op(0x31, word(0) + word(0x80000000)), kNil, kReturn}}, frame, "locals below the frame");
  refused({{scope, op(0x37, std::string(1, '\0'))}}, "in a way mods may not", "an end that gives no answer");
  refused({{kNil, op(0x37, "\2")}}, "in a way mods may not", "a function that waits");
}

// A fault is told in the file it is in, also where the build put several into one script.
void files_keep_their_names() {
  std::ifstream in(std::string(GT_REPO_ROOT) + "/runtime/mod/tests/fixtures/script_mods/two_files.adc", std::ios::binary);
  const std::vector<std::uint8_t> adc(std::istreambuf_iterator<char>(in), {});
  std::string error;
  const auto out = gt::mod::prepare_mod_script(adc, 0, false, "\1" "0My mod\2my-mod: scripts/main.ts", error);
  const std::string text(out.begin(), out.end());
  check(text.find("\1" "0My mod\2my-mod: scripts/main.ts") != std::string::npos, "the script's own name");
  check(text.find("\1" "0My mod\2my-mod: scripts/lib/numbers.ts") != std::string::npos, "the name of the file it imports");
}

}  // namespace

int main() {
  reading_again();
  pictures();
  car_pictures();
  files_keep_their_names();
  malformed();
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
  expect(dir + "old_ends.adc", "without an end; build it again with this version");
  expect(dir + "old_deep.adc", "more room than it asks for; build it again with this version");
  for (const char* sample : {"championship", "custom-menu-page", "dev-overlay", "gameplay-tweak", "microcar-race",
                             "prize-randomizer", "trophy-room", "welcome-message", "autumn-cup", "drift-school",
                             "photo-camera", "race-engineer"})
    expect("mods/samples/" + std::string(sample) + "/build/adc/scripts/main.adc", nullptr);
  return failures != 0;
}
