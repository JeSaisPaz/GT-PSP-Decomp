// gtts:save's file and the save copies: the program killed before every step of writing, damaged and newer
// files, another career, the size limit, removed mods.
#include <sys/wait.h>
#include <unistd.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <string>

#include "mod/save_store.hpp"
#include "vfs/whole_file.hpp"

namespace fs = std::filesystem;
using gt::save::SaveStore;

static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

static void put(const fs::path& p, const std::string& data) {
  fs::create_directories(p.parent_path());
  std::ofstream(p, std::ios::binary | std::ios::trunc) << data;
}
static std::string read(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
static std::string value(SaveStore& s, const std::string& mod, const std::string& key) {
  const std::string* v = s.get(mod, key);
  return v ? *v : "(none)";
}

static int g_left = 0;
static void die_at_zero() {
  if (g_left-- == 0) ::_exit(9);
}

// Runs `op` in a child that dies before disk step `step`; true when it got to its end.
static bool survives(int step, const std::function<void()>& op) {
  const pid_t child = ::fork();
  if (child == 0) {
    g_left = step;
    gt::vfs::g_save_step_hook = die_at_zero;
    op();
    ::_exit(0);
  }
  int status = 0;
  ::waitpid(child, &status, 0);
  return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

int main() {
  const fs::path dir = fs::temp_directory_path() / ("gt-save-store-" + std::to_string(::getpid()));
  fs::remove_all(dir);
  const fs::path file = dir / "gtts_save.dat", game = dir / "UCES01245-GAMEDAT";

  SaveStore s;
  CHECK(s.open(dir));
  CHECK(s.set("a", "name", "\"x\"") && s.set("b", "n", "1"));
  CHECK(!fs::exists(file));  // nothing before the game saves or ends
  CHECK(s.flush());
  CHECK(s.open(dir) && value(s, "a", "name") == "\"x\"" && value(s, "b", "n") == "1");
  CHECK(s.keys("a") == std::vector<std::string>{"name"});

  // The program killed before every step of a write: the old file or the new one, never anything else.
  const std::string old_file = read(file);
  CHECK(s.set("a", "name", "\"" + std::string(100000, 'y') + "\""));
  CHECK(s.flush());
  const std::string new_file = read(file);
  CHECK(old_file != new_file);
  int steps = 0;
  for (;; ++steps) {
    put(file, old_file);
    const bool done = survives(steps, [&] {
      SaveStore w;
      w.open(dir);
      w.set("a", "name", "\"" + std::string(100000, 'y') + "\"");
      w.flush();
    });
    CHECK(read(file) == old_file || read(file) == new_file);
    SaveStore after;
    CHECK(after.open(dir) && after.note.empty());
    CHECK(value(after, "b", "n") == "1");
    CHECK(!fs::exists(fs::path(file) += ".tmp"));
    if (done) break;
  }
  CHECK(steps >= 5 && read(file) == new_file);

  // Full: the value is refused and the old one stays.
  CHECK(s.open(dir));
  const std::string big = "\"" + std::string(1u << 20, 'z') + "\"";
  int stored = 0;
  while (stored < 10 && s.set("c", "k" + std::to_string(stored), big)) ++stored;
  CHECK(stored == 3);
  CHECK(!s.set("c", "k0", "\"" + std::string(4u << 20, 'z') + "\"") && value(s, "c", "k0") == big);
  CHECK(s.flush() && fs::file_size(file) <= gt::save::kStoreMaxBytes);
  CHECK(s.open(dir) && value(s, "c", "k2") == big);
  CHECK(s.erase("c", "k0") && s.erase("c", "k1") && s.erase("c", "k2") && !s.erase("c", "k2"));
  CHECK(s.set("c", "k", big) && s.erase("c", "k") && s.flush());

  // A mod that is away: its records stay through another mod's writes.
  CHECK(s.set("b", "n", "2") && s.flush() && s.open(dir) && value(s, "a", "name") != "(none)");

  // Damaged: kept beside, never deleted, twice without overwriting.
  for (const char* aside : {"gtts_save.dat.damaged", "gtts_save.dat.damaged-2"}) {
    std::string bytes = read(file);
    if (bytes.empty()) bytes = "junk";
    else bytes.back() ^= 1;
    put(file, bytes);
    CHECK(s.open(dir) && !s.note.empty() && s.keys("a").empty());
    CHECK(read(dir / aside) == bytes && !fs::exists(file));
    CHECK(s.set("a", "name", "1") && s.flush());
  }

  // A newer version's file is left exactly as it is.
  put(file, "gtts-save 2 00000000 0\nanything\n");
  CHECK(!s.open(dir) && !s.usable() && s.flush());
  CHECK(read(file) == "gtts-save 2 00000000 0\nanything\n");

  // A career's data is set aside when the preset's career is gone; data from before the first save stays.
  fs::remove(file);
  CHECK(s.open(dir) && s.set("a", "name", "1") && s.flush());
  CHECK(s.open(dir) && value(s, "a", "name") == "1");  // no career yet, nothing set aside
  put(game / "GAME.DAT", "career one");
  put(game / "PARAM.SFO", "sfo");
  CHECK(s.set("a", "name", "2") && s.flush());
  CHECK(s.open(dir) && value(s, "a", "name") == "2");
  put(game / "GAME.DAT", "another save copied in");
  CHECK(s.open(dir) && value(s, "a", "name") == "2");  // it belongs to the preset
  fs::rename(game, dir / "elsewhere");
  CHECK(s.open(dir) && value(s, "a", "name") == "(none)");
  CHECK(fs::exists(dir / "gtts_save.dat.previous-career"));
  fs::rename(dir / "elsewhere", game);

  // The career's records (championships) are always those of the career on the disk.
  const std::string cup(gt::save::kCareer);
  const auto save_career = [&](SaveStore& w, const std::string& bytes) {  // as hle/savedata.cpp does
    w.career_saving(bytes);
    w.career_saved(gt::vfs::write_whole(game / "GAME.DAT", bytes));
    w.flush();
  };
  fs::remove(file);
  put(game / "GAME.DAT", "no cup");
  CHECK(s.open(dir) && s.set(cup, "m/cup", "1") && s.set("a", "name", "3"));
  CHECK(s.flush() && s.open(dir) && value(s, cup, "m/cup") == "(none)" && value(s, "a", "name") == "3");  // left without a save
  CHECK(s.set(cup, "m/cup", "1"));
  save_career(s, "one round");
  CHECK(s.open(dir) && value(s, cup, "m/cup") == "1");
  CHECK(s.set(cup, "m/cup", "2") && s.set("a", "name", "4") && s.flush());
  CHECK(s.open(dir) && value(s, cup, "m/cup") == "1" && value(s, "a", "name") == "4");
  CHECK(s.set(cup, "m/cup", "3") && s.set(cup, "m/new", "1"));
  s.career_loaded();  // the player loads his save: what was not saved is gone
  CHECK(value(s, cup, "m/cup") == "1" && value(s, cup, "m/new") == "(none)");
  save_career(s, "no change in the cup");
  save_career(s, "one round");
  const std::string before = read(file);
  for (const char* to : {"\"paid\"", ""}) {  // from 1 to paid, from 1 to none
    int old_one = 0, new_one = 0;
    for (steps = 0;; ++steps) {
      put(file, before);
      put(game / "GAME.DAT", "one round");
      const bool done = survives(steps, [&] {
        SaveStore w;
        w.open(dir);
        if (*to) w.set(cup, "m/cup", to);
        else w.erase(cup, "m/cup");
        save_career(w, "the prize is in");
      });
      SaveStore after;
      CHECK(after.open(dir) && after.note.empty());
      const std::string career = read(game / "GAME.DAT");
      CHECK(career == "one round" || career == "the prize is in");
      CHECK(value(after, cup, "m/cup") == (career == "one round" ? "1" : *to ? to : "(none)"));
      ++(career == "one round" ? old_one : new_one);
      if (done) break;
    }
    CHECK(old_one >= 10 && new_one >= 5);
  }
  // Killed between the two files, then the career is another one: the newer records, so nothing is paid twice.
  put(file, before);
  put(game / "GAME.DAT", "one round");
  survives(8, [&] {
    SaveStore w;
    w.open(dir);
    w.set(cup, "m/cup", "\"paid\"");
    save_career(w, "the prize is in");
  });
  put(game / "GAME.DAT", "saved by an older version");
  CHECK(s.open(dir) && value(s, cup, "m/cup") == "\"paid\"");
  save_career(s, "one round");
  CHECK(!s.set(cup, "m/big", "\"" + std::string(gt::save::kCareerMaxBytes, 'x') + "\"") && s.keys(cup).size() == 1);

  // Save copies: once per session, the last three kept, whole whenever the program stops.
  const fs::path copies = dir / "gt_backup";
  auto copy = [&](int n) { return read(copies / std::to_string(n) / "UCES01245-GAMEDAT" / "GAME.DAT"); };
  for (int session = 1; session <= 5; ++session) {
    put(game / "GAME.DAT", "save " + std::to_string(session));
    SaveStore w;
    w.open(dir);
    CHECK(w.backup_career());
    put(game / "GAME.DAT", "changed");
    CHECK(w.backup_career());  // once per session
  }
  CHECK(copy(1) == "save 5" && copy(2) == "save 4" && copy(3) == "save 3");
  CHECK(!fs::exists(copies / "4") && !fs::exists(copies / "new"));
  CHECK(read(copies / "1" / "UCES01245-GAMEDAT" / "PARAM.SFO") == "sfo");
  put(game / "GAME.DAT", "save 5");
  SaveStore same;
  same.open(dir);
  CHECK(same.backup_career() && copy(2) == "save 4");  // the same save again pushes nothing out

  // A copy put back by hand brings the championships of its time, or none when there were none.
  {
    fs::remove(file);
    fs::rename(copies, dir / "aside");
    put(game / "GAME.DAT", "before the cup");
    for (const char* round : {"1", "2"}) {
      SaveStore w;
      CHECK(w.open(dir) && w.backup_career() && w.set(cup, "m/cup", round));
      save_career(w, std::string("round ") + round);
      save_career(w, std::string("later ") + round);
    }
    SaveStore w;
    CHECK(w.open(dir) && value(w, cup, "m/cup") == "2");
    fs::copy_file(copies / "1/UCES01245-GAMEDAT/GAME.DAT", game / "GAME.DAT", fs::copy_options::overwrite_existing);
    CHECK(read(game / "GAME.DAT") == "later 1" && w.open(dir) && value(w, cup, "m/cup") == "1");
    fs::copy_file(copies / "2/UCES01245-GAMEDAT/GAME.DAT", game / "GAME.DAT", fs::copy_options::overwrite_existing);
    CHECK(read(game / "GAME.DAT") == "before the cup" && w.open(dir) && value(w, cup, "m/cup") == "(none)");
    fs::remove_all(copies);
    fs::rename(dir / "aside", copies);
  }

  put(game / "GAME.DAT", "save 6");
  fs::copy(copies, dir / "kept", fs::copy_options::recursive);
  for (steps = 0;; ++steps) {
    fs::remove_all(copies);
    fs::copy(dir / "kept", copies, fs::copy_options::recursive);
    const bool done = survives(steps, [&] {
      SaveStore w;
      w.open(dir);
      w.backup_career();
    });
    CHECK(read(game / "GAME.DAT") == "save 6");
    for (int n = 1; n <= 3; ++n) {
      const std::string c = copy(n);
      CHECK(c.empty() || c == "save 3" || c == "save 4" || c == "save 5" || c == "save 6");
    }
    CHECK(!copy(1).empty() || !copy(2).empty());
    SaveStore next;
    next.open(dir);
    CHECK(next.backup_career() && copy(1) == "save 6");
    if (done) break;
  }
  CHECK(steps >= 8);

  // Never in the way: a copy that cannot be made reports it and changes nothing.
  fs::remove_all(copies);
  put(copies, "a file where the folder should be");
  SaveStore blocked;
  blocked.open(dir);
  CHECK(!blocked.backup_career() && !blocked.note.empty() && read(game / "GAME.DAT") == "save 6");

  fs::remove_all(dir);
  if (g_failures) return std::fprintf(stderr, "save_store_tests: %d failure(s)\n", g_failures), 1;
  std::printf("save_store_tests: ok (%d backup steps)\n", steps);
  return 0;
}
