// The file: a header line `gtts-save 1 <crc32 of the rest> <had a career>`, then one `mod\tkey\tjson` per line.
// The career's records stand under "@career 1 <mark>" for the career on the disk and "@career 2 <mark>" for one being
// written over it.
#include "mod/save_store.hpp"
#include "vfs/whole_file.hpp"

#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <system_error>
#include <utility>

namespace gt::save {
namespace fs = std::filesystem;
namespace {

constexpr const char* kFile = "gtts_save.dat";
constexpr std::string_view kMagic = "gtts-save ";
constexpr std::size_t kHeaderMax = 64u;
constexpr const char* kGamePrefix = "UCES01245";  // the save folders of the one supported disc
constexpr const char* kCareerFile = "UCES01245-GAMEDAT/GAME.DAT";
constexpr std::size_t kFileMax = kStoreMaxBytes + kStoreReserved + 2 * kCareerMaxBytes;

using vfs::open_file, vfs::write_through, vfs::write_whole;

void step() { vfs::save_step(); }

// A key no mod has: a career without records is told from one that is not in the file.
const std::string kNothing = "-";

std::size_t line_bytes(std::string_view mod, std::string_view key, std::string_view json) {
  return mod.size() + key.size() + json.size() + 3u;
}

bool read_file(const fs::path& path, std::size_t max, std::string& out) {
  std::FILE* f = open_file(path, false);
  if (!f) return false;
  out.clear();
  char buf[65536];
  for (std::size_t n; out.size() <= max && (n = std::fread(buf, 1, sizeof buf, f)) != 0;) out.append(buf, n);
  const bool ok = !std::ferror(f);
  std::fclose(f);
  return ok;
}

std::vector<fs::path> game_saves(const fs::path& dir) {
  std::vector<fs::path> out;
  std::error_code ec;
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (entry.path().filename().string().starts_with(kGamePrefix) && fs::is_regular_file(entry.path() / "GAME.DAT", ec))
      out.push_back(entry.path());
  }
  return out;
}

std::string mark_of(std::string_view bytes) {
  const auto* data = reinterpret_cast<const Bytef*>(bytes.data());
  const auto size = static_cast<uInt>(bytes.size());
  char out[40];
  std::snprintf(out, sizeof out, "%08lx%08lx-%u", crc32(0, data, size), adler32(1, data, size), size);
  return out;
}

// The mark of the career in `dir`, "none" without one.
std::string career_mark(const fs::path& dir) {
  std::string bytes;
  return read_file(dir / kCareerFile, kStoreMaxBytes, bytes) ? mark_of(bytes) : "none";
}

// Renames `path` to the first free `<path>.<why>`, `<path>.<why>-2`, ...: nothing is ever deleted.
bool set_aside(const fs::path& path, const char* why, std::string& note) {
  std::error_code ec;
  for (int n = 1; n < 1000; ++n) {
    fs::path to = path;
    to += std::string(".") + why + (n > 1 ? "-" + std::to_string(n) : "");
    if (fs::exists(to, ec)) continue;
    fs::rename(path, to, ec);
    if (ec) return false;
    note = std::string("the mods' data was set aside as ") + to.filename().string();
    return true;
  }
  return false;
}

}  // namespace

SaveStore& mod_store() {
  static SaveStore store;
  return store;
}

bool SaveStore::valid_key(std::string_view key) {
  if (key.empty() || key.size() > kStoreMaxKey) return false;
  for (const unsigned char c : key)
    if (c < 0x20 || c == 0x7f) return false;
  return true;
}

using Records = std::map<std::string, std::map<std::string, std::string>>;

// Hands every record of `text` from `at` on to `take`; false at the first that is none.
template <class Take>
static bool read_records(const std::string& text, std::size_t at, Take&& take) {
  while (at < text.size()) {
    const std::size_t end = text.find('\n', at), key = text.find('\t', at);
    const std::size_t value = key == std::string::npos ? key : text.find('\t', key + 1);
    if (end == std::string::npos || value >= end) return false;
    const std::string mod = text.substr(at, key - at), name = text.substr(key + 1, value - key - 1);
    std::string json = text.substr(value + 1, end - value - 1);
    if (!SaveStore::valid_key(mod) || !SaveStore::valid_key(name) || json.empty()) return false;
    take(mod, name, std::move(json));
    at = end + 1;
  }
  return true;
}

bool SaveStore::open(const fs::path& dir) {
  dir_ = dir;
  mods_.clear();
  saved_.clear();
  mark_ = career_mark(dir_);
  bytes_ = 0;
  dirty_ = copied_ = false;
  usable_ = true;
  note.clear();
  const fs::path path = dir_ / kFile;
  std::error_code ec;
  fs::remove(fs::path(path) += ".tmp", ec);  // left by a killed write
  if (!fs::exists(path, ec) && !ec) return true;
  std::string text;
  if (ec || !read_file(path, kFileMax, text)) {
    note = "the mods' data cannot be read; it is left alone";
    return usable_ = false;
  }
  unsigned version = 0, crc = 0, career = 0;
  const std::size_t body = text.find('\n') + 1;  // 0 when there is no line end
  const bool header = text.size() <= kFileMax && body != 0 && body <= kHeaderMax && text.starts_with(kMagic);
  if (header && std::sscanf(text.c_str() + kMagic.size(), "%u", &version) == 1 && version > 1) {
    note = "the mods' data is from a newer version of GT Beyond; it is left alone";
    return usable_ = false;
  }
  bool good = header && std::sscanf(text.c_str() + kMagic.size(), "1 %x %u", &crc, &career) == 2 &&
              crc == crc32(0, reinterpret_cast<const Bytef*>(text.data() + body), static_cast<uInt>(text.size() - body));
  Records careers;  // by owner, the older one first
  good = good && read_records(text, body, [&](const std::string& mod, const std::string& name, std::string json) {
    if (mod.starts_with(kCareer)) {
      careers[mod][name] = std::move(json);
    } else {
      bytes_ += line_bytes(mod, name, json);
      mods_[mod][name] = std::move(json);
    }
  });
  const bool previous = good && career == 1 && game_saves(dir_).empty();
  if (good && !previous) {
    // The one written with this career, which may be one of the copies put back. For a career from elsewhere (another
    // PC, a version without this file) the newer: it may have lost a prize, but none is paid twice.
    const auto fits = [this, &careers] {
      return std::ranges::any_of(careers, [this](const auto& c) { return c.first.ends_with(" " + mark_); });
    };
    for (int n = 1; n <= kSaveCopies && !careers.empty() && !fits(); ++n) {
      const fs::path copy = dir_ / "gt_backup" / std::to_string(n);
      if (career_mark(copy) != mark_) continue;
      careers.clear();  // none when it was copied before there were any
      if (read_file(copy / kFile, kFileMax, text))
        read_records(text, text.find('\n') + 1, [&](const std::string& mod, const std::string& name, std::string json) {
          if (mod.starts_with(kCareer)) careers[mod][name] = std::move(json);
        });
      break;
    }
    for (const auto& [owner, values] : careers) {
      saved_ = values;
      if (owner.ends_with(" " + mark_)) break;
    }
    saved_.erase(kNothing);
    if (!saved_.empty()) mods_[std::string(kCareer)] = saved_;
    return true;
  }
  mods_.clear();
  bytes_ = 0;
  return usable_ = set_aside(path, previous ? "previous-career" : "damaged", note);
}

const std::string* SaveStore::get(const std::string& mod, const std::string& key) const {
  const auto m = mods_.find(mod);
  if (m == mods_.end()) return nullptr;
  const auto v = m->second.find(key);
  return v == m->second.end() ? nullptr : &v->second;
}

bool SaveStore::set(const std::string& mod, const std::string& key, std::string json) {
  const std::string* old = get(mod, key);
  if (old && *old == json) return true;
  if (mod == kCareer) {
    std::size_t size = line_bytes(mod, key, json);
    for (const auto& [name, value] : mods_[mod]) size += name == key ? 0u : line_bytes(mod, name, value);
    if (size > kCareerMaxBytes) return false;
    mods_[mod][key] = std::move(json);
    return true;
  }
  const std::size_t bytes = bytes_ - (old ? line_bytes(mod, key, *old) : 0u) + line_bytes(mod, key, json);
  if (bytes + kHeaderMax > kStoreMaxBytes + (mod.starts_with('@') ? kStoreReserved : 0u)) return false;
  mods_[mod][key] = std::move(json);
  bytes_ = bytes;
  dirty_ = true;
  return true;
}

bool SaveStore::erase(const std::string& mod, const std::string& key) {
  const std::string* old = get(mod, key);
  if (!old) return false;
  if (mod == kCareer) return mods_[mod].erase(key) != 0;
  bytes_ -= line_bytes(mod, key, *old);
  mods_[mod].erase(key);
  dirty_ = true;
  return true;
}

std::vector<std::string> SaveStore::keys(const std::string& mod) const {
  std::vector<std::string> out;
  if (const auto m = mods_.find(mod); m != mods_.end())
    for (const auto& [key, value] : m->second) out.push_back(key);
  return out;
}

bool SaveStore::flush() {
  if (!usable_ || !dirty_) return true;
  std::string body;
  body.reserve(bytes_);
  const auto put = [&body](const std::string& owner, const std::map<std::string, std::string>& values) {
    for (const auto& [key, json] : values) body.append(owner).append("\t").append(key).append("\t").append(json).append("\n");
  };
  for (const auto& [mod, values] : mods_)
    if (mod != kCareer) put(mod, values);
  const std::string career(kCareer);
  put(career + " 1 " + mark_, saved_);
  if (!next_mark_.empty()) {
    if (saved_.empty()) put(career + " 1 " + mark_, {{kNothing, "0"}});
    put(career + " 2 " + next_mark_, mods_[career].empty() ? std::map<std::string, std::string>{{kNothing, "0"}} : mods_[career]);
  }
  char header[kHeaderMax];
  std::snprintf(header, sizeof header, "gtts-save 1 %08lx %d\n",
                crc32(0, reinterpret_cast<const Bytef*>(body.data()), static_cast<uInt>(body.size())),
                game_saves(dir_).empty() ? 0 : 1);
  body.insert(0, header);
  std::error_code ec;
  fs::create_directories(dir_, ec);
  if (!write_whole(dir_ / kFile, body)) {
    note = "the mods' data could not be written";
    return false;
  }
  dirty_ = false;
  return true;
}

void SaveStore::career_saving(std::string_view bytes) {
  next_mark_ = mark_of(bytes);
  if (!usable_ || mods_[std::string(kCareer)] == saved_) return;  // the same for both careers
  dirty_ = true;
  if (!flush()) std::fprintf(stderr, "[mods] %s: a championship may start again at an earlier round\n", note.c_str());
}

void SaveStore::career_saved(bool written) {
  const std::string next = std::exchange(next_mark_, {});
  const auto& now = mods_[std::string(kCareer)];
  if (now != saved_) dirty_ = true;
  if (!written) return;
  mark_ = next;
  saved_ = now;
}

void SaveStore::career_loaded() { mods_[std::string(kCareer)] = saved_; }

bool SaveStore::backup_career() {
  if (copied_ || dir_.empty()) return true;
  const std::vector<fs::path> saves = game_saves(dir_);
  if (saves.empty()) return true;  // a new career that was never saved
  const fs::path copies = dir_ / "gt_backup", fresh = copies / "new";
  const auto failed = [this] {
    copied_ = true;  // once in a run: another try would push the older copies out
    note = "the save could not be copied before a mod changed the career";
    return false;
  };
  bool same = true;
  for (const fs::path& save : saves) {
    std::string now, last;
    same = same && read_file(save / "GAME.DAT", kStoreMaxBytes, now) &&
           read_file(copies / "1" / save.filename() / "GAME.DAT", kStoreMaxBytes, last) && now == last;
  }
  if (same) return copied_ = true;  // the newest copy is this save: keep the older ones
  std::error_code ec;
  fs::remove_all(fresh, ec);
  for (const fs::path& save : saves) {
    fs::create_directories(fresh / save.filename(), ec);
    if (ec) return failed();
    for (const auto& entry : fs::directory_iterator(save, ec)) {
      std::string bytes;
      if (!entry.is_regular_file(ec)) continue;
      if (!read_file(entry.path(), kStoreMaxBytes, bytes) || bytes.size() > kStoreMaxBytes ||
          !write_through(fresh / save.filename() / entry.path().filename(), bytes))
        return failed();
    }
    if (ec) return failed();
  }
  // The championships of this career, which the file keeps for its last two saves only.
  std::string records;
  if (read_file(dir_ / kFile, kFileMax, records) && records.size() <= kFileMax &&
      !write_through(fresh / kFile, records))
    return failed();
  // Every numbered folder is a whole copy, whenever the program stops in here.
  step();
  fs::remove_all(copies / std::to_string(kSaveCopies), ec);
  for (int n = kSaveCopies - 1; n >= 1; --n) {
    const fs::path from = copies / std::to_string(n);
    if (!fs::exists(from, ec)) continue;
    step();
    fs::rename(from, copies / std::to_string(n + 1), ec);
    if (ec) return failed();
  }
  step();
  fs::rename(fresh, copies / "1", ec);
  if (ec) return failed();
  return copied_ = true;
}

}  // namespace gt::save
