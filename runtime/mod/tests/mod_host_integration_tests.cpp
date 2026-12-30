#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include "mod/mod_host.hpp"
#include "mod/save_scope.hpp"
#include "mod/tables/specdb.hpp"
#include "mod/tables/strdb.hpp"
#include "mod/tables/xml_list.hpp"
#include "vfs/vfs.hpp"

namespace fs = std::filesystem;
static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static void put16(std::vector<uint8_t>& v, uint16_t x) { v.push_back(uint8_t(x)); v.push_back(uint8_t(x >> 8)); }
static void put32(std::vector<uint8_t>& v, uint32_t x) { for (int i = 0; i < 4; ++i) v.push_back(uint8_t(x >> (8 * i))); }
static std::vector<uint8_t> make_dbt(uint32_t row_size, const std::vector<std::pair<uint32_t, std::vector<uint8_t>>>& rows) {
  std::vector<uint8_t> out;
  put32(out, 0x42445447u);
  put16(out, 0);
  put16(out, 8);
  put32(out, uint32_t(rows.size()));
  put32(out, row_size);
  for (size_t i = 0; i < rows.size(); ++i) { put32(out, rows[i].first); put32(out, uint32_t(i * row_size)); }
  for (auto& r : rows) out.insert(out.end(), r.second.begin(), r.second.end());
  return out;
}
static std::vector<uint8_t> bytes_of(const std::string& s) { return std::vector<uint8_t>(s.begin(), s.end()); }
static void write_file(const fs::path& p, const std::string& data) {
  fs::create_directories(p.parent_path());
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(data.data(), std::streamsize(data.size()));
}
static std::string read_vfs(gt::vfs::Vfs& vfs, const std::string& path) {
  int fd = vfs.open(path, gt::vfs::PSP_O_RDONLY, 0);
  if (fd < 0) return {};
  std::string out; char buf[128];
  for (;;) {
    int64_t n = vfs.read(fd, buf, sizeof(buf));
    if (n <= 0) break;
    out.append(buf, size_t(n));
  }
  vfs.close(fd);
  return out;
}
static gt::mod::ProfileMod make_mod(const std::string& id, const fs::path& dir, uint32_t order) {
  gt::mod::ProfileMod m;
  m.id = id; m.name = id; m.version = "1.0.0"; m.path = dir.string(); m.order = order;
  m.data_dir = (dir / "data").string();
  return m;
}

int main() {
  const fs::path base = fs::temp_directory_path() / ("gt-mod-host-int-" + std::to_string(static_cast<long long>(::getpid())));
  std::error_code ec;
  fs::remove_all(base, ec);
  fs::create_directories(base);

  std::vector<uint8_t> row1(25, 0), row2(25, 0);
  row1[8] = 100; row2[8] = 200;
  std::map<std::string, std::vector<uint8_t>> bases = {
      {"specdb/GT_PSP_JP2817/GENERIC_CAR.dbt", make_dbt(25, {{1, row1}, {2, row2}})},
      {"textdata/gt5m/carlist.xml", bytes_of("<CarData><car code=\"aa\" name=\"A\" power=\"1\"/></CarData>")},
  };
  // SDB base for StrDB patch.
  {
    std::vector<uint8_t> sdb;
    put32(sdb, 0x54535447u); put32(sdb, 1); put32(sdb, 1); put32(sdb, 0); put32(sdb, 0);
    put16(sdb, 6); sdb.insert(sdb.end(), {'H','e','l','l','o',0});
    bases["specdb/GT_PSP_JP2817/StrDB.sdb"] = sdb;
  }
  auto read_base = [&](const std::string& path, std::vector<uint8_t>* out) {
    auto it = bases.find(path);
    if (it == bases.end()) return false;
    *out = it->second;
    return true;
  };

  const fs::path mod_a = base / "mods/a";
  const fs::path mod_b = base / "mods/b";
  write_file(mod_a / "psp_game/usrdir/probe.txt", "A");
  write_file(mod_b / "psp_game/usrdir/probe.txt", "B");
  write_file(mod_a / "GT.VOL/extra/a.txt", "volA");
  write_file(mod_b / "GT.VOL/extra/b.txt", "volB");
  write_file(mod_a / "patches/a.json",
      R"({"format":"gt.patches.v1","mod":"a","patches":[{"format":"gt.specdb.row.v1","table":"GENERIC_CAR","ops":[{"op":"upsert","row":1,"fields":{"price":111}}]},{"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"bb","element":{"name":"B","power":"2"}}]}]})");
  write_file(mod_b / "patches/b.json",
      R"({"format":"gt.specdb.row.v1","table":"GENERIC_CAR","ops":[{"op":"upsert","row":2,"fields":{"price":222}}]})");
  write_file(mod_b / "build/patches/patches.json",
      R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"0","value":"Changed"}]})");

  gt::mod::Profile p;
  auto ma = make_mod("a", mod_a, 0);
  ma.patches = {"patches/a.json"};
  auto mb = make_mod("b", mod_b, 1);
  mb.patches = {"patches/b.json"};
  p.mods = {ma, mb};

  gt::mod::ModHostOptions opts;
  opts.schema_dir = fs::path(GT_REPO_ROOT) / "schemas/patches";
  opts.generated_root = base / "generated";
  opts.generated_mod_name = "gtmod-merged";
  opts.read_base = read_base;
  opts.game_root = base / "game";
  opts.profile_data_root = base / "profile_data";
  opts.vanilla_save_root = base / "vanilla_save";

  gt::mod::ModHost host;
  std::string err;
  CHECK(host.load(p, opts, &err));
  if (!err.empty()) std::fprintf(stderr, "load error: %s\n", err.c_str());
  CHECK(host.loaded());
  CHECK(host.merge().errors.empty());
  CHECK(host.merge().conflicts.empty());
  CHECK(host.merge().overrides.size() == 5);

  // Generated merged overrides materialised in VFS layout.
  const fs::path gen = base / "generated/gtmod-merged/GT.VOL";
  CHECK(fs::is_regular_file(gen / "specdb/GT_PSP_JP2817/GENERIC_CAR.dbt"));
  CHECK(fs::is_regular_file(gen / "specdb/GT_PSP_JP2817/StrDB.sdb"));
  CHECK(fs::is_regular_file(gen / "textdata/gt5m/carlist.xml"));
  {
    std::vector<uint8_t> merged;
    for (const auto& ov : host.overrides()) if (ov.path == "specdb/GT_PSP_JP2817/GENERIC_CAR.dbt") merged = ov.bytes;
    CHECK(!merged.empty());
    gt::mod::tables::DbtTable t;
    std::vector<gt::mod::tables::TableError> te;
    CHECK(gt::mod::tables::parse_dbt(merged, &t, &te) && te.empty());
    CHECK(t.rows.size() == 2);
    if (t.rows.size() == 2) {
      CHECK(t.rows[0].data[8] == 111 % 256);  // 111
      CHECK(t.rows[0].data[9] == 0);
      CHECK(t.rows[1].data[8] == 222 % 256);
    }
  }

  // VFS mod dir order: last wins, both mod files visible; generated table
  // overrides are supplied separately as highest-precedence entries.
  gt::vfs::Vfs vfs;
  const fs::path disc = base / "disc";
  write_file(disc / "psp_game/usrdir/vanilla.txt", "V");
  vfs.mount("disc0:", disc);
  host.apply_to_vfs(vfs);
  CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt") == "B");
  CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/vanilla.txt") == "V");
  CHECK(host.ordered_mod_dirs().size() == 2 && host.ordered_mod_dirs()[0] == mod_a);
  CHECK(host.overrides().size() == 5);

  // Empty profile clears overrides and leaves vanilla files untouched.
  gt::mod::Profile empty;
  gt::mod::ModHost empty_host;
  CHECK(empty_host.load(empty, opts, &err));
  CHECK(empty_host.overrides().empty());
  CHECK(empty_host.ordered_mod_dirs().empty());
  empty_host.apply_to_vfs(vfs);
  CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/probe.txt").empty());
  CHECK(read_vfs(vfs, "disc0:/psp_game/usrdir/vanilla.txt") == "V");

  // Overlapping record patches are reported as conflicts (last wins).
  {
    gt::mod::Profile cp = p;
    write_file(mod_b / "patches/b.json",
        R"({"format":"gt.specdb.row.v1","table":"GENERIC_CAR","ops":[{"op":"upsert","row":1,"fields":{"price":333}}]})");
    gt::mod::ModHost ch;
    std::string cerr;
    CHECK(ch.load(cp, opts, &cerr));
    CHECK(!ch.merge().conflicts.empty());
  }

  // A file the mod does not have comes from what was converted from the disc for it; its own wins.
  {
    auto mod = make_mod("c", base / "mods/c", 0);
    mod.converted = (base / "converted/c").string();
    write_file(base / "mods/c/pictures/both.png", "own");
    write_file(base / "converted/c/pictures/both.png", "disc");
    write_file(base / "converted/c/sounds/only.wav", "disc");
    write_file(base / "converted/secret", "x");
    std::vector<uint8_t> out;
    CHECK(gt::mod::read_mod_asset(mod, "pictures/both.png", &out) && out == bytes_of("own"));
    CHECK(gt::mod::read_mod_asset(mod, "sounds/only.wav", &out) && out == bytes_of("disc"));
    CHECK(!gt::mod::read_mod_asset(mod, "sounds/none.wav", &out));
    CHECK(!gt::mod::read_mod_asset(mod, "../secret", &out));
  }

  // A GT.VOL script runs unchecked: only a mod allowed as unsafe may bring one, however it is named.
  {
    for (const auto& [rel, data] : {std::pair<const char*, const char*>{"gt.Vol/scripts/x.ADC", "x"},
                                    {"GT.VOL/scripts/y.bin", "ADCH012"},
                                    {"GT.VOL/piece/z.img", "\xC5\xEE\xF7\xFFpacked"},
                                    {"GT.VOL/piece/w.img", "\x45\xDB\xFD\xFEpacked"}}) {
      const fs::path mod_c = base / "mods/c";
      fs::remove_all(mod_c);
      write_file(mod_c / rel, data);
      gt::mod::Profile sp;
      sp.mods = {make_mod("c", mod_c, 0)};
      gt::mod::ModHost sh;
      std::string serr;
      CHECK(!sh.load(sp, opts, &serr));
      CHECK(serr.find(rel) != std::string::npos);
      sp.mods[0].is_unsafe = true;
      CHECK(sh.load(sp, opts, &serr));
    }
  }

  // A file past the launcher's limits is not read: the load fails and names the mod and the file.
  for (const auto& [rel, bytes] : {std::pair<const char*, std::uintmax_t>{"patches/big.json", (4u << 20) + 1},
                                   {"GT.VOL/movie/big.pmf", (64u << 20) + 1}}) {
    const fs::path mod_big = base / "mods/big";
    fs::remove_all(mod_big);
    write_file(mod_big / rel, "{}");
    fs::resize_file(mod_big / rel, bytes);
    gt::mod::Profile bp;
    bp.mods = {make_mod("big", mod_big, 0)};
    if (std::string(rel).starts_with("patches/")) bp.mods[0].patches = {rel};
    gt::mod::ModHost bh;
    std::string berr;
    CHECK(!bh.load(bp, opts, &berr));
    CHECK(berr.find(rel) != std::string::npos && berr.find("mod big") != std::string::npos &&
          berr.find("larger") != std::string::npos);
  }

  // The cars the launcher painted: the pointer names a folder of the cache, never anything else.
  {
    const fs::path cache = base / "liveries";
    const std::string key(64, 'a');
    write_file(cache / key / "car.gtcar", "car");
    write_file(cache / "m.night.txt", key);
    write_file(cache / "m.gone.txt", std::string(64, 'b'));
    write_file(cache / "m.up.txt", "../liveries/" + key);
    write_file(cache / "m.long.txt", key + "\n");
    write_file(base / "outside.txt", key);
    CHECK(gt::mod::made_car_folder(cache, "m", "night") == cache / key);
    for (const char* none : {"gone", "up", "long", "no", "", "../../outside", "Night", "night.txt"})
      CHECK(gt::mod::made_car_folder(cache, "m", none).empty());
    CHECK(gt::mod::made_car_folder(cache, "../liveries/m", "night").empty());
    CHECK(gt::mod::made_car_folder({}, "m", "night").empty());
  }

  // Launch/profile flag compatibility (C16 id+path and B2 path-only forms).
  {
    gt::mod::ProfileLaunchArgs la;
    std::vector<std::string> sa;
    CHECK(gt::mod::parse_profile_launch_args({"--profile", "samples", "--profile-resolved", "/tmp/profiles/samples/profile.resolved.json", "--save-dir", "/tmp/save"}, &la, &sa));
    CHECK(la.profile_id == "samples" && la.resolved_profile == "/tmp/profiles/samples/profile.resolved.json" && la.mods_enabled);
    CHECK(std::find(sa.begin(), sa.end(), "--profile") != sa.end());
    CHECK(std::find(sa.begin(), sa.end(), "--profile-resolved") == sa.end());
    gt::save::SaveScopeFlags sf;
    std::string se;
    CHECK(gt::save::parse_save_scope_flags(sa, &sf, &se) && sf.profile_id == "samples");
    gt::mod::ProfileLaunchArgs lb;
    std::vector<std::string> sb;
    CHECK(gt::mod::parse_profile_launch_args({"--profile", "/tmp/profiles/demo/profile.resolved.json"}, &lb, &sb));
    CHECK(lb.profile_id == "demo" && lb.resolved_profile == "/tmp/profiles/demo/profile.resolved.json" && lb.mods_enabled);
    CHECK(gt::save::parse_save_scope_flags(sb, &sf, &se) && sf.profile_id == "demo" && sf.mods_enabled);
  }

  // Scoped saves: modded profile root never overlaps vanilla save root.
  {
    gt::save::SaveScope scope;
    std::string serr;
    CHECK(gt::save::SaveScope::from_launch(base / "vanilla_save", "prof", base / "profile_save", true, &scope, &serr));
    CHECK(scope.mods_enabled() && scope.ms0_root() == base / "profile_save");
  }

  fs::remove_all(base, ec);
  if (g_failures) {
    std::fprintf(stderr, "mod_host_integration: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("mod_host_integration: ok\n");
  return 0;
}
