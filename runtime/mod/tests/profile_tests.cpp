// B2 mod host tests: resolved profile loading, VFS set_mods ordering/generated
// precedence, and sandbox path/permission enforcement.
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "mod/profile.hpp"
#include "mod/sandbox.hpp"
#include "vfs/vfs.hpp"

namespace fs = std::filesystem;
static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static fs::path temp_root(const char* tag) {
  auto base = fs::temp_directory_path() / (std::string("gt-mod-host-") + tag + "-" + std::to_string(static_cast<long long>(::getpid())));
  fs::remove_all(base);
  fs::create_directories(base);
  return base;
}
static void write_file(const fs::path& p, const std::string& data) {
  fs::create_directories(p.parent_path());
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(data.data(), static_cast<std::streamsize>(data.size()));
}
static std::string read_vfs(gt::vfs::Vfs& vfs, const std::string& path) {
  int fd = vfs.open(path, gt::vfs::PSP_O_RDONLY, 0);
  if (fd < 0) return {};
  std::string out;
  char buf[256];
  for (;;) {
    int64_t n = vfs.read(fd, buf, sizeof(buf));
    if (n <= 0) break;
    out.append(buf, static_cast<size_t>(n));
  }
  vfs.close(fd);
  return out;
}

static std::string profile_json(const std::string& mods_json) {
  return "{\"version\":1,\"game\":\"UCES01245@2.00\",\"api_version\":\"" + std::string(gt::mod::Profile::kApiVersion) + "\",\"mods\":[" + mods_json + "]}";
}
static std::string mod_json(const std::string& id, const fs::path& path, const fs::path& data_dir, int order,
                            bool unsafe, const std::string& permissions_json) {
  auto esc = [](const std::string& s) {
    std::string o;
    for (char c : s) {
      if (c == '\\' || c == '"') o.push_back('\\');
      o.push_back(c);
    }
    return o;
  };
  return "{\"id\":\"" + id + "\",\"name\":\"" + id + "\",\"version\":\"1.0.0\",\"path\":\"" + esc(path.string()) +
         "\",\"order\":" + std::to_string(order) + ",\"unsafe\":" + (unsafe ? "true" : "false") +
         ",\"enhancement\":false,\"permissions\":[" + permissions_json +
         "],\"scripts\":[],\"patches\":[],\"script_patches\":[],\"raw_hooks\":[],\"recipes\":[],\"data_dir\":\"" +
         esc(data_dir.string()) + "\"}";
}

int main() {
  const fs::path base = temp_root("main");

  // --- Profile parsing / validation -----------------------------------------
  {
    const fs::path mod_a = base / "mods/a";
    const fs::path mod_b = base / "mods/b";
    const fs::path data_a = base / "profile/data/a";
    const fs::path data_b = base / "profile/data/b";
    const std::string json = profile_json(
        mod_json("b", mod_b, data_b, 1, true, "\"fs\",\"json\"") + "," +
        mod_json("a", mod_a, data_a, 0, false, "\"fs\""));
    gt::mod::Profile p;
    std::string err;
    CHECK(gt::mod::Profile::load_json(json, &p, &err));
    CHECK(p.version == 1 && p.game == "UCES01245@2.00" && p.api_version == gt::mod::Profile::kApiVersion);
    CHECK(p.mods.size() == 2);
    CHECK(p.mods[0].id == "a" && p.mods[1].id == "b");  // sorted by order
    CHECK(p.mods[0].permissions.size() == 1 && p.mods[0].permissions[0] == "fs");
    CHECK(p.mods[1].is_unsafe && p.mods[1].permissions.size() == 2);
    CHECK(p.find_mod("a") != nullptr && p.find_mod("missing") == nullptr);

    const fs::path profile_file = base / "profile.resolved.json";
    write_file(profile_file, json);
    gt::mod::Profile p2;
    CHECK(gt::mod::Profile::load_file(profile_file, &p2, &err) && p2.mods.size() == 2);

    gt::mod::Profile empty;
    CHECK(gt::mod::Profile::load_json(profile_json(""), &empty, &err));
    CHECK(empty.empty() && empty.car_numbers.empty());

    // The numbers the launcher gives moved cars; one outside the mods' range is refused.
    const std::string list = profile_json("");
    const auto numbered = [&](const char* number) {
      return list.substr(0, list.size() - 1) + ",\"car_numbers\":{\"gt_510\":" + number + "}}";
    };
    gt::mod::Profile moved;
    CHECK(gt::mod::Profile::load_json(numbered("34836"), &moved, &err) && moved.car_numbers.at("gt_510") == 34836);
    CHECK(!gt::mod::Profile::load_json(numbered("12"), &moved, &err));
    CHECK(!gt::mod::Profile::load_json(numbered("65280"), &moved, &err));
    CHECK(!gt::mod::Profile::load_json(list.substr(0, list.size() - 1) + ",\"brand_numbers\":{\"b\":256}}", &moved, &err));
    gt::mod::Profile bad;
    CHECK(!gt::mod::Profile::load_json("{", &bad, &err));
    CHECK(!gt::mod::Profile::load_json(
        "{\"version\":1,\"game\":\"OTHER\",\"api_version\":\"" + std::string(gt::mod::Profile::kApiVersion) + "\",\"mods\":[]}", &bad, &err) &&
        err.find("game") != std::string::npos);
    CHECK(!gt::mod::Profile::load_json(
        "{\"version\":99,\"game\":\"UCES01245@2.00\",\"api_version\":\"" + std::string(gt::mod::Profile::kApiVersion) + "\",\"mods\":[]}", &bad, &err));
    CHECK(!gt::mod::Profile::load_json(
        "{\"version\":1,\"game\":\"UCES01245@2.00\",\"api_version\":\"9.9.9\",\"mods\":[]}", &bad, &err));
    CHECK(!gt::mod::Profile::load_json(profile_json(mod_json("a", mod_a, data_a, 0, false, "\"fs\"")) , &bad, &err) == false);
    // duplicate id rejected
    CHECK(!gt::mod::Profile::load_json(profile_json(
        mod_json("a", mod_a, data_a, 0, false, "\"fs\"") + "," +
        mod_json("a", mod_b, data_b, 1, false, "\"fs\"")), &bad, &err));
    // unknown permission rejected
    CHECK(!gt::mod::Profile::load_json(profile_json(mod_json("a", mod_a, data_a, 0, false, "\"bogus\"")), &bad, &err));
    // unsafe script path rejected
    const std::string bad_script = profile_json(
        "{\"id\":\"a\",\"name\":\"a\",\"version\":\"1.0\",\"path\":\"" + mod_a.string() +
        "\",\"order\":0,\"unsafe\":false,\"enhancement\":false,\"permissions\":[\"fs\"],\"scripts\":[\"../escape.ts\"],\"patches\":[],\"script_patches\":[],\"raw_hooks\":[],\"recipes\":[],\"data_dir\":\"" +
        data_a.string() + "\"}");
    CHECK(!gt::mod::Profile::load_json(bad_script, &bad, &err));
  }

  // --- VFS set_mods: two-mod order + generated override precedence ----------
  {
    const fs::path game = base / "vfs/game";
    write_file(game / "psp_game/usrdir/probe.txt", "vanilla");
    write_file(game / "psp_game/usrdir/vanilla_only.txt", "VO");
    const fs::path mod_a = base / "vfs/mods/a";
    const fs::path mod_b = base / "vfs/mods/b";
    write_file(mod_a / "psp_game/usrdir/probe.txt", "modA");
    write_file(mod_a / "psp_game/usrdir/only_a.txt", "A");
    write_file(mod_b / "psp_game/usrdir/probe.txt", "modB");
    write_file(mod_b / "psp_game/usrdir/only_b.txt", "B");

    gt::vfs::Vfs vfs;
    vfs.mount("disc0:", game);
    vfs.set_mods({}, {});
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt") == "vanilla");
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/vanilla_only.txt") == "VO");

    vfs.set_mods({mod_a, mod_b}, {});
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt") == "modB");  // last wins
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/only_a.txt") == "A");
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/only_b.txt") == "B");
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/vanilla_only.txt") == "VO");

    // Reverse order -> A wins.
    vfs.set_mods({mod_b, mod_a}, {});
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt") == "modA");

    // Generated override wins over every mod dir.
    std::vector<uint8_t> gen = {'g', 'e', 'n'};
    std::vector<gt::vfs::Vfs::ModOverride> gen_ov = {
        {"psp_game/usrdir/probe.txt", gen},
        {"psp_game/usrdir/generated_only.txt", {'G'}},
    };
    vfs.set_mods({mod_a, mod_b}, gen_ov);
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt") == "gen");
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/generated_only.txt") == "G");
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/only_a.txt") == "A");
    gt::vfs::Stat st{};
    CHECK(vfs.getstat("disc0:/psp_game/usrdir/probe.txt", &st) == 0 && st.st_size == 3);
    // Clear -> vanilla again.
    vfs.set_mods({}, {});
    CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt") == "vanilla");
  }

  // --- Sandbox ---------------------------------------------------------------
  {
    const fs::path game = base / "sb/game";
    const fs::path outside = base / "sb/outside";
    const fs::path vanilla = base / "sb/vanilla_save";
    const fs::path profile_data = base / "sb/profile_data";
    const fs::path mod_a_dir = base / "sb/mods/a";
    const fs::path mod_b_dir = base / "sb/mods/b";
    const fs::path mod_d_dir = base / "sb/mods/d";
    const fs::path data_a = profile_data / "a";
    const fs::path data_b = profile_data / "b";
    const fs::path data_d = profile_data / "d";
    write_file(mod_a_dir / "readme.txt", "own readme");
    write_file(game / "info.txt", "game info");
    write_file(game / "data/race.txt", "game race");
    write_file(outside / "secret.txt", "secret");
    write_file(vanilla / "GAME.DAT", "vanilla");
    fs::create_directories(data_a);
    fs::create_directories(data_b);
    fs::create_directories(data_d);

    std::vector<gt::mod::ProfileMod> mods;
    auto mk = [&](const std::string& id, fs::path path, fs::path dd, bool unsafe, std::vector<std::string> perms) {
      gt::mod::ProfileMod m;
      m.id = id;
      m.name = id;
      m.version = "1.0.0";
      m.path = path.string();
      m.order = static_cast<uint32_t>(mods.size());
      m.is_unsafe = unsafe;
      m.permissions = std::move(perms);
      m.data_dir = dd.string();
      mods.push_back(std::move(m));
    };
    mk("a", mod_a_dir, data_a, false, {"fs"});
    mk("b", mod_b_dir, data_b, false, {"fs"});
    mk("c", mod_a_dir, profile_data / "c", false, {});
    mk("d", mod_d_dir, data_d, true, {"fs"});
    gt::mod::Sandbox sb(game, profile_data, vanilla, mods);

    std::string text, err;
    // Own mod folder + game data readable with declared fs permission.
    CHECK(sb.read_file("a", "readme.txt", &text).ok && text == "own readme");
    CHECK(sb.read_file("a", "game/info.txt", &text).ok && text == "game info");
    CHECK(sb.read_file("a", "data/race.txt", &text).ok && text == "game race");
    CHECK(!sb.read_file("a", "missing.txt", &text).ok);
    // Traversal/absolute denied for sandboxed mods.
    CHECK(sb.read_file("a", "../outside/secret.txt", &text).code == "invalid_path");
    CHECK(sb.read_file("a", "/etc/passwd", &text).code == "invalid_path");
    CHECK(sb.write_file("a", "../b/note.txt", "x").code == "invalid_path");
    CHECK(sb.write_file("a", (data_b / "note.txt").string(), "x").code == "invalid_path");
    CHECK(sb.write_file("a", "/tmp/gt-mod-host-escape.txt", "x").code == "invalid_path");
    // Own data write allowed and contained.
    auto wr = sb.write_file("a", "sub/note.txt", "hello");
    CHECK(wr.ok && wr.path == data_a / "sub/note.txt");
    CHECK(fs::exists(data_a / "sub/note.txt"));
    CHECK(!fs::exists(profile_data / "b/note.txt"));
    // Undeclared permission denied.
    CHECK(sb.read_file("c", "readme.txt", &text).code == "permission_missing");
    CHECK(sb.write_file("c", "note.txt", "x").code == "permission_missing");
    std::string code, msg;
    CHECK(sb.check_permission("c", "fs", false, &code, &msg) == false && code == "permission_missing");
    CHECK(sb.check_permission("a", "fs", false, &code, &msg) == true);
    CHECK(sb.check_permission("a", "json", false, &code, &msg) == false && code == "permission_missing");
    CHECK(sb.check_permission("a", "fs", true, &code, &msg) == false && code == "unsafe_required");
    CHECK(sb.check_permission("d", "fs", true, &code, &msg) == true);
    // Unsafe + fs permits unrestricted access and reports it.
    size_t reports_before = sb.reports().size();
    const fs::path outside_target = outside / "unrestricted.txt";
    auto uw = sb.write_file("d", outside_target.string(), "free");
    CHECK(uw.ok && uw.unrestricted && fs::exists(outside_target));
    CHECK(sb.reports().size() > reports_before);
    CHECK(sb.reports().back().mod_id == "d" && sb.reports().back().kind == "unrestricted_write");
    CHECK(sb.read_file("d", (outside / "secret.txt").string(), &text).ok && text == "secret");
    CHECK(sb.reports().back().kind == "unrestricted_read");
    // Data dir paths are profile-scoped, never vanilla save.
    CHECK(sb.data_dir_for("a") == data_a);
    CHECK(!sb.write_file("a", "../../../vanilla_save/GAME.DAT", "x").ok);
    // Symlink escape denied for sandboxed reads (Unix).
    std::error_code ec;
    fs::create_directory_symlink(outside, mod_a_dir / "link", ec);
    if (!ec) {
      auto sr = sb.read_file("a", "link/secret.txt", &text);
      CHECK(!sr.ok && (sr.code == "path_denied" || sr.code == "invalid_path" || sr.code == "not_found"));
    }
  }

  // The path rule is the launcher's (gtcore archive::validate_entry_name): what passes there passes here.
  {
    const auto loads = [&](const std::string& script) {
      std::string json = mod_json("p", base, base / "data", 0, false, "");
      const std::string key = "\"scripts\":[";
      std::string escaped;
      for (char c : script) escaped += c == '\\' || c == '"' ? std::string("\\") + c : std::string(1, c);
      json.insert(json.find(key) + key.size(), "\"" + escaped + "\"");
      gt::mod::Profile p;
      std::string err;
      return gt::mod::Profile::load_json(profile_json(json), &p, &err);
    };
    for (const char* good : {"scripts/main.ts", "a b/c.d.ts", "console.ts", "com10/a.ts", "lpt0.ts", "\xC3\xA9.ts"}) CHECK(loads(good));
    for (const char* bad : {"/a.ts", "a/", "a//b.ts", "./a.ts", "a/../b.ts", "a..b.ts", "a\\b.ts", "c:a.ts", "a<b.ts", "a>b.ts",
                            "a\"b.ts", "a|b.ts", "a?b.ts", "a*b.ts", "a\x7f.ts", "dir./a.ts", "dir /a.ts", "a.ts ", "CON", "con.ts",
                            "x/Aux .ts", "nul.tar.gz", "COM1.ts", "lpt9", "com\xC2\xB9.ts", "LPT\xC2\xB3"})
      CHECK(!loads(bad));
    CHECK(loads(std::string(512, 'a')) && !loads(std::string(513, 'a')));
  }

  fs::remove_all(base);
  if (g_failures) {
    std::fprintf(stderr, "mod_host_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("mod_host_tests: ok\n");
  return 0;
}
