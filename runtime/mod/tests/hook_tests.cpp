#include <cstdio>
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "mod/events.hpp"
#include "mod/hook_loader.hpp"
#include "mod/profile.hpp"

namespace fs = std::filesystem;
using gt::mod::DispatchResult;
using gt::mod::EventSites;
using gt::mod::HookLoader;
using gt::mod::Profile;
using gt::mod::ProfileMod;
using gt::mod::ProfileScriptPatch;

namespace {

int g_failures = 0;

#define CHECK(cond)                                                              \
  do {                                                                           \
    if (!(cond)) {                                                               \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

fs::path fixture_adc(const char* name) {
  return fs::path(GT_REPO_ROOT) / "runtime/mod/tests/fixtures/hook/adc" / (std::string(name) + ".adc");
}

void copy_fixture(const fs::path& from, const fs::path& to) {
  fs::create_directories(to.parent_path());
  fs::copy_file(from, to, fs::copy_options::overwrite_existing);
}

struct TempDir {
  fs::path path;
  TempDir() {
    static int n = 0;
    path = fs::temp_directory_path() / ("gt_hook_test_" + std::to_string(::getpid()) + "_" + std::to_string(++n));
    fs::remove_all(path);
    fs::create_directories(path);
  }
  ~TempDir() { fs::remove_all(path); }
};

ProfileMod make_mod(const std::string& id, const fs::path& dir, std::vector<std::string> scripts) {
  ProfileMod mod;
  mod.id = id;
  mod.name = id;
  mod.version = "1.0.0";
  mod.path = dir.string();
  mod.order = 0;
  mod.scripts = std::move(scripts);
  return mod;
}

void install_script(const fs::path& mod_dir, const std::string& script_key, const char* fixture) {
  copy_fixture(fixture_adc(fixture), mod_dir / "build" / "adc" / (script_key + ".adc"));
}

std::vector<int64_t> ints(const std::vector<DispatchResult>& results) {
  std::vector<int64_t> out;
  for (const auto& r : results) out.push_back(r.has_int ? r.int_value : -9999);
  return out;
}

void test_load_order_dispatch() {
  TempDir a;
  TempDir b;
  install_script(a.path, "scripts/main", "event_mod_a");
  install_script(b.path, "scripts/main", "event_mod_b");

  Profile p;
  p.mods.push_back(make_mod("a", a.path, {"scripts/main.ts"}));
  p.mods.push_back(make_mod("b", b.path, {"scripts/main.ts"}));
  HookLoader loader;
  std::string err;
  CHECK(loader.load_profile(p, &err));
  if (!err.empty()) std::fprintf(stderr, "load error: %s\n", err.c_str());
  CHECK(loader.module_count() == 2);
  CHECK(loader.subscription_count() >= 1);
  auto r = loader.emit_event("frame", 3);
  CHECK(r.size() == 2);
  auto v = ints(r);
  CHECK(v.size() == 2 && v[0] == 1 && v[1] == 2);
  if (r.size() == 2) {
    CHECK(r[0].mod_id == "a" && r[1].mod_id == "b");
    CHECK(r[0].module_key == "scripts/main" && r[0].handler == "on_frame");
  }
  auto g = loader.emit_event("game_start");
  CHECK(g.size() == 1 && g[0].has_int && g[0].int_value == 11);

  Profile reversed;
  reversed.mods.push_back(make_mod("b", b.path, {"scripts/main.ts"}));
  reversed.mods.push_back(make_mod("a", a.path, {"scripts/main.ts"}));
  HookLoader loader2;
  CHECK(loader2.load_profile(reversed));
  auto r2 = loader2.emit_event("frame");
  auto v2 = ints(r2);
  CHECK(v2.size() == 2 && v2[0] == 2 && v2[1] == 1);
}

ProfileScriptPatch make_patch(const std::string& target, const std::string& level, const std::string& cls,
                              const std::string& symbol, const std::string& script, const std::string& exp) {
  ProfileScriptPatch patch;
  patch.target = target;
  patch.level = level;
  patch.class_name = cls;
  patch.symbol = symbol;
  patch.script = script;
  patch.export_name = exp;
  return patch;
}

void test_module_patch() {
  TempDir base;
  TempDir patch;
  install_script(base.path, "scripts/main", "patch_base");
  copy_fixture(fixture_adc("patch_module"), patch.path / "build/adc/scripts/patch.adc");
  Profile p;
  p.mods.push_back(make_mod("base", base.path, {"scripts/main.ts"}));
  ProfileMod pm = make_mod("patcher", patch.path, {});
  pm.script_patches.push_back(make_patch("scripts/main", "module", "", "", "scripts/patch.ts", "on_frame"));
  p.mods.push_back(pm);
  HookLoader loader;
  std::string err;
  CHECK(loader.load_profile(p, &err));
  if (!err.empty()) std::fprintf(stderr, "module patch load: %s\n", err.c_str());
  CHECK(loader.patch_count() == 1);
  auto r = loader.emit_event("frame");
  auto v = ints(r);
  CHECK(v.size() == 1 && v[0] == 5);
  if (!r.empty()) CHECK(r[0].mod_id == "patcher" && r[0].module_key == "scripts/main");
}

void test_function_and_method_patch() {
  TempDir base;
  TempDir patch;
  install_script(base.path, "scripts/main", "patch_base");
  copy_fixture(fixture_adc("patch_func"), patch.path / "build/adc/scripts/patch.adc");
  {
    Profile p;
    p.mods.push_back(make_mod("base", base.path, {"scripts/main.ts"}));
    ProfileMod pm = make_mod("patcher", patch.path, {});
    pm.script_patches.push_back(make_patch("scripts/main", "function", "", "on_frame", "scripts/patch.ts", "on_frame"));
    p.mods.push_back(pm);
    HookLoader loader;
    std::string err;
    CHECK(loader.load_profile(p, &err));
    auto r = loader.emit_event("frame");
    auto v = ints(r);
    CHECK(v.size() == 1 && v[0] == 7);
  }
  {
    TempDir pm_dir;
    copy_fixture(fixture_adc("patch_method"), pm_dir.path / "build/adc/scripts/patch.adc");
    Profile p;
    p.mods.push_back(make_mod("base", base.path, {"scripts/main.ts"}));
    ProfileMod pm = make_mod("patcher", pm_dir.path, {});
    pm.script_patches.push_back(
        make_patch("scripts/main", "method", "Menu", "on_frame", "scripts/patch.ts", "on_frame"));
    p.mods.push_back(pm);
    HookLoader loader;
    std::string err;
    CHECK(loader.load_profile(p, &err));
    auto r = loader.emit_event("frame");
    auto v = ints(r);
    CHECK(v.size() == 1 && v[0] == 9);
  }
}

void test_malformed_and_overlapping_patches() {
  TempDir base;
  TempDir patch;
  install_script(base.path, "scripts/main", "patch_base");
  copy_fixture(fixture_adc("patch_func"), patch.path / "build/adc/scripts/patch.adc");
  {
    Profile p;
    p.mods.push_back(make_mod("base", base.path, {"scripts/main.ts"}));
    ProfileMod pm = make_mod("patcher", patch.path, {});
    pm.script_patches.push_back(make_patch("scripts/main", "function", "", "", "scripts/patch.ts", "on_frame"));
    p.mods.push_back(pm);
    HookLoader loader;
    std::string err;
    CHECK(!loader.load_profile(p, &err));
    CHECK(!err.empty());
    CHECK(!loader.diagnostics().empty());
  }
  {
    Profile p;
    p.mods.push_back(make_mod("base", base.path, {"scripts/main.ts"}));
    ProfileMod pm = make_mod("patcher", patch.path, {});
    pm.script_patches.push_back(make_patch("../bad", "module", "", "", "scripts/patch.ts", "on_frame"));
    p.mods.push_back(pm);
    HookLoader loader;
    std::string err;
    CHECK(!loader.load_profile(p, &err));
  }
  {
    TempDir patch2;
    copy_fixture(fixture_adc("patch_method"), patch2.path / "build/adc/scripts/patch.adc");
    Profile p;
    p.mods.push_back(make_mod("base", base.path, {"scripts/main.ts"}));
    ProfileMod p1 = make_mod("p1", patch.path, {});
    p1.script_patches.push_back(make_patch("scripts/main", "function", "", "on_frame", "scripts/patch.ts", "on_frame"));
    ProfileMod p2 = make_mod("p2", patch2.path, {});
    p2.script_patches.push_back(make_patch("scripts/main", "function", "", "on_frame", "scripts/patch.ts", "on_frame"));
    p.mods.push_back(p1);
    p.mods.push_back(p2);
    HookLoader loader;
    std::string err;
    CHECK(!loader.load_profile(p, &err));
    CHECK(err.find("overlap") != std::string::npos);
  }
}

void test_hot_reload_mid_frame() {
  TempDir mod;
  install_script(mod.path, "scripts/main", "hot_old");
  Profile p;
  p.mods.push_back(make_mod("hot", mod.path, {"scripts/main.ts"}));
  HookLoader loader;
  std::string err;
  CHECK(loader.load_profile(p, &err));
  loader.set_state("credits", "5000");
  loader.begin_frame();
  CHECK(loader.in_frame());
  auto before = ints(loader.emit_event("frame", 1));
  CHECK(before.size() == 1 && before[0] == 1);
  CHECK(loader.reload("hot"));
  CHECK(loader.has_pending_reload());
  // Mid-frame reload must keep executing old code until next frame.
  auto mid = ints(loader.emit_event("frame", 1));
  CHECK(mid.size() == 1 && mid[0] == 1);
  install_script(mod.path, "scripts/main", "hot_new");
  auto still = ints(loader.emit_event("frame", 1));
  CHECK(still.size() == 1 && still[0] == 1);
  loader.end_frame();
  loader.begin_frame();
  CHECK(!loader.has_pending_reload());
  auto after = ints(loader.emit_event("frame", 2));
  CHECK(after.size() == 1 && after[0] == 2);
  CHECK(loader.get_state("credits") == "5000");
  CHECK(loader.diagnostics().empty());
}

void test_no_mod_profile() {
  Profile empty;
  HookLoader loader;
  CHECK(loader.load_profile(empty));
  CHECK(loader.module_count() == 0);
  CHECK(loader.subscription_count() == 0);
  const uint64_t before = loader.instruction_count();
  CHECK(before == 0);
  auto r = loader.emit_event("frame");
  CHECK(r.empty());
  CHECK(loader.instruction_count() == 0);
  CHECK(loader.get_state("anything").empty());
}

void test_event_sites_and_unknown_events() {
  TempDir a;
  install_script(a.path, "scripts/main", "event_mod_a");
  Profile p;
  p.mods.push_back(make_mod("a", a.path, {"scripts/main.ts"}));
  HookLoader loader;
  CHECK(loader.load_profile(p));
  EventSites sites;
  sites.set_sink([&](const gt::mod::CoreEvent& event) { loader.on_core_event(event); });
  sites.fire_race_start("course1");
  CHECK(sites.fired().size() == 1 && sites.fired()[0].course_id == "course1");
  CHECK(loader.emit_event("not_an_event").empty());
  auto out = loader.emit_event("frame", 9);
  CHECK(out.size() == 1 && out[0].has_int && out[0].int_value == 1);
}

}  // namespace

int main() {
  test_load_order_dispatch();
  test_module_patch();
  test_function_and_method_patch();
  test_malformed_and_overlapping_patches();
  test_hot_reload_mid_frame();
  test_no_mod_profile();
  test_event_sites_and_unknown_events();
  if (g_failures != 0) {
    std::fprintf(stderr, "hook tests failed: %d\n", g_failures);
    return 1;
  }
  std::printf("hook tests passed\n");
  return 0;
}
