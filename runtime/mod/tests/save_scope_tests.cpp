// C5 profile-scoped save isolation tests.
#include <cstdio>
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "mod/extended_save.hpp"
#include "mod/save_scope.hpp"
#include "vfs/vfs.hpp"

namespace fs = std::filesystem;
static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static fs::path temp_root(const char* tag) {
  auto base = fs::temp_directory_path() / (std::string("gt-save-scope-") + tag + "-" + std::to_string(static_cast<long long>(::getpid())));
  fs::remove_all(base);
  fs::create_directories(base);
  return base;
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
static std::string vfs_read_all(gt::vfs::Vfs& vfs, const std::string& path) {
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
static bool vfs_write_all(gt::vfs::Vfs& vfs, const std::string& path, const std::string& data) {
  int fd = vfs.open(path, gt::vfs::PSP_O_RDWR | gt::vfs::PSP_O_CREAT | gt::vfs::PSP_O_TRUNC, 0777);
  if (fd < 0) return false;
  int64_t w = vfs.write(fd, data.data(), static_cast<int64_t>(data.size()));
  vfs.close(fd);
  return w == static_cast<int64_t>(data.size());
}

int main() {
  using namespace gt::save;
  const fs::path base = temp_root("main");
  const fs::path vanilla = base / "memstick";
  const fs::path vanilla_save = vanilla / "PSP/SAVEDATA/UCES01245/GAME.DAT";
  write_bytes(vanilla_save, "VANILLA-SAVE-BYTES");
  const std::string vanilla_bytes = read_bytes(vanilla_save);
  const std::string vanilla_hash = ExtendedSave::sha256_hex(vanilla_bytes);

  // Modded profile A writes through the VFS; vanilla file must stay byte-identical.
  const fs::path profile_a_dir = base / "profiles/a";
  SaveScope scope_a;
  std::string err;
  CHECK(SaveScope::from_launch(vanilla, "profile-a", profile_a_dir, true, &scope_a, &err));
  CHECK(scope_a.ensure(&err));
  CHECK(scope_a.mods_enabled());
  CHECK(!scope_a.uses_vanilla_root());
  CHECK(scope_a.ms0_root() == profile_a_dir);
  CHECK(scope_a.save_dir() == profile_a_dir / "PSP/SAVEDATA");
  CHECK(scope_a.sidecar_path() == profile_a_dir / "PSP/SAVEDATA/gt_extended_save.json");
  gt::vfs::Vfs vfs_a;
  vfs_a.mount("ms0:", scope_a.ms0_root());
  fs::create_directories(profile_a_dir / "PSP/SAVEDATA/UCES01245");
  CHECK(vfs_write_all(vfs_a, "ms0:/PSP/SAVEDATA/UCES01245/GAME.DAT", "PROFILE-A-SAVE"));
  CHECK(read_bytes(profile_a_dir / "PSP/SAVEDATA/UCES01245/GAME.DAT") == "PROFILE-A-SAVE");
  CHECK(read_bytes(vanilla_save) == vanilla_bytes);
  CHECK(ExtendedSave::sha256_hex(read_bytes(vanilla_save)) == vanilla_hash);

  // Profile B is isolated from A and vanilla.
  const fs::path profile_b_dir = base / "profiles/b";
  SaveScope scope_b;
  CHECK(SaveScope::from_launch(vanilla, "profile-b", profile_b_dir, true, &scope_b, &err));
  CHECK(scope_b.ensure(&err));
  fs::create_directories(profile_b_dir / "PSP/SAVEDATA/UCES01245");
  gt::vfs::Vfs vfs_b;
  vfs_b.mount("ms0:", scope_b.ms0_root());
  CHECK(vfs_write_all(vfs_b, "ms0:/PSP/SAVEDATA/UCES01245/GAME.DAT", "PROFILE-B-SAVE"));
  CHECK(read_bytes(profile_b_dir / "PSP/SAVEDATA/UCES01245/GAME.DAT") == "PROFILE-B-SAVE");
  CHECK(read_bytes(profile_a_dir / "PSP/SAVEDATA/UCES01245/GAME.DAT") == "PROFILE-A-SAVE");
  CHECK(read_bytes(vanilla_save) == vanilla_bytes);
  CHECK(vfs_read_all(vfs_b, "ms0:/PSP/SAVEDATA/UCES01245/GAME.DAT") == "PROFILE-B-SAVE");
  CHECK(vfs_read_all(vfs_a, "ms0:/PSP/SAVEDATA/UCES01245/GAME.DAT") == "PROFILE-A-SAVE");

  // Disabled mods / vanilla profile reads the untouched vanilla save.
  SaveScope vanilla_scope;
  CHECK(SaveScope::from_launch(vanilla, "vanilla", std::nullopt, false, &vanilla_scope, &err));
  CHECK(vanilla_scope.uses_vanilla_root());
  CHECK(vanilla_scope.ensure(&err));
  gt::vfs::Vfs vfs_v;
  vfs_v.mount("ms0:", vanilla_scope.ms0_root());
  CHECK(vfs_read_all(vfs_v, "ms0:/PSP/SAVEDATA/UCES01245/GAME.DAT") == vanilla_bytes);
  CHECK(read_bytes(vanilla_save) == vanilla_bytes);

  // --save-dir / --profile / --mods flag parsing and routing.
  SaveScopeFlags flags;
  CHECK(parse_save_scope_flags({"--profile", "slot2", "--save-dir", profile_a_dir.string(), "--mods", "--other"}, &flags, &err));
  CHECK(flags.profile_id == "slot2");
  CHECK(flags.mods_enabled);
  CHECK(flags.save_dir && *flags.save_dir == profile_a_dir);
  SaveScope scoped;
  CHECK(SaveScope::from_launch(vanilla, flags.profile_id, flags.save_dir, flags.mods_enabled, &scoped, &err));
  CHECK(scoped.ms0_root() == profile_a_dir);
  CHECK(!parse_save_scope_flags({"--save-dir"}, &flags, &err));
  CHECK(!parse_save_scope_flags({"--profile", "../escape"}, &flags, &err));

  // Default modded profile directory is outside the vanilla tree.
  SaveScope def;
  CHECK(SaveScope::from_launch(vanilla, "profile-default", std::nullopt, true, &def, &err));
  CHECK(def.ms0_root().lexically_normal().string().find("memstick/profiles") == std::string::npos);
  CHECK(def.ms0_root().parent_path().parent_path().filename() == "profiles");
  CHECK(def.ensure(&err));

  // A modded profile may not point at or overlap vanilla saves.
  SaveScope overlap;
  CHECK(!SaveScope::from_launch(vanilla, "bad", vanilla, true, &overlap, &err));
  CHECK(!SaveScope::from_launch(vanilla, "bad", vanilla / "PSP/SAVEDATA", true, &overlap, &err));
  CHECK(!SaveScope::from_launch(vanilla, "bad", base, true, &overlap, &err));
  CHECK(!SaveScope::from_launch(vanilla, "../x", std::nullopt, true, &overlap, &err));

  // resolve_ms0 refuses traversal and foreign devices.
  fs::path resolved;
  CHECK(scope_a.resolve_ms0("ms0:/PSP/SAVEDATA/UCES01245/GAME.DAT", &resolved, &err));
  CHECK(resolved == profile_a_dir / "PSP/SAVEDATA/UCES01245/GAME.DAT");
  CHECK(!scope_a.resolve_ms0("ms0:/../memstick/PSP/SAVEDATA/UCES01245/GAME.DAT", &resolved, &err));
  CHECK(!scope_a.resolve_ms0("disc0:/PSP/SAVEDATA/x", &resolved, &err));

  // Vanilla save hash still untouched after all modded writes.
  CHECK(ExtendedSave::sha256_hex(read_bytes(vanilla_save)) == vanilla_hash);

  fs::remove_all(base);
  if (g_failures) {
    std::fprintf(stderr, "save_scope_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("save_scope_tests: ok\n");
  return 0;
}
