// A mod's own record boards (runtime/mod/track_records.cpp): the game's 90 places stay the game's.
// Boards are keyed by the track's outside name ("<mod>:<track>", reverse "<mod>:r_<track>") and
// belong to a road_key: a changed road sets the old board aside, a changed picture keeps it.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>

namespace gt::mod {

inline constexpr std::size_t kTaBoardBytes = 0xF0;  // 10 RankImpl entries of 0x18
inline constexpr std::size_t kDaBoardBytes = 0x1E0;  // table[10] then table_endless[10]
inline constexpr std::size_t kSrBoardBytes = 0x0C;   // rank, point, experience_point
inline constexpr std::size_t kRecordBytes = 0x10488;
inline constexpr std::size_t kTaOffset = 0x0;
inline constexpr std::size_t kDaOffset = 0x5460;
inline constexpr std::size_t kSrOffset = 0x10050;

enum class BoardKind { TA = 0, DA = 1, SR = 2 };

inline constexpr std::size_t board_size(BoardKind kind) {
  return kind == BoardKind::TA ? kTaBoardBytes : kind == BoardKind::DA ? kDaBoardBytes : kSrBoardBytes;
}

struct Board {
  std::string road_key;
  std::array<std::uint8_t, kTaBoardBytes> ta{};
  std::array<std::uint8_t, kDaBoardBytes> da{};
  std::array<std::uint8_t, kSrBoardBytes> sr{};
};

class TrackRecords {
 public:
  // Reads the records beside the save. A cut-off or damaged file falls back to the copy before it.
  bool open(const std::filesystem::path& dir);
  bool usable() const { return usable_; }
  const std::filesystem::path& dir() const { return dir_; }

  // The board of `outside` for this road: a board kept for another road is set aside, never dropped.
  Board& board(const std::string& outside, const std::string& road_key);
  Board* find(const std::string& outside);
  const Board* find(const std::string& outside) const;
  const std::map<std::string, Board>& boards() const { return boards_; }

  // Writes the file in one step, keeping the last good file as the copy before it.
  void mark_dirty() { dirty_ = true; }
  bool save();
  bool dirty() const { return dirty_; }

  std::string note;

 private:
  bool parse(const std::string& text);
  std::string text() const;

  std::filesystem::path dir_;
  std::map<std::string, Board> boards_;
  bool usable_ = false;
  bool dirty_ = false;
};

// The preset's records (opened beside the mods' store when a mod's track asks for them).
TrackRecords& track_records();

// The game's script-bound record natives (runtime/native record hooks).
struct RecordGuest {
  virtual ~RecordGuest() = default;
  virtual std::uint32_t read32(std::uint32_t addr) = 0;
  virtual void write32(std::uint32_t addr, std::uint32_t value) = 0;
  virtual void read(std::uint32_t addr, void* out, std::size_t n) = 0;
  virtual void write(std::uint32_t addr, const void* in, std::size_t n) = 0;
  virtual std::uint32_t alloc(std::uint32_t size) = 0;
  virtual std::uint64_t call_va(std::uint32_t va, std::uint64_t a0 = 0, std::uint64_t a1 = 0, std::uint64_t a2 = 0,
                                std::uint64_t a3 = 0, std::uint64_t a4 = 0, std::uint64_t a5 = 0) = 0;
  virtual std::uint64_t call_ptr(std::uint32_t ptr, std::uint64_t a0 = 0, std::uint64_t a1 = 0,
                                 std::uint64_t a2 = 0) = 0;
};

// What a mod's course row names: the outside name of that layout and its road_key.
using CourseLookup = bool (*)(void* context, std::uint32_t row, std::string& outside, std::string& road_key);

// Handles one wrapped game call (which: 0 TA get, 1 DA get, 2 SR get, 3 insert TA, 4 insert DA,
// 5 addPoint, 6 setRank, 7 addExperiencePoint, 8 update). The game's own courses pass straight through.
void record_hook(std::uint32_t which, std::uint32_t object, std::uint32_t self, std::int32_t argc, std::uint32_t argv,
                 std::uint32_t fake_fn, std::uint32_t fake_value, RecordGuest& guest, CourseLookup lookup,
                 void* lookup_context);

}  // namespace gt::mod
