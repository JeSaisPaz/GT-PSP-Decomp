// Bridge test: SidecarSave (ISave over ExtendedSave) matches SaveDouble
// semantics and persists through the profile sidecar without touching vanilla.
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "mod/api/gtts_save.hpp"
#include "mod/extended_save.hpp"
#include "mod/save_adapter.hpp"

namespace fs = std::filesystem;
static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static fs::path temp_dir(const char* tag) {
  auto p = fs::temp_directory_path() / (std::string("gt-save-adapter-") + tag + "-" + std::to_string(static_cast<long long>(::getpid())));
  fs::remove_all(p);
  fs::create_directories(p);
  return p;
}
static void write_bytes(const fs::path& p, const std::string& data) {
  fs::create_directories(p.parent_path());
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(data.data(), static_cast<std::streamsize>(data.size()));
}
static std::string read_bytes(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

int main() {
  using namespace gt::save;
  const fs::path base = temp_dir("main");
  const fs::path vanilla = base / "vanilla/GAME.DAT";
  write_bytes(vanilla, "VANILLA-BYTES");
  const std::string vanilla_bytes = read_bytes(vanilla);
  const fs::path sidecar = base / "profile/PSP/SAVEDATA/gt_extended_save.json";

  // No store attached: every operation returns save_unavailable.
  {
    SidecarSave none("mod_a", "profile_a", nullptr);
    std::string s;
    int i = 0;
    gtts::SaveRecord rec;
    std::vector<std::string> ks;
    CHECK(none.get_string("k", &s).code == "save_unavailable");
    CHECK(none.set_string("k", "v").code == "save_unavailable");
    CHECK(none.set_int("k", 1).code == "save_unavailable");
    CHECK(none.get_int("k", &i).code == "save_unavailable");
    CHECK(none.set_record("k", rec).code == "save_unavailable");
    CHECK(none.get_record("k", &rec).code == "save_unavailable");
    CHECK(none.remove("k").code == "save_unavailable");
    CHECK(none.keys(&ks).code == "save_unavailable");
    CHECK(none.namespace_id() == "gtts:mod_a");
  }

  ExtendedSave es(sidecar, vanilla);
  std::string code, msg;
  CHECK(es.bind_to_vanilla_save(&code, &msg));
  SidecarSave live("mod_a", "profile_a", &es);
  gtts::SaveDouble dbl("mod_a", "profile_a");

  auto run = [&](auto&& fn) {
    auto a = fn(live);
    auto b = fn(dbl);
    CHECK(a.ok == b.ok);
    if (!a.ok || !b.ok) CHECK(a.code == b.code);
  };
  auto rec = gtts::SaveRecord{{{"name", gtts::SaveValue::make_string("club")},
                               {"round", gtts::SaveValue::make_int(3)},
                               {"done", gtts::SaveValue::make_bool(true)}}};
  std::string s;
  int i = 0;
  gtts::SaveRecord out;
  std::vector<std::string> ks;
  run([&](gtts::ISave& s_) { return s_.set_string("title", "GT"); });
  run([&](gtts::ISave& s_) { return s_.set_int("round", 3); });
  run([&](gtts::ISave& s_) { return s_.set_record("progress", rec); });
  run([&](gtts::ISave& s_) { return s_.get_string("title", &s); });
  run([&](gtts::ISave& s_) { return s_.get_int("round", &i); });
  run([&](gtts::ISave& s_) { return s_.get_record("progress", &out); });
  run([&](gtts::ISave& s_) { return s_.keys(&ks); });
  CHECK(s == "GT" && i == 3 && out == rec && ks.size() == 3);
  run([&](gtts::ISave& s_) { return s_.get_string("round", &s); });
  run([&](gtts::ISave& s_) { return s_.get_int("title", &i); });
  run([&](gtts::ISave& s_) { return s_.set_string("bad key", "x"); });
  run([&](gtts::ISave& s_) { return s_.get_int("missing", &i); });
  run([&](gtts::ISave& s_) { return s_.remove("missing"); });
  for (int n = 0; n < 200; ++n) {
    run([&](gtts::ISave& s_) { return s_.set_string("k" + std::to_string(n), "value"); });
  }
  run([&](gtts::ISave& s_) { return s_.keys(&ks); });
  CHECK(ks.size() == 128);
  run([&](gtts::ISave& s_) { return s_.remove("title"); });
  run([&](gtts::ISave& s_) { return s_.get_string("title", &s); });
  // mod isolation in same profile sidecar
  SidecarSave mod_b("mod_b", "profile_a", &es);
  CHECK(mod_b.set_string("only_b", "yes").ok);
  CHECK(mod_b.get_string("only_b", &s).ok && s == "yes");
  CHECK(es.get("gtts:mod_a", "only_b", &s) == false);
  CHECK(read_bytes(vanilla) == vanilla_bytes);
  // Reload from disk into a fresh adapter/store.
  ExtendedSave es2(sidecar, vanilla);
  CHECK(es2.bind_to_vanilla_save(&code, &msg));
  CHECK(es2.load(true, &code, &msg));
  SidecarSave live2("mod_a", "profile_a", &es2);
  CHECK(live2.get_int("round", &i).ok && i == 3);
  CHECK(live2.get_record("progress", &out).ok && out == rec);
  CHECK(read_bytes(vanilla) == vanilla_bytes);
  fs::remove_all(base);
  if (g_failures) {
    std::fprintf(stderr, "save_adapter_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("save_adapter_tests: ok\n");
  return 0;
}
