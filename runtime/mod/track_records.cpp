#include "mod/track_records.hpp"

#include "mod/save_store.hpp"
#include "vfs/whole_file.hpp"

#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <array>
#include <cstring>
#include <memory>
#include <system_error>
#include <vector>

namespace gt::mod {
namespace {

namespace fs = std::filesystem;
constexpr const char* kFile = "gtts_track_records.dat";
constexpr const char* kPrevious = "gtts_track_records.dat.previous";
constexpr const char* kMagic = "gt-track-records 1 ";
constexpr std::size_t kHeaderMax = 64;
constexpr std::size_t kMaxFile = 16u * 1024u * 1024u;
constexpr std::size_t kMaxKey = 256;
constexpr std::size_t kMaxBoards = 4096;

bool valid_text(std::string_view s, std::size_t most) {
  if (s.empty() || s.size() > most) return false;
  return std::none_of(s.begin(), s.end(), [](unsigned char c) { return c < 0x20 || c == 0x7f; });
}

bool read_file(const fs::path& path, std::size_t most, std::string& out) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return false;
  out.clear();
  char buf[65536];
  while (out.size() <= most && in.read(buf, sizeof buf)) out.append(buf, static_cast<std::size_t>(in.gcount()));
  out.append(buf, static_cast<std::size_t>(in.gcount()));
  return in.eof() && out.size() <= most;
}

void put_hex(std::string& out, const std::uint8_t* bytes, std::size_t size) {
  static constexpr char kDigits[] = "0123456789abcdef";
  for (std::size_t i = 0; i < size; ++i) {
    out += kDigits[bytes[i] >> 4];
    out += kDigits[bytes[i] & 15];
  }
}

bool take_hex(std::string_view text, std::uint8_t* bytes, std::size_t size) {
  if (text.size() != size * 2) return false;
  const auto nibble = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
  };
  for (std::size_t i = 0; i < size; ++i) {
    const int hi = nibble(text[i * 2]), lo = nibble(text[i * 2 + 1]);
    if (hi < 0 || lo < 0) return false;
    bytes[i] = static_cast<std::uint8_t>((hi << 4) | lo);
  }
  return true;
}

}  // namespace

TrackRecords& track_records() {
  static TrackRecords records;
  return records;
}

// A board as the game's InitializeGameRecord (0x1d9c) leaves it: no car, no time, rank D for skill.
void fresh_board(Board& board) {
  const auto empty_entry = [](std::uint8_t* e) {
    for (int i = 0; i < 8; ++i) e[i] = 0xff;  // no car (NO_CODE64)
    const std::uint32_t no_time = 0x481907ffu;
    std::memcpy(e + 8, &no_time, 4);
    for (int i = 12; i < 16; ++i) e[i] = 0xff;
    for (int i = 16; i < 24; ++i) e[i] = 0;
  };
  for (std::size_t at = 0; at < kTaBoardBytes; at += 0x18) empty_entry(board.ta.data() + at);
  for (std::size_t at = 0; at < kDaBoardBytes; at += 0x18) empty_entry(board.da.data() + at);
  const std::uint32_t rank = 4, zero = 0;
  std::memcpy(board.sr.data(), &rank, 4);
  std::memcpy(board.sr.data() + 4, &zero, 4);
  std::memcpy(board.sr.data() + 8, &zero, 4);
}

bool TrackRecords::parse(const std::string& data) {
  const std::size_t line_end = data.find('\n');
  if (line_end == std::string::npos || line_end > kHeaderMax || !data.starts_with(kMagic)) return false;
  unsigned crc = 0;
  if (std::sscanf(data.c_str() + std::char_traits<char>::length(kMagic), "%x", &crc) != 1) return false;
  const std::string_view body(data.data() + line_end + 1, data.size() - line_end - 1);
  if (crc32(0, reinterpret_cast<const Bytef*>(body.data()), static_cast<uInt>(body.size())) != crc) return false;
  std::map<std::string, Board> parsed;
  std::size_t at = 0;
  while (at < body.size()) {
    const std::size_t end = body.find('\n', at);
    if (end == std::string_view::npos) return false;
    const std::string_view line = body.substr(at, end - at);
    at = end + 1;
    const std::size_t t1 = line.find('\t');
    if (t1 == std::string_view::npos) return false;
    const std::size_t t2 = line.find('\t', t1 + 1);
    if (t2 == std::string_view::npos) return false;
    const std::size_t t3 = line.find('\t', t2 + 1);
    if (t3 == std::string_view::npos) return false;
    const std::size_t t4 = line.find('\t', t3 + 1);
    if (t4 == std::string_view::npos) return false;
    const std::string_view key = line.substr(0, t1), road = line.substr(t1 + 1, t2 - t1 - 1);
    if (!valid_text(key, kMaxKey) || !valid_text(road, kMaxKey)) return false;
    if (parsed.size() >= kMaxBoards) return false;
    Board board;
    board.road_key = std::string(road);
    if (!take_hex(line.substr(t2 + 1, t3 - t2 - 1), board.ta.data(), kTaBoardBytes) ||
        !take_hex(line.substr(t3 + 1, t4 - t3 - 1), board.da.data(), kDaBoardBytes) ||
        !take_hex(line.substr(t4 + 1), board.sr.data(), kSrBoardBytes))
      return false;
    parsed[std::string(key)] = std::move(board);
  }
  boards_ = std::move(parsed);
  return true;
}

std::string TrackRecords::text() const {
  std::string body;
  for (const auto& [key, board] : boards_) {
    body += key;
    body += '\t';
    body += board.road_key;
    body += '\t';
    put_hex(body, board.ta.data(), kTaBoardBytes);
    body += '\t';
    put_hex(body, board.da.data(), kDaBoardBytes);
    body += '\t';
    put_hex(body, board.sr.data(), kSrBoardBytes);
    body += '\n';
  }
  char header[kHeaderMax];
  std::snprintf(header, sizeof header, "%s%08lx\n", kMagic,
                crc32(0, reinterpret_cast<const Bytef*>(body.data()), static_cast<uInt>(body.size())));
  return std::string(header) + body;
}

bool TrackRecords::open(const fs::path& dir) {
  dir_ = dir;
  boards_.clear();
  usable_ = false;
  dirty_ = false;
  note.clear();
  if (dir_.empty()) return false;
  std::error_code ec;
  const fs::path path = dir_ / kFile, previous = dir_ / kPrevious;
  std::string main_text, previous_text;
  const bool has_main = fs::exists(path, ec) && read_file(path, kMaxFile + 1, main_text);
  if (has_main && main_text.size() <= kMaxFile && parse(main_text)) return usable_ = true;
  if (fs::exists(previous, ec) && read_file(previous, kMaxFile, previous_text) && parse(previous_text)) {
    note = "the track records file was cut short; its previous copy is used";
    return usable_ = true;
  }
  boards_.clear();
  if (has_main || fs::exists(path, ec)) note = "the track records file cannot be read; it is left alone";
  return usable_ = true;
}

Board& TrackRecords::board(const std::string& outside, const std::string& road_key) {
  auto it = boards_.find(outside);
  if (it != boards_.end() && it->second.road_key == road_key) return it->second;
  if (it != boards_.end()) {
    Board& old = it->second;
    std::string aside = outside + ".old";
    for (int n = 2; boards_.count(aside) != 0 && n < 1000; ++n) aside = outside + ".old-" + std::to_string(n);
    Board kept = std::move(old);
    it = boards_.erase(it);
    boards_[aside] = std::move(kept);
  }
  Board fresh;
  fresh.road_key = road_key;
  fresh_board(fresh);
  dirty_ = true;
  return boards_[outside] = std::move(fresh);
}

Board* TrackRecords::find(const std::string& outside) {
  const auto it = boards_.find(outside);
  return it == boards_.end() ? nullptr : &it->second;
}

const Board* TrackRecords::find(const std::string& outside) const {
  const auto it = boards_.find(outside);
  return it == boards_.end() ? nullptr : &it->second;
}

bool TrackRecords::save() {
  if (!usable_ || dir_.empty()) return false;
  if (!dirty_) return true;
  std::error_code ec;
  fs::create_directories(dir_, ec);
  const fs::path path = dir_ / kFile, previous = dir_ / kPrevious;
  // Keep the last good file before replacing it. A cut-off main is not copied over a good copy.
  std::string old_text;
  if (fs::exists(path, ec) && read_file(path, kMaxFile, old_text) && old_text.size() <= kMaxFile) {
    TrackRecords check;
    if (check.parse(old_text)) gt::vfs::write_whole(previous, old_text);
  }
  if (!gt::vfs::write_whole(path, text())) {
    note = "the track records could not be written";
    return false;
  }
  dirty_ = false;
  return true;
}

}  // namespace gt::mod

namespace gt::mod {
namespace {

constexpr std::uint32_t kGetTa = 0x00002fa0u, kGetDa = 0x0000314cu, kGetSr = 0x0000202cu;
constexpr std::uint32_t kInsertTa = 0x00002c44u, kInsertDa = 0x000028b0u;
constexpr std::uint32_t kAddPoint = 0x00002408u, kSetRank = 0x00002558u, kAddExperience = 0x00002628u,
                       kUpdateSr = 0x00002730u;
constexpr std::uint32_t kArgumentAsRecord = 0x00253854u, kNewRecordStructure = 0x00001efcu;
constexpr std::uint32_t kCourseIndexFromCode = 0x0012c204u;
constexpr std::uint32_t kToLong = 0x50u;       // in a script object's function table
constexpr std::uint32_t kCourseType = 0x22u;  // the upper half of a course's spec database code
constexpr std::uint32_t kPlaces = 90;         // the courses a record has boards for
constexpr std::uint32_t kRelease = 0x002579ecu;


std::uint32_t original_va(std::uint32_t which) {
  switch (which) {
    case 0: return kGetTa;
    case 1: return kGetDa;
    case 2: return kGetSr;
    case 3: return kInsertTa;
    case 4: return kInsertDa;
    case 5: return kAddPoint;
    case 6: return kSetRank;
    case 7: return kAddExperience;
    default: return kUpdateSr;
  }
}

std::uint32_t record_data(RecordGuest& guest, std::uint32_t slot) {
  static const std::uint32_t out = guest.alloc(8);
  if (out == 0) return 0;
  guest.write32(out, 0);
  guest.call_va(kArgumentAsRecord, out, slot);
  const std::uint32_t holder = guest.read32(out);
  if (holder == 0) return 0;
  const std::uint32_t stdata = guest.read32(holder + 0x18);
  std::uint32_t data = guest.read32(holder + 0x1c);
  if (data == 0 && stdata != 0) data = guest.read32(stdata + 0x0c);
  guest.call_va(kRelease, out);
  return data;
}

// Records of the game's own kind that carry the tracks' boards to its scripts, a place of a record for each track.
// They are never saved, and stay for the program's life: a page may keep a board it was given.
struct Carrier {
  std::uint32_t slot = 0;  // the script's reference to the record
  std::uint32_t data = 0;
};

struct HookState {
  std::vector<std::string> tracks;  // the outside name at carrier i / kPlaces, place i % kPlaces
  std::vector<Carrier> carriers;
  std::vector<std::uint64_t> place_codes;  // a course code of the game for each place
  std::uint32_t argv = 0;                  // the one course argument a getter is asked with
};

HookState g_hook;

bool hook_ready(RecordGuest& guest, std::uint32_t fake_fn) {
  if (g_hook.argv != 0) return true;
  std::vector<std::uint64_t> codes(kPlaces, 0);
  for (std::uint32_t row = 0; row < 256; ++row) {
    const auto place = static_cast<std::uint32_t>(guest.call_va(kCourseIndexFromCode, row, kCourseType));
    if (place < kPlaces) codes[place] = std::uint64_t{kCourseType} << 32 | row;
  }
  if (std::find(codes.begin(), codes.end(), 0u) != codes.end()) return false;
  const std::uint32_t vtable = guest.alloc(0x60), object = guest.alloc(0x10), argv = guest.alloc(8);
  if (vtable == 0 || object == 0 || argv == 0) return false;
  for (std::uint32_t at = 0; at < 0x60; at += 4) guest.write32(vtable + at, 0);
  guest.write32(vtable + kToLong, fake_fn);
  for (std::uint32_t at = 0; at < 0x10; at += 4) guest.write32(object + at, 0);
  guest.write32(object, vtable);
  guest.write32(argv, object);
  g_hook.place_codes = std::move(codes);
  g_hook.argv = argv;
  return true;
}

// Where the boards of `outside` stand, from now on if they had no place yet; -1 without memory for one.
int place_of(RecordGuest& guest, const std::string& outside) {
  auto& tracks = g_hook.tracks;
  const auto found = std::find(tracks.begin(), tracks.end(), outside);
  if (found != tracks.end()) return static_cast<int>(found - tracks.begin());
  if (tracks.size() == g_hook.carriers.size() * kPlaces) {
    Carrier carrier;
    carrier.slot = guest.alloc(8);
    if (carrier.slot == 0) return -1;
    guest.write32(carrier.slot, 0);
    guest.call_va(kNewRecordStructure, carrier.slot);
    if (guest.read32(carrier.slot) != 0) carrier.data = record_data(guest, carrier.slot);
    if (carrier.data == 0) return -1;
    g_hook.carriers.push_back(carrier);
  }
  tracks.push_back(outside);
  return static_cast<int>(tracks.size()) - 1;
}

// The track and kind of the board at `data`; null for a board of the game's own.
const std::string* track_at(std::uint32_t data, BoardKind& kind) {
  for (std::size_t c = 0; c < g_hook.carriers.size(); ++c) {
    const std::uint32_t at = data - g_hook.carriers[c].data;
    if (data < g_hook.carriers[c].data || at >= kRecordBytes) continue;
    for (const auto& [k, offset] : {std::pair{BoardKind::TA, kTaOffset}, std::pair{BoardKind::DA, kDaOffset},
                                    std::pair{BoardKind::SR, kSrOffset}}) {
      const std::size_t place = (at - offset) / board_size(k);
      if (at < offset || (at - offset) % board_size(k) != 0 || place >= kPlaces) continue;
      const std::size_t i = c * kPlaces + place;
      kind = k;
      return i < g_hook.tracks.size() ? &g_hook.tracks[i] : nullptr;
    }
  }
  return nullptr;
}

}  // namespace

void record_hook(std::uint32_t which, std::uint32_t object, std::uint32_t self, std::int32_t argc, std::uint32_t argv,
                 std::uint32_t fake_fn, std::uint32_t fake_value, RecordGuest& guest, CourseLookup lookup,
                 void* lookup_context) {
  if (which <= 2) {
    // getBoardTA / getBoardDA / getBoardSR: the game's own course, else the mod track's own board.
    if (argc > 0 && argv != 0 && lookup != nullptr && track_records().usable()) {
      const std::uint32_t arg = guest.read32(argv);
      std::uint64_t code = 0;
      if (arg != 0) {
        const std::uint32_t vtbl = guest.read32(arg);
        if (vtbl != 0) {
          const std::uint32_t to_long = guest.read32(vtbl + kToLong);
          if (to_long != 0) code = guest.call_ptr(to_long, arg);
        }
      }
      const std::uint32_t lo = static_cast<std::uint32_t>(code), hi = static_cast<std::uint32_t>(code >> 32);
      std::string outside, road_key;
      if (hi == kCourseType && lookup(lookup_context, lo, outside, road_key)) {
        const Board& board = track_records().board(outside, road_key);
        const int i = hook_ready(guest, fake_fn) ? place_of(guest, outside) : -1;
        if (i >= 0) {
          const Carrier& carrier = g_hook.carriers[static_cast<std::size_t>(i) / kPlaces];
          const std::uint32_t place = static_cast<std::uint32_t>(i) % kPlaces;
          const auto put = [&](const auto& from, std::size_t offset) {
            guest.write(carrier.data + static_cast<std::uint32_t>(offset + place * from.size()), from.data(), from.size());
          };
          put(board.ta, kTaOffset);
          put(board.da, kDaOffset);
          put(board.sr, kSrOffset);
          guest.write(fake_value, &g_hook.place_codes[place], sizeof(std::uint64_t));
          guest.call_va(original_va(which), object, carrier.slot, 1u, g_hook.argv);
          return;
        }
      }
    }
    guest.call_va(original_va(which), object, self, static_cast<std::uint32_t>(argc), argv);
    return;
  }

  // insert / BoardSR mutators: act on a board of ours, and write what the game did back into our save.
  // A board the game was given is a window into its record, never a copy.
  BoardKind kind = BoardKind::TA;
  const std::uint32_t data = self != 0 && !g_hook.tracks.empty() ? record_data(guest, self) : 0;
  const std::string* outside = data != 0 ? track_at(data, kind) : nullptr;
  guest.call_va(original_va(which), object, self, static_cast<std::uint32_t>(argc), argv);
  Board* kept = outside != nullptr ? track_records().find(*outside) : nullptr;
  if (kept == nullptr) return;
  if (kind == BoardKind::TA) guest.read(data, kept->ta.data(), kept->ta.size());
  else if (kind == BoardKind::DA) guest.read(data, kept->da.data(), kept->da.size());
  else guest.read(data, kept->sr.data(), kept->sr.size());
  track_records().mark_dirty();
  track_records().save();
}

}  // namespace gt::mod
