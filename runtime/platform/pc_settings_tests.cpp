// gt.settings as the game reads and writes it, and the PC page's values over it.
#include "platform/pc_settings.hpp"
#include "vfs/whole_file.hpp"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

static int g_failures = 0;
#define CHECK(cond)                                                        \
  do {                                                                     \
    if (!(cond)) {                                                         \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                                        \
    }                                                                      \
  } while (0)

namespace {

namespace fs = std::filesystem;
using gt::pc::PcSettings;
using gt::pc::ScreenMode;

std::string read(const fs::path& path) {
  std::ifstream file(path, std::ios::binary);
  std::ostringstream text;
  text << file.rdbuf();
  return text.str();
}
void write(const fs::path& path, const std::string& text) { std::ofstream(path, std::ios::binary) << text; }
bool has(const fs::path& path, const std::string& part) { return read(path).find(part) != std::string::npos; }

}  // namespace

int main() {
  const fs::path dir = fs::temp_directory_path() / "gt_beyond_settings_tests";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const fs::path path = dir / "settings.json";
  std::string error;

  CHECK(gt::pc::load_pc_settings(path, &error) == PcSettings{});

  // A new player gets Enhanced, also from a file without a choice; a file that says Original keeps it.
  CHECK(PcSettings{}.enhanced);
  write(path, R"({"schema":"gt.settings.v3"})");
  CHECK(gt::pc::load_pc_settings(path, &error)->enhanced);
  write(path, R"({"schema":"gt.settings.v3","renderer":"exact"})");
  CHECK(!gt::pc::load_pc_settings(path, &error)->enhanced);

  // v1 and v2 files load with the new members' defaults.
  write(path, R"({"schema":"gt.settings.v2","renderer":"gpu","resolution_scale":3,"enhancements":true,
"ram_mb":128,"controls":"my.ini","build_target":"recompiled","screen_mode":"fullscreen","language":"fr",
"later":{"list":[1,2.5,"a\"b",null,false]}})");
  auto s = gt::pc::load_pc_settings(path, &error);
  CHECK(s && s->enhanced && s->screen_mode == ScreenMode::Fullscreen && s->resolution == 0 && s->clear_air);

  // Clear air was a level for a while: far and farthest are on.
  for (const auto& [stored, on] : {std::pair{"false", false}, std::pair{"0", false}, std::pair{"1", true}, std::pair{"2", true}}) {
    write(path, std::string(R"({"schema":"gt.settings.v3","clear_air":)") + stored + "}");
    CHECK(gt::pc::load_pc_settings(path, &error)->clear_air == on);
  }
  write(path, R"({"schema":"gt.settings.v3","clear_air":true,"hd_textures":"/packs/é.zip","graphics_card":"RTX 2070"})");
  CHECK(gt::pc::load_pc_settings(path, &error)->clear_air);
  CHECK(gt::pc::load_pc_settings(path, &error)->hd_textures == "/packs/é.zip");
  CHECK(gt::pc::load_pc_settings(path, &error)->graphics_card == "RTX 2070" && PcSettings{}.graphics_card.empty());
  // HD tracks are on unless the file says off; a file from before the setting means on.
  CHECK(PcSettings{}.hd_tracks);
  write(path, R"({"schema":"gt.settings.v3"})");
  CHECK(gt::pc::load_pc_settings(path, &error)->hd_tracks);
  write(path, R"({"schema":"gt.settings.v3","hd_tracks":false})");
  CHECK(!gt::pc::load_pc_settings(path, &error)->hd_tracks);
  write(path, R"({"schema":"gt.settings.v2","renderer":"gpu","resolution_scale":3,"enhancements":true,
"ram_mb":128,"controls":"my.ini","build_target":"recompiled","screen_mode":"fullscreen","language":"fr",
"later":{"list":[1,2.5,"a\"b",null,false]}})");
  s = gt::pc::load_pc_settings(path, &error);

  // Saving changes our members only; what we do not know stays.
  s->resolution = 1440;
  s->monitor = 1;
  // Through the writer of the saves, which forces it to the disk: a power cut leaves the old file or the new one.
  static int steps = 0;
  gt::vfs::g_save_step_hook = [] { ++steps; };
  CHECK(gt::pc::save_pc_settings(path, *s, &error));
  gt::vfs::g_save_step_hook = nullptr;
  CHECK(steps > 0);
  CHECK(has(path, "\"gt.settings.v3\"") && !has(path, "resolution_scale"));
  CHECK(has(path, "\"ram_mb\": 128") && has(path, "\"controls\": \"my.ini\"") && has(path, "\"language\": \"fr\""));
  CHECK(has(path, "2.5") && has(path, "\"a\\\"b\"") && has(path, "\"later\""));
  CHECK(gt::pc::load_pc_settings(path, &error) == *s);
  CHECK(!fs::exists(dir / "settings.json.bad") && !fs::exists(dir / "settings.json.tmp"));
  // Original has no enhancements, or the launcher would refuse the file.
  s->enhanced = false;
  CHECK(gt::pc::save_pc_settings(path, *s, &error) && has(path, "\"enhancements\": false"));

  // A damaged file: nothing is read from it, and saving keeps a copy first.
  for (const std::string damaged : {"{broken", "[]", R"({"schema":"other"})"}) {
    write(path, damaged);
    CHECK(!gt::pc::load_pc_settings(path, &error) && !error.empty());
    CHECK(gt::pc::save_pc_settings(path, PcSettings{}, &error));
    CHECK(read(dir / "settings.json.bad") == damaged);
    CHECK(gt::pc::load_pc_settings(path, &error) == PcSettings{});
  }

  // Values it cannot have are refused.
  for (const std::string member :
       {R"("renderer":"vulkan")", R"("screen_mode":"tv")", R"("screen_mode":1)", R"("resolution":100)",
        R"("resolution":5000)", R"("monitor":16)", R"("monitor":-1)", R"("clear_air":3)", R"("pad_deadzone":51)",
        R"("antialiasing":3)", R"("colour_grade":2)", R"("bloom":true)", R"("vignette":-1)", R"("track_detail":"none")", R"("track_detail":1)", R"("car_lighting":"none")", R"("car_lighting":1)", R"("hd_textures":1)", R"("hd_tracks":1)", R"("graphics_card":1)",
        R"("steer_sensitivity":40)", R"("pedal_full_at":29)", R"("pedal_full_at":101)", R"("anisotropy":0)", R"("anisotropy":17)", R"("fps":-1)", R"("fps":1001)"}) {
    write(path, R"({"schema":"gt.settings.v3",)" + member + "}");
    CHECK(!gt::pc::load_pc_settings(path, &error));
  }

  // The menu's values, on a 2560x1440 first monitor.
  fs::remove(path);
  gt::pc::SettingsHost host(path, {{"Left", 1440}, {"Right", 2160}});
  // The entries do not depend on the chosen monitor: the open page keeps them while it changes.
  const std::vector<std::string> sizes{"Same as screen", "1280 x 720", "1600 x 900", "1920 x 1080", "2560 x 1440"};
  CHECK(host.list("resolution") == sizes);
  CHECK(host.get("resolution") == 0 && host.picture_height() == 1440);
  CHECK(host.set("resolution", 3) && host.settings().resolution == 1080 && host.picture_height() == 1080);
  CHECK(!host.take_screen_change());
  CHECK(host.set("monitor", 1) && host.take_screen_change() && !host.take_screen_change());
  CHECK(host.list("monitor") == (std::vector<std::string>{"Left", "Right"}));
  CHECK(host.list("resolution") == sizes);
  CHECK(host.list("pad_deadzone").size() == 11 && host.get("pad_deadzone") == 4);
  CHECK(host.set("pad_deadzone", 2) && host.take_input_change() && !host.take_screen_change());
  CHECK(host.settings().pad_deadzone == 10 && !host.set("bindings", 1));
  CHECK(host.get("mouse_menu") == 1 && host.set("mouse_menu", 0) && host.take_input_change() && host.get("mouse_menu") == 0);
  CHECK(!gt::pc::load_pc_settings(path, &error)->mouse_menu && host.set("mouse_menu", 1));
  CHECK((host.list("pedal_full_at") ==
         std::vector<std::string>{"100%", "90%", "80%", "70%", "60%", "50%", "40%", "30%"}) && host.get("pedal_full_at") == 0);
  CHECK(host.set("pedal_full_at", 7) && host.take_input_change() && host.settings().pedal_full_at == 30);
  CHECK(gt::pc::load_pc_settings(path, &error)->pedal_full_at == 30);
  CHECK((host.list("anisotropy") == std::vector<std::string>{"Off", "2x", "4x", "8x", "16x"}));
  CHECK((host.list("fps") == std::vector<std::string>{"60", "120", "144", "240", "Max"}));
  CHECK(host.set("anisotropy", 4) && host.settings().anisotropy == 16 && host.get("anisotropy") == 4);
  CHECK(host.set("fps", 2) && host.settings().fps == 144 && host.get("fps") == 2);
  CHECK(host.set("upscale_textures", 2) && host.get("upscale_textures") == 2);
  CHECK(gt::pc::load_pc_settings(path, &error)->upscale_textures == 2);
  for (const char* key : {"antialiasing", "colour_grade", "bloom", "vignette", "clear_air", "hd_art", "track_detail", "car_lighting"}) {
    CHECK(host.set(key, 1) && host.get(key) == 1);
  }
  const auto effects = gt::pc::load_pc_settings(path, &error);
  CHECK(effects && effects->antialiasing == 1 && effects->colour_grade == 1 && effects->bloom == 1 &&
        effects->vignette == 1 && effects->clear_air && effects->hd_art && effects->track_detail == 1 && effects->car_lighting == 1);
  write(dir / "older.json", R"({"schema":"gt.settings.v3","antialiasing":1})");  // as versions before tracks wrote it
  CHECK(gt::pc::load_pc_settings(dir / "older.json", &error)->track_detail == 0);
  CHECK(gt::pc::load_pc_settings(dir / "older.json", &error)->car_lighting == 0);
  CHECK(gt::pc::load_pc_settings(dir / "older.json", &error)->hd_tracks);
  CHECK(host.get("hd_tracks") == 1 && host.set("hd_tracks", 0) && host.get("hd_tracks") == 0);
  CHECK(!gt::pc::load_pc_settings(path, &error)->hd_tracks && host.set("hd_tracks", 1));
  CHECK(gt::pc::load_pc_settings(path, &error)->hd_tracks);
  CHECK(host.get("spare_memory") == 0);
  CHECK(host.fog_scale() == 1.0f);
  host.gpu = true;
  CHECK(host.fog_scale() == 4.0f && host.set("clear_air", 0) && host.fog_scale() == 1.0f);

  // Only the changed value goes into the file: what the launcher wrote meanwhile stays.
  auto outside = *gt::pc::load_pc_settings(path, &error);
  outside.mouse_menu = false;
  CHECK(gt::pc::save_pc_settings(path, outside, &error));
  CHECK(host.set("renderer", 1) && host.set("screen_mode", 2));
  const auto stored = gt::pc::load_pc_settings(path, &error);
  CHECK(stored && !stored->mouse_menu && stored->enhanced && stored->screen_mode == ScreenMode::Fullscreen &&
        stored->monitor == 1 && stored->resolution == 1080 && stored->pad_deadzone == 10 &&
        stored->anisotropy == 16 && stored->fps == 144);

  // A height chosen elsewhere keeps its entry.
  write(path, R"({"schema":"gt.settings.v3","resolution":800})");
  gt::pc::SettingsHost custom(path, {{"Only", 1080}});
  CHECK(custom.list("resolution").back() == "1423 x 800" && custom.get("resolution") == 3);

  // Without a file the values live for the run.
  gt::pc::SettingsHost memory({}, {});
  CHECK(memory.set("screen_mode", 1) && memory.get("screen_mode") == 1 && memory.get("monitor") == 0);
  CHECK(!memory.capture("cross") && memory.capture_state() == 0 && memory.text("cross", "accelerate").empty());

  CHECK(gt::pc::render_scale(720) == 3 && gt::pc::render_scale(1080) == 4 && gt::pc::render_scale(2160) == 8 &&
        gt::pc::render_scale(4320) == 8 && gt::pc::render_scale(272) == 1);

  fs::remove_all(dir);
  std::fprintf(stderr, "failures: %d\n", g_failures);
  return g_failures ? 1 : 0;
}
