#include "mod/sound_files.hpp"

#include "mod/sound_packages.hpp"

#include <algorithm>
#include <cctype>
#include <memory>
#include <system_error>
#include <vector>

namespace gt::sound {
namespace {

// The text with each byte that is no UTF-8 as "%E9". Names of files on Linux are any bytes, and tags may lie; the scripts
// and what they save (gtts_json.cpp) take UTF-8 only.
std::string plain(const std::string& bytes) {
  std::string out;
  for (std::size_t i = 0; i < bytes.size();) {
    const auto at = [&](std::size_t k) { return k < bytes.size() ? static_cast<unsigned char>(bytes[k]) : 0u; };
    const unsigned c = at(i);
    std::size_t n = c < 0x80 ? 1 : c >= 0xc2 && c < 0xe0 ? 2 : c >= 0xe0 && c < 0xf0 ? 3 : c >= 0xf0 && c < 0xf5 ? 4 : 0;
    for (std::size_t k = 1; k < n; ++k)
      if ((at(i + k) & 0xc0u) != 0x80u) n = 0;
    if ((c == 0xe0 && at(i + 1) < 0xa0) || (c == 0xed && at(i + 1) > 0x9f) || (c == 0xf0 && at(i + 1) < 0x90) ||
        (c == 0xf4 && at(i + 1) > 0x8f))
      n = 0;
    if (n != 0) {
      out.append(bytes, i, n);
      i += n;
    } else {
      out += '%', out += "0123456789ABCDEF"[c >> 4], out += "0123456789ABCDEF"[c & 15];
      ++i;
    }
  }
  return out;
}

// Titles and artists are shown, not kept whole: a hostile tag is bounded by what a player reads.
std::string shown(std::string value) {
  constexpr std::size_t kMost = 1024;
  value = plain(value);
  if (value.size() > kMost) {
    value.resize(kMost);
    while (!value.empty() && (static_cast<unsigned char>(value.back()) & 0xc0u) == 0x80u) value.pop_back();
    if (!value.empty() && static_cast<unsigned char>(value.back()) >= 0xc0u) value.pop_back();  // of the letter cut through
  }
  return value;
}

struct Cached {
  std::filesystem::file_time_type time{};
  OwnTrack track;
  bool valid = false;
};

void add(std::map<std::string, OwnTrack>& all, const std::filesystem::path& folder, const std::filesystem::path& path,
         std::size_t& opens) {
  if (all.size() >= kMaxOwn) return;
  static std::map<std::filesystem::path, Cached> seen;
  if (seen.size() > 50000) seen.clear();  // changed folders do not keep old paths forever
  std::error_code ec;
  const auto time = std::filesystem::last_write_time(path, ec);
  if (ec) return;
  auto it = seen.find(path);
  if (it == seen.end() || it->second.time != time) {
    if (opens >= kMaxOwn) return;  // a folder of files that are no sound does not hold the player up
    ++opens;
    const auto head = read_file(path, kHeadBytes);
    auto stream = head ? Stream::open(head) : nullptr;
    // A large picture may stand before the sound. From the disk, whatever the file's size: what is read is bounded there.
    if (!stream && head && head->size() == kHeadBytes) stream = Stream::open(path, kMaxOwnBytes);
    Cached next;
    next.time = time;
    if (stream) {
      OwnTrack own{path, shown(stream->tag("title")), shown(stream->tag("artist"))};
      if (own.title.empty()) own.title = shown(utf8_path(path.stem()));
      next.track = std::move(own);
      next.valid = true;
    }
    it = seen.insert_or_assign(path, std::move(next)).first;
  }
  if (it->second.valid)
    all.emplace("file:" + plain(utf8_path(path.lexically_relative(folder))), it->second.track);
}

}  // namespace

std::string utf8_path(const std::filesystem::path& p) {
  const auto s = p.generic_u8string();
  return std::string(s.begin(), s.end());
}

bool music_name(const std::filesystem::path& p) {
  std::string e = utf8_path(p.extension());  // string() may fail on Windows for letters outside its code page
  for (char& c : e) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return e == ".ogg" || e == ".wav" || e == ".flac";
}

File read_file(const std::filesystem::path& path, std::uintmax_t most) {
  DiskFile file;
  if (!file.open(path)) return nullptr;
  auto bytes = std::make_shared<std::vector<std::uint8_t>>(
      static_cast<std::size_t>(std::min<std::uintmax_t>(static_cast<std::uintmax_t>(file.size()), most)));
  std::size_t got = 0;
  while (got < bytes->size()) {
    const auto n = file.read(static_cast<std::int64_t>(got), bytes->data() + got, bytes->size() - got);
    if (n <= 0) break;  // taken away or cut short while read
    got += static_cast<std::size_t>(n);
  }
  bytes->resize(got);
  return bytes;
}

void warm(const std::filesystem::path& path, std::uintmax_t most) {
  DiskFile file;
  if (!file.open(path)) return;
  std::vector<std::uint8_t> block(1u << 20);
  for (std::uintmax_t at = 0; at < most;) {
    const auto n = file.read(static_cast<std::int64_t>(at), block.data(), block.size());
    if (n <= 0) break;
    at += static_cast<std::uintmax_t>(n);
  }
}

std::map<std::string, OwnTrack> own_music() {
  std::map<std::string, OwnTrack> all;
  const auto& folder = music_dir();
  if (folder.empty()) return all;
  std::error_code ec;
  std::filesystem::create_directories(folder, ec);  // so the player finds where to put them
  ec.clear();
  std::size_t opens = 0;
  std::filesystem::recursive_directory_iterator it(folder, std::filesystem::directory_options::skip_permission_denied, ec), end;
  while (!ec && it != end && all.size() < kMaxOwn) {
    const auto entry = *it;
    std::error_code entry_ec;
    if (entry.is_regular_file(entry_ec) && !entry_ec && music_name(entry.path())) {
      const auto size = entry.file_size(entry_ec);
      if (!entry_ec && size <= kMaxOwnBytes) add(all, folder, entry.path(), opens);
    }
    ec.clear();
    it.increment(ec);
  }
  return all;
}

}  // namespace gt::sound
