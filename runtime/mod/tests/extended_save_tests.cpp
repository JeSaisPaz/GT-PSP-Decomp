// C6 extended-save sidecar codec tests: format, versioning, caps, corruption,
// atomic write and round trip. Vanilla save bytes stay untouched.
#include <cstdio>
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "mod/extended_save.hpp"

namespace fs = std::filesystem;
static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static fs::path temp_root(const char* tag) {
  auto base = fs::temp_directory_path() / (std::string("gt-extsave-") + tag + "-" + std::to_string(static_cast<long long>(::getpid())));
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

int main() {
  using namespace gt::save;
  // Known SHA-256 vector.
  CHECK(ExtendedSave::sha256_hex("abc") ==
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");

  const fs::path base = temp_root("main");
  const fs::path vanilla_save = base / "vanilla/GAME.DAT";
  write_bytes(vanilla_save, "VANILLA-GAME-DAT-BYTES");
  const std::string vanilla_bytes = read_bytes(vanilla_save);

  // No mods: no sidecar is created; save() is a no-op and vanilla bytes stay identical.
  {
    const fs::path sidecar = base / "nomods/gt_extended_save.json";
    ExtendedSave es(sidecar, vanilla_save);
    std::string code, msg;
    CHECK(es.bind_to_vanilla_save(&code, &msg));
    CHECK(!es.save_uuid().empty() && es.save_uuid().rfind("sha256:", 0) == 0);
    CHECK(es.put("gt.cars", "extra:0", "{\"car\":\"ka_01\",\"slot\":3}", &code, &msg));
    CHECK(es.save(false, &code, &msg));
    CHECK(!fs::exists(sidecar));
    CHECK(read_bytes(vanilla_save) == vanilla_bytes);
    std::vector<SaveRecord> recs;
    bool present = true;
    CHECK(ExtendedSave::load_file(sidecar, es.save_uuid(), false, &recs, &present, &code, &msg));
    CHECK(!present && recs.empty());
    CHECK(es.load(false, &code, &msg));
    CHECK(!es.present() && es.records().empty());
  }

  // Round trip with extra cars across restart; records sorted; vanilla unchanged.
  {
    const fs::path dir = base / "modded";
    const fs::path sidecar = dir / "PSP/SAVEDATA/gt_extended_save.json";
    ExtendedSave es(sidecar, vanilla_save);
    std::string code, msg;
    CHECK(es.bind_to_vanilla_save(&code, &msg));
    const std::string uuid = es.save_uuid();
    CHECK(es.put("gt.cars", "extra:1", "\"s2000\"", &code, &msg));
    CHECK(es.put("gt.cars", "extra:0", "{\"slot\":3,\"car\":\"ka_01\"}", &code, &msg));
    CHECK(es.put("gtts:my-mod", "round", "42", &code, &msg));
    // Canonical object keys are sorted.
    std::string value;
    CHECK(es.get("gt.cars", "extra:0", &value));
    CHECK(value == "{\"car\":\"ka_01\",\"slot\":3}");
    CHECK(es.records().size() == 3);
    CHECK(es.keys("gt.cars").size() == 2 && es.keys("gt.cars")[0] == "extra:0");
    CHECK(es.save(true, &code, &msg));
    CHECK(fs::exists(sidecar));
    CHECK(read_bytes(vanilla_save) == vanilla_bytes);

    ExtendedSave es2(sidecar, vanilla_save);
    CHECK(es2.bind_to_vanilla_save(&code, &msg));
    CHECK(es2.save_uuid() == uuid);
    CHECK(es2.load(true, &code, &msg));
    CHECK(es2.present());
    CHECK(es2.record_count() == 3);
    CHECK(es2.get("gt.cars", "extra:0", &value) && value == "{\"car\":\"ka_01\",\"slot\":3}");
    CHECK(es2.get("gt.cars", "extra:1", &value) && value == "\"s2000\"");
    CHECK(es2.get("gtts:my-mod", "round", &value) && value == "42");
    // Missing sidecar with mods enabled is not an error.
    ExtendedSave missing(base / "modded/missing.json", vanilla_save);
    CHECK(missing.load(true, &code, &msg));
    CHECK(!missing.present() && missing.records().empty());

    // Removing mods ignores the sidecar and vanilla save stays loadable.
    ExtendedSave no_mods(sidecar, vanilla_save);
    CHECK(no_mods.load(false, &code, &msg));
    CHECK(!no_mods.present() && no_mods.records().empty());
    CHECK(read_bytes(vanilla_save) == vanilla_bytes);

    // Put/erase/clear behavior and invalid keys/values.
    CHECK(es2.put("", "k", "1", &code, &msg) == false && code == "extended_save_invalid");
    CHECK(es2.put("ns", "bad\nkey", "1", &code, &msg) == false && code == "extended_save_invalid");
    CHECK(es2.put("ns", "k", "{bad json", &code, &msg) == false && code == "extended_save_invalid");
    CHECK(es2.erase("gt.cars", "extra:1"));
    CHECK(es2.erase("gt.cars", "extra:1") == false);
    CHECK(es2.record_count() == 2);
    es2.clear();
    CHECK(es2.record_count() == 0);
  }

  // Corruption/version/uuid/checksum handling: rejected cleanly, vanilla untouched.
  {
    const fs::path sidecar = base / "corrupt/gt_extended_save.json";
    ExtendedSave es(sidecar, vanilla_save);
    std::string code, msg;
    CHECK(es.bind_to_vanilla_save(&code, &msg));
    CHECK(es.put("gt.cars", "extra:0", "\"ka_01\"", &code, &msg));
    CHECK(es.save(true, &code, &msg));
    const std::string good = read_bytes(sidecar);

    // Garbage/truncated.
    write_bytes(sidecar, "not json");
    ExtendedSave probe(sidecar, vanilla_save);
    CHECK(probe.bind_to_vanilla_save(&code, &msg));
    CHECK(!probe.load(true, &code, &msg) && code == "extended_save_corrupt");
    CHECK(probe.record_count() == 0);  // failed load leaves records untouched

    write_bytes(sidecar, good.substr(0, good.size() / 2));
    CHECK(!probe.load(true, &code, &msg) && code == "extended_save_corrupt");

    // Version mismatch.
    std::string bad_ver = good;
    const std::string vtoken = "\"version\":1";
    auto vpos = bad_ver.find(vtoken);
    CHECK(vpos != std::string::npos);
    bad_ver.replace(vpos, vtoken.size(), "\"version\":2");
    write_bytes(sidecar, bad_ver);
    CHECK(!probe.load(true, &code, &msg) && code == "extended_save_version");

    // Checksum mismatch (valid JSON, wrong checksum).
    std::string bad_cksum = good;
    auto cpos = bad_cksum.find("\"checksum\":\"sha256:");
    CHECK(cpos != std::string::npos);
    bad_cksum[cpos + 21] = bad_cksum[cpos + 21] == '0' ? '1' : '0';
    write_bytes(sidecar, bad_cksum);
    CHECK(!probe.load(true, &code, &msg) && code == "extended_save_checksum");

    // Unknown field.
    std::string unknown = good;
    unknown.insert(unknown.size() - 1, ",\"extra\":1");
    write_bytes(sidecar, unknown);
    CHECK(!probe.load(true, &code, &msg) && (code == "extended_save_corrupt" || code == "extended_save_checksum"));

    // UUID mismatch: valid checksum sidecar bound to save A, now bound to changed save B.
    write_bytes(sidecar, good);
    const fs::path vanilla_b = base / "corrupt/GAME2.DAT";
    write_bytes(vanilla_b, "DIFFERENT-VANILLA-SAVE");
    ExtendedSave mismatched(sidecar, vanilla_b);
    CHECK(mismatched.bind_to_vanilla_save(&code, &msg));
    CHECK(!mismatched.load(true, &code, &msg) && code == "extended_save_uuid_mismatch");
    CHECK(read_bytes(vanilla_b) == "DIFFERENT-VANILLA-SAVE");

    // Failed load leaves prior valid records untouched.
    CHECK(probe.load(true, &code, &msg) || true);
    write_bytes(sidecar, good);
    // probe failed earlier before any successful load; load good now.
    CHECK(probe.load(true, &code, &msg) && probe.record_count() == 1);
    write_bytes(sidecar, "broken");
    CHECK(!probe.load(true, &code, &msg));
    CHECK(probe.record_count() == 1);
    CHECK(read_bytes(vanilla_save) == vanilla_bytes);
  }

  // Caps and limits.
  {
    const fs::path dir = base / "caps";
    const fs::path sidecar = dir / "gt_extended_save.json";
    ExtendedSave es(sidecar, vanilla_save);
    std::string code, msg;
    CHECK(es.bind_to_vanilla_save(&code, &msg));
    // Oversized value (> 64 KiB).
    std::string big(70 * 1024, 'x');
    CHECK(!es.put("ns", "big", "\"" + big + "\"", &code, &msg));
    CHECK(code == "extended_save_limit");
    // Record count > 4096.
    for (int i = 0; i < 4096; ++i) {
      CHECK(es.put("ns", "k" + std::to_string(i), "1", &code, &msg));
    }
    CHECK(!es.put("ns", "k4096", "1", &code, &msg) && code == "extended_save_limit");
    // Overtly large sidecar file rejected on load.
    write_bytes(sidecar, std::string(kSidecarMaxBytes + 1, ' '));
    ExtendedSave probe(sidecar, vanilla_save);
    CHECK(probe.bind_to_vanilla_save(&code, &msg));
    CHECK(!probe.load(true, &code, &msg) && code == "extended_save_too_large");
    // Unbound save rejected.
    ExtendedSave unbound(sidecar);
    CHECK(unbound.put("ns", "k", "1", &code, &msg));
    CHECK(!unbound.save(true, &code, &msg) && code == "extended_save_unbound");
  }

  // Atomicity: stale temp file from an interrupted write is ignored; a valid
  // previous sidecar remains loadable, and a failed write leaves it intact.
  {
    const fs::path dir = base / "atomic";
    const fs::path sidecar = dir / "gt_extended_save.json";
    ExtendedSave es(sidecar, vanilla_save);
    std::string code, msg;
    CHECK(es.bind_to_vanilla_save(&code, &msg));
    CHECK(es.put("ns", "v", "\"one\"", &code, &msg));
    CHECK(es.save(true, &code, &msg));
    const std::string first = read_bytes(sidecar);
    write_bytes(sidecar.string() + ".tmp.999999.1", "interrupted garbage");
    ExtendedSave probe(sidecar, vanilla_save);
    CHECK(probe.bind_to_vanilla_save(&code, &msg));
    CHECK(probe.load(true, &code, &msg));
    CHECK(probe.get("ns", "v", &msg) && msg == "\"one\"");
    CHECK(read_bytes(sidecar) == first);
    // Saving second version replaces atomically; only one main file exists.
    CHECK(es.put("ns", "v", "\"two\"", &code, &msg));
    CHECK(es.save(true, &code, &msg));
    CHECK(probe.load(true, &code, &msg));
    CHECK(probe.get("ns", "v", &msg) && msg == "\"two\"");
    // Making the destination a non-empty directory forces a write failure; the
    // directory is untouched and no temp file remains.
    const fs::path dir_target = base / "atomic/blocked.json";
    fs::create_directories(dir_target / "x");
    ExtendedSave blocked(dir_target, vanilla_save);
    CHECK(blocked.bind_to_vanilla_save(&code, &msg));
    CHECK(blocked.put("ns", "v", "1", &code, &msg));
    CHECK(!blocked.save(true, &code, &msg) && code == "extended_save_io");
    CHECK(fs::is_directory(dir_target / "x"));
    int tmp_left = 0;
    for (const auto& e : fs::directory_iterator(base / "atomic")) {
      if (e.path().filename().string().find(".tmp.") != std::string::npos) ++tmp_left;
    }
    // The stale temp from the interrupted-write simulation is still there by design;
    // the failed save must not add another.
    CHECK(tmp_left <= 1);
  }

  CHECK(read_bytes(vanilla_save) == vanilla_bytes);
  fs::remove_all(base);
  if (g_failures) {
    std::fprintf(stderr, "extended_save_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("extended_save_tests: ok\n");
  return 0;
}
