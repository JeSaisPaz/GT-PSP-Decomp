// The mod tracks' own boards: persistence, road changes, cut-off files, and the game's 90 rows untouched.
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include <unistd.h>

#include "mod/track_records.hpp"

namespace fs = std::filesystem;
using gt::mod::Board;
using gt::mod::BoardKind;
using gt::mod::TrackRecords;

static int g_failures = 0;
#define CHECK(cond)                                                         \
  do {                                                                      \
    if (!(cond)) {                                                          \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                                         \
    }                                                                       \
  } while (0)

static std::string read(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}
static void put(const fs::path& p, const std::string& s) {
  fs::create_directories(p.parent_path());
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f << s;
}

// The few functions of the game the hooks call, over memory of its own.
struct FakeGame final : gt::mod::RecordGuest {
  static constexpr std::uint32_t kFakeFn = 0x7777u, kAskedFn = 0x8888u;
  std::vector<std::uint8_t> memory = std::vector<std::uint8_t>(1u << 20);
  std::uint32_t used = 16, asked_row = 0, argument = 0, fake_value = 0;

  FakeGame() {
    fake_value = alloc(8);
    const std::uint32_t vtable = alloc(0x60), object = alloc(4);
    write32(vtable + 0x50, kAskedFn);
    write32(object, vtable);
    write32(argument = alloc(4), object);
  }
  std::uint32_t read32(std::uint32_t at) override { std::uint32_t v; read(at, &v, 4); return v; }
  void write32(std::uint32_t at, std::uint32_t v) override { write(at, &v, 4); }
  void read(std::uint32_t at, void* out, std::size_t n) override { std::memcpy(out, &memory.at(at + n - 1) - (n - 1), n); }
  void write(std::uint32_t at, const void* in, std::size_t n) override { std::memcpy(&memory.at(at + n - 1) - (n - 1), in, n); }
  std::uint32_t alloc(std::uint32_t n) override { const auto at = used; used += (n + 7) & ~7u; return at; }
  std::uint32_t window(std::uint32_t data) {
    const std::uint32_t slot = alloc(8), holder = alloc(0x20);
    write32(holder + 0x1c, data);
    write32(slot, holder);
    return slot;
  }
  std::uint32_t new_record() { return window(alloc(gt::mod::kRecordBytes)); }
  std::uint32_t data_of(std::uint32_t slot) { return read32(read32(slot) + 0x1c); }
  std::vector<std::uint8_t> bytes(std::uint32_t at, std::size_t n) {
    std::vector<std::uint8_t> out(n);
    read(at, out.data(), n);
    return out;
  }
  std::uint64_t call_ptr(std::uint32_t fn, std::uint64_t, std::uint64_t, std::uint64_t) override {
    std::uint64_t value = 0;
    if (fn == kAskedFn) return std::uint64_t{0x22} << 32 | asked_row;
    read(fake_value, &value, 8);
    return value;
  }
  std::uint64_t call_va(std::uint32_t va, std::uint64_t a0, std::uint64_t a1, std::uint64_t, std::uint64_t a3, std::uint64_t,
                        std::uint64_t) override {
    const auto out = static_cast<std::uint32_t>(a0), self = static_cast<std::uint32_t>(a1);
    const auto get = [&](std::size_t offset, std::size_t size) {
      const std::uint32_t object = read32(static_cast<std::uint32_t>(a3));
      const auto place = static_cast<std::uint32_t>(call_ptr(read32(read32(object) + 0x50), object, 0, 0));
      if (place < 90) write32(out, read32(window(data_of(self) + static_cast<std::uint32_t>(offset + place * size))));
    };
    switch (va) {
      case 0x12c204: return a0 < 90 ? a0 : 0xffffffffu;
      case 0x1efc: write32(out, read32(new_record())); break;
      case 0x253854: write32(out, read32(self)); break;
      case 0x2fa0: get(gt::mod::kTaOffset, gt::mod::kTaBoardBytes); break;
      case 0x314c: get(gt::mod::kDaOffset, gt::mod::kDaBoardBytes); break;
      case 0x202c: get(gt::mod::kSrOffset, gt::mod::kSrBoardBytes); break;
      case 0x2c44: case 0x28b0: case 0x2730: write32(data_of(self), 0x55555555u); break;
      default: break;
    }
    return 0;
  }
};

bool track_of_row(void*, std::uint32_t row, std::string& outside, std::string& road_key) {
  outside = "mod:" + std::to_string(row);
  road_key = "road";
  return row >= 200;
}

int main() {
  const fs::path dir = fs::temp_directory_path() / ("gt-track-records-" + std::to_string(::getpid()));
  fs::remove_all(dir);
  const std::string road_a(64, 'a'), road_b(64, 'b');

  // A time survives removing and returning the mod: same outside name and road, different session.
  {
    TrackRecords r;
    CHECK(r.open(dir) && r.usable());
    Board& b = r.board("live-track:ring", road_a);
    const std::uint32_t no_time = 0x481907ffu;
    CHECK(b.road_key == road_a && std::all_of(b.ta.begin(), b.ta.begin() + 8, [](auto c) { return c == 0xff; }));
    CHECK(std::equal(b.ta.begin() + 8, b.ta.begin() + 12, reinterpret_cast<const std::uint8_t*>(&no_time)));
    CHECK(b.sr[0] == 4 && b.sr[4] == 0 && b.sr[8] == 0);
    b.ta[0] = 0x2a;
    b.ta[0x17] = 0x77;
    b.da[0xf0] = 0x51;
    b.sr[8] = 0x13;
    r.mark_dirty();
    CHECK(r.save());
  }
  {
    TrackRecords r;
    CHECK(r.open(dir) && r.usable());
    // The mod was not there; it is back now.
    CHECK(r.find("live-track:ring") != nullptr);
    Board& b = r.board("live-track:ring", road_a);
    CHECK(b.ta[0] == 0x2a && b.ta[0x17] == 0x77 && b.da[0xf0] == 0x51 && b.sr[8] == 0x13);
  }

  // Two tracks do not mix.
  {
    TrackRecords r;
    CHECK(r.open(dir));
    Board& b = r.board("mod-a:hills", road_a);
    CHECK(b.ta[8] == 0xff && b.ta[0] == 0xff);  // the empty board's NO_TIME/car sentinel
    b.ta[3] = 9;
    r.mark_dirty();
    CHECK(r.board("live-track:ring", road_a).ta[3] != 9);
    CHECK(r.save());
  }

  // A changed road starts a new board and sets the old one aside; a changed picture does not.
  {
    TrackRecords r;
    CHECK(r.open(dir));
    Board& b = r.board("live-track:ring", road_b);
    CHECK(b.road_key == road_b && b.ta[0] == 0xff && b.ta[0x17] == 0);  // a new board, empty
    CHECK(r.find("live-track:ring.old") != nullptr);
    CHECK(r.find("live-track:ring.old")->road_key == road_a && r.find("live-track:ring.old")->ta[0] == 0x2a);
    b.ta[1] = 0x10;
    r.mark_dirty();
    // Same road, a new picture: the board stays.
    Board& again = r.board("live-track:ring", road_b);
    CHECK(again.ta[1] == 0x10);
    CHECK(r.save());
  }
  {
    TrackRecords r;
    CHECK(r.open(dir));
    CHECK(r.find("live-track:ring")->ta[1] == 0x10);
    CHECK(r.find("live-track:ring.old")->road_key == road_a && r.find("live-track:ring.old")->ta[0] == 0x2a);
  }

  // A record file cut off in the middle falls back to the copy before it.
  {
    TrackRecords r;
    CHECK(r.open(dir));
    r.board("live-track:ring", road_b).ta[2] = 0x22;
    r.mark_dirty();
    CHECK(r.save());  // previous now holds ta[2] == 0
    const fs::path main = dir / "gtts_track_records.dat";
    std::string cut = read(main);
    cut.resize(cut.size() / 2);
    put(main, cut);
    TrackRecords back;
    CHECK(back.open(dir) && back.usable());
    CHECK(!back.note.empty());
    CHECK(back.find("live-track:ring") != nullptr && back.find("live-track:ring")->ta[1] == 0x10 &&
          back.find("live-track:ring")->ta[2] == 0xff);
    CHECK(back.find("live-track:ring.old")->ta[0] == 0x2a);
  }

  // The game's natives: a mod track's board is served and kept apart, the game's own record stays byte for byte.
  {
    const fs::path hooked = dir / "hooked";
    fs::create_directories(hooked);
    auto& store = gt::mod::track_records();
    CHECK(store.open(hooked));
    FakeGame game;
    const std::uint32_t player = game.new_record();
    const auto record = [&] { return game.bytes(game.data_of(player), gt::mod::kRecordBytes); };
    const auto call = [&](std::uint32_t which, std::uint32_t self, std::uint32_t row) {
      const std::uint32_t out = game.alloc(8);
      game.asked_row = row;
      gt::mod::record_hook(which, out, self, 1, game.argument, FakeGame::kFakeFn, game.fake_value, game, &track_of_row,
                           nullptr);
      return out;
    };
    const std::uint32_t own = call(0, player, 5);
    CHECK(game.data_of(own) == game.data_of(player) + 5 * gt::mod::kTaBoardBytes);
    const auto before = record();

    const std::uint32_t first = call(0, player, 200), second = call(0, player, 201), drift = call(1, player, 200);
    const std::uint32_t level = call(2, player, 200);
    call(3, first, 0);
    call(4, drift, 0);
    call(8, level, 0);
    CHECK(record() == before);
    CHECK(store.find("mod:200")->ta[0] == 0x55 && store.find("mod:200")->da[0] == 0x55 && store.find("mod:200")->sr[0] == 0x55);
    CHECK(store.find("mod:201")->ta[0] != 0x55);
    CHECK(game.read32(game.data_of(call(0, player, 200))) == 0x55555555u);
    CHECK(game.read32(game.data_of(second)) != 0x55555555u);

    // More tracks than one record has places for.
    for (std::uint32_t row = 202; row < 330; ++row) call(0, player, row);
    call(3, call(0, player, 329), 0);
    CHECK(store.find("mod:329")->ta[0] == 0x55 && store.find("mod:239")->ta[0] != 0x55);
    CHECK(record() == before);

    call(3, own, 0);  // the game's own course still goes into the game's own record
    CHECK(record() != before && store.boards().size() == 130);
    TrackRecords again;
    CHECK(again.open(hooked) && again.find("mod:200")->ta[0] == 0x55);
  }

  // Untrusted records file: garbage is refused and the game is not stopped.
  {
    const fs::path bad = dir / "bad";
    fs::create_directories(bad);
    put(bad / "gtts_track_records.dat", std::string(100000, 'x'));
    TrackRecords r;
    CHECK(r.open(bad));
    CHECK(r.boards().empty());
    CHECK(r.board("mod-a:hills", road_a).ta[0] == 0xff);
    r.mark_dirty();
    CHECK(r.save() && read(bad / "gtts_track_records.dat").starts_with("gt-track-records 1 "));
  }

  fs::remove_all(dir);
  if (g_failures != 0) return 1;
  std::puts("track_records: ok");
  return 0;
}
