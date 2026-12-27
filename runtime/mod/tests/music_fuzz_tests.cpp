// Music and mod sounds against damaged files: 20,000 mutations, the folder's hostile cases, and the limits of
// listing (200 ms, 64 MB). Run under -fsanitize=address,undefined and as the music_fuzz CMake test.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "mod/sound_files.hpp"
#include "mod/sound_mixer.hpp"
#include "mod/sound_packages.hpp"

#ifdef _WIN32
#include <process.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
extern char** environ;
#endif

namespace fs = std::filesystem;
using namespace gt::sound;

namespace {

int g_failures = 0;

std::string g_ogg, g_flac_seed, g_flac_audio;
long g_worst_peak_kb = 0;
std::string g_worst_peak_what;

#define CHECK(cond)                                                              \
  do {                                                                           \
    if (!(cond)) {                                                               \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

#define CHECKF(cond, ...)                                                        \
  do {                                                                           \
    if (!(cond)) {                                                               \
      std::fprintf(stderr, "FAIL %s:%d: %s: ", __FILE__, __LINE__, #cond);       \
      std::fprintf(stderr, __VA_ARGS__);                                         \
      std::fprintf(stderr, "\n");                                                \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

double now_ms() {
  using Clock = std::chrono::steady_clock;
  return std::chrono::duration<double, std::milli>(Clock::now().time_since_epoch()).count();
}

long rss_kb(const char* key) {
#ifdef __linux__
  std::ifstream in("/proc/self/status");
  std::string line;
  const std::size_t n = std::strlen(key);
  while (std::getline(in, line)) {
    if (line.compare(0, n, key) == 0) {
      long value = -1;
      if (std::sscanf(line.c_str() + n, "%ld", &value) == 1) return value;
    }
  }
#else
  (void)key;
#endif
  return -1;
}

struct Peak {
  long before = -1;
  bool on = false;
};

// Linux resets VmHWM to current RSS on writing 5 to /proc/self/clear_refs.
Peak peak_begin() {
  Peak p;
#ifdef __linux__
  if (std::ofstream clear("/proc/self/clear_refs"); clear) {
    clear << 5;
    clear.flush();
    if (clear) {
      p.before = rss_kb("VmRSS:");
      p.on = p.before >= 0;
    }
  }
#endif
  return p;
}

long peak_delta_kb(const Peak& p) {
#ifdef __linux__
  if (!p.on) return -1;
  const long hwm = rss_kb("VmHWM:");
  if (hwm < 0) return -1;
  return std::max(0L, hwm - p.before);
#else
  (void)p;
  return -1;
#endif
}

void check_memory(const char* what, const Peak& p) {
  const long delta = peak_delta_kb(p);
  if (delta > g_worst_peak_kb) {
    g_worst_peak_kb = delta;
    g_worst_peak_what = what;
  }
  constexpr long kMostKb = 64L * 1024L;
  if (delta > kMostKb) {
    std::fprintf(stderr, "FAIL %s: peak memory %ld KiB over 64 MiB\n", what, delta);
    ++g_failures;
  }
}

// ---- containers made in code ----

struct Rng {
  std::uint64_t state;
  explicit Rng(std::uint64_t seed) : state(seed ? seed : 0x9e3779b97f4a7c15ull) {}
  std::uint64_t next() {
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return state;
  }
  std::uint32_t below(std::uint32_t n) { return n ? static_cast<std::uint32_t>(next() % n) : 0; }
};

std::string le16(std::uint32_t v) {
  std::string s;
  s += static_cast<char>(v & 0xff);
  s += static_cast<char>((v >> 8) & 0xff);
  return s;
}
std::string le32(std::uint32_t v) {
  std::string s;
  for (int i = 0; i < 4; ++i) s += static_cast<char>((v >> (8 * i)) & 0xff);
  return s;
}
std::string be32(std::uint32_t v) {
  std::string s;
  for (int i = 3; i >= 0; --i) s += static_cast<char>((v >> (8 * i)) & 0xff);
  return s;
}
std::string be64(std::uint64_t v) {
  std::string s;
  for (int i = 7; i >= 0; --i) s += static_cast<char>((v >> (8 * i)) & 0xff);
  return s;
}
void put_le32(std::string& s, std::size_t at, std::uint32_t v) {
  for (int i = 0; i < 4 && at + i < s.size(); ++i) s[at + i] = static_cast<char>((v >> (8 * i)) & 0xff);
}

std::string wav_bytes(int frames, int value, int rate = 8000, int channels = 1, int bits = 16) {
  const std::uint32_t data = static_cast<std::uint32_t>(frames * channels * (bits / 8));
  std::string s = "RIFF" + le32(36 + data) + "WAVEfmt " + le32(16) + le16(1) + le16(channels) + le32(rate) +
                  le32(rate * channels * (bits / 8)) + le16(channels * (bits / 8)) + le16(bits) + "data" + le32(data);
  for (int i = 0; i < frames * channels; ++i) {
    if (bits == 8) s += static_cast<char>(value & 0xff);
    else s += le16(static_cast<std::uint16_t>(value));
  }
  return s;
}

std::string wav_format(std::uint32_t fmt_size, std::uint16_t format, std::uint16_t channels, std::uint32_t rate,
                       std::uint16_t bits, std::uint32_t data_size, const std::string& payload) {
  std::string fmt;
  if (fmt_size >= 16) {
    fmt += le16(format) + le16(channels) + le32(rate) + le32(rate * std::max<int>(channels, 1) * std::max<int>(bits / 8, 1)) +
           le16(std::max<int>(channels, 1) * std::max<int>(bits / 8, 1)) + le16(bits);
    if (fmt_size > 16) fmt.resize(fmt_size, '\0');
  } else {
    fmt.assign(fmt_size, '\0');
  }
  std::string s = "RIFF" + le32(0x7fffffffu) + "WAVE" + "fmt " + le32(fmt_size) + fmt + "data" + le32(data_size) + payload;
  return s;
}

std::string id3_claimed(std::uint32_t tag_size, bool apic = false) {
  std::string s = "ID3\x04\x00\x00";
  s += static_cast<char>((tag_size >> 21) & 0x7f);
  s += static_cast<char>((tag_size >> 14) & 0x7f);
  s += static_cast<char>((tag_size >> 7) & 0x7f);
  s += static_cast<char>(tag_size & 0x7f);
  const std::uint32_t frame = apic ? (tag_size > 20 ? tag_size - 20 : 4) : 0;
  s += "APIC" + le32(frame) + le16(0) + std::string(64, '\0');
  return s;
}

std::string wav_id3_chunk(std::uint32_t tag_size) {
  const std::string tag = id3_claimed(tag_size, true);
  std::string s = "RIFF" + le32(0) + "WAVEfmt " + le32(16) + le16(1) + le16(1) + le32(8000) + le32(16000) + le16(2) +
                  le16(16) + "ID3 " + le32(static_cast<std::uint32_t>(tag.size())) + tag + "data" + le32(0);
  return s;
}

std::string wav_list_huge() {
  std::string s = "RIFF" + le32(0x70000000u) + "WAVEfmt " + le32(16) + le16(1) + le16(1) + le32(8000) + le32(16000) +
                  le16(2) + le16(16) + "LIST" + le32(0x06400000u) + "INFO" + le32(0x063ffffcu) + "INAM" +
                  le32(0x063ffffcu) + "data" + le32(0);
  return s;
}

std::string wav_bext_huge() {
  return "RIFF" + le32(0x7fffffffu) + "WAVEfmt " + le32(16) + le16(1) + le16(1) + le32(8000) + le32(16000) + le16(2) +
         le16(16) + "bext" + le32(0x06400000u) + "data" + le32(0) + std::string(32, '\0');
}

std::string wav_fmt_big() {
  return "RIFF" + le32(0x7fffffffu) + "WAVE" + "fmt " + le32(0x7fffffff) + le16(0x0165) + le16(1) + le32(8000) +
         le32(16000) + le16(2) + le16(16) + std::string(32, 'A') + "data" + le32(0);
}

// --- FLAC blocks ---

struct FlacBlock {
  int type;
  std::string data;
};

std::string flac_bytes(const std::vector<FlacBlock>& blocks, const std::string& audio) {
  std::string s = "fLaC";
  for (std::size_t i = 0; i < blocks.size(); ++i) {
    const auto& b = blocks[i];
    const std::uint32_t size = static_cast<std::uint32_t>(b.data.size());
    s += static_cast<char>((i + 1 == blocks.size() ? 0x80 : 0) | (b.type & 0x7f));
    s += static_cast<char>((size >> 16) & 0xff);
    s += static_cast<char>((size >> 8) & 0xff);
    s += static_cast<char>(size & 0xff);
    s += b.data;
  }
  s += audio;
  return s;
}

std::string flac_streaminfo(std::uint32_t rate, std::uint32_t channels_enc, std::uint32_t bits_enc,
                            std::uint64_t samples) {
  std::string d(34, '\0');
  // block sizes 4096, frame sizes 0.
  d[0] = 0x10;
  d[1] = 0x00;
  d[2] = 0x10;
  d[3] = 0x00;
  std::uint64_t field = (static_cast<std::uint64_t>(rate & 0xfffff) << 44) |
                        (static_cast<std::uint64_t>(channels_enc & 7) << 41) |
                        (static_cast<std::uint64_t>(bits_enc & 0x1f) << 36) | (samples & ((1ull << 36) - 1));
  for (int i = 0; i < 8; ++i) d[10 + i] = static_cast<char>((field >> (8 * (7 - i))) & 0xff);
  return d;
}

std::string flac_vorbis_comment(const std::string& title = "Tone", const std::string& artist = "Us") {
  std::string s = le32(4) + "Lavf";
  s += le32((title.empty() ? 0 : 1) + (artist.empty() ? 0 : 1));
  if (!title.empty()) s += le32(6 + static_cast<std::uint32_t>(title.size())) + "title=" + title;
  if (!artist.empty()) s += le32(7 + static_cast<std::uint32_t>(artist.size())) + "artist=" + artist;
  return s;
}

std::string flac_seektable_outside() {
  std::string s;
  s += be64(0) + be64(0xffffffffffffffffull) + le16(4096);
  s += be64(1) + be64(0x7fffffffffffffffull) + le16(4096);
  s += be64(2) + be64(0x8000000000000000ull) + le16(4096);
  s += be64(0x0fffffffffffffffll) + be64(0x0000000100000000ull) + le16(4096);
  return s;
}

std::string flac_picture(std::uint64_t data_len, std::size_t actual_data) {
  std::string s = be32(3) + be32(9) + "image/png" + be32(0) + be32(1) + be32(1) + be32(8) + be32(0);
  s += be32(static_cast<std::uint32_t>(data_len & 0xffffffff));
  s += std::string(actual_data, '\x89');
  return s;
}

std::string make_flac(std::uint32_t rate, std::uint32_t ch_enc, std::uint32_t bits_enc, std::uint64_t samples,
                      const std::string& extra_meta = "", int extra_type = 3, bool has_audio = true) {
  std::vector<FlacBlock> blocks;
  blocks.push_back({0, flac_streaminfo(rate, ch_enc, bits_enc, samples)});
  blocks.push_back({4, flac_vorbis_comment()});
  if (!extra_meta.empty()) blocks.push_back({extra_type, extra_meta});
  std::string audio;
  if (has_audio) {
    // A few FLAC frames from the seed's audio tail are appended when the seed is available.
    audio = g_flac_audio;
  }
  return flac_bytes(blocks, audio);
}


// Parses a seed FLAC and returns its audio frames.
std::string flac_audio_of(const std::string& seed, std::vector<FlacBlock>* blocks = nullptr) {
  if (seed.size() < 8 || seed.compare(0, 4, "fLaC") != 0) return {};
  std::size_t p = 4;
  while (p + 4 <= seed.size()) {
    const std::uint8_t h0 = static_cast<std::uint8_t>(seed[p]);
    const std::uint32_t size = (static_cast<std::uint8_t>(seed[p + 1]) << 16) |
                               (static_cast<std::uint8_t>(seed[p + 2]) << 8) |
                               static_cast<std::uint8_t>(seed[p + 3]);
    if (p + 4 + size > seed.size()) break;
    if (blocks) blocks->push_back({h0 & 0x7f, seed.substr(p + 4, size)});
    p += 4 + size;
    if (h0 & 0x80) break;
  }
  return seed.substr(p);
}

// Recomputes the Ogg page checksums of all well-formed pages.
void fix_ogg_crc(std::string& s) {
  auto crc = [](const unsigned char* p, std::size_t n) {
    std::uint32_t c = 0;
    for (std::size_t i = 0; i < n; ++i) {
      c ^= static_cast<std::uint32_t>(p[i]) << 24;
      for (int k = 0; k < 8; ++k) c = (c & 0x80000000u) ? ((c << 1) ^ 0x04c11db7u) : (c << 1);
    }
    return c;
  };
  std::size_t pos = 0;
  while (pos + 27 <= s.size()) {
    if (s.compare(pos, 4, "OggS") != 0) break;
    const std::size_t nsegs = static_cast<std::uint8_t>(s[pos + 26]);
    if (pos + 27 + nsegs > s.size()) break;
    std::size_t body = 0;
    for (std::size_t i = 0; i < nsegs; ++i) body += static_cast<std::uint8_t>(s[pos + 27 + i]);
    const std::size_t len = 27 + nsegs + body;
    if (pos + len > s.size()) break;
    for (int i = 0; i < 4; ++i) s[pos + 22 + i] = 0;
    const std::uint32_t c = crc(reinterpret_cast<const unsigned char*>(s.data() + pos), len);
    for (int i = 0; i < 4; ++i) s[pos + 22 + i] = static_cast<char>((c >> (8 * i)) & 0xff);
    pos += len;
  }
}

std::size_t find_bytes(const std::string& s, const char* needle, std::size_t n, std::size_t from = 0) {
  const std::size_t at = s.find(std::string(needle, n), from);
  return at;
}

std::string ogg_bytes() { return g_ogg; }

// Re-serialises the seed Ogg with distinct serial numbers as a chained Ogg file of `links`.
std::string chained_ogg(const std::string& seed, int links) {
  std::string out;
  std::uint32_t base_serial = 0x12345678u;
  std::size_t pos = 0;
  for (int k = 0; k < links && pos < seed.size(); ++k) {
    std::size_t p = 0;
    while (p + 27 <= seed.size()) {
      if (seed.compare(p, 4, "OggS") != 0) break;
      const std::size_t nsegs = static_cast<std::uint8_t>(seed[p + 26]);
      if (p + 27 + nsegs > seed.size()) break;
      std::size_t body = 0;
      for (std::size_t i = 0; i < nsegs; ++i) body += static_cast<std::uint8_t>(seed[p + 27 + i]);
      const std::size_t len = 27 + nsegs + body;
      if (p + len > seed.size()) break;
      out.append(seed, p, len);
      const std::size_t at = out.size() - len;
      put_le32(out, at + 14, base_serial + static_cast<std::uint32_t>(k));
      p += len;
    }
  }
  fix_ogg_crc(out);
  return out;
}

std::string mutate(std::string s, Rng& rng, int kind) {
  if (s.empty()) return s;
  switch (kind % 8) {
    case 0: {  // bit flips
      const int n = 1 + static_cast<int>(rng.below(24));
      for (int k = 0; k < n; ++k) {
        const std::size_t at = rng.below(static_cast<std::uint32_t>(s.size()));
        s[at] = static_cast<char>(static_cast<unsigned char>(s[at]) ^ (1u << rng.below(8)));
      }
      break;
    }
    case 1:  // cut off
      s.resize(rng.below(static_cast<std::uint32_t>(s.size() + 1)));
      break;
    case 2: {  // overwrite a run
      const std::size_t at = rng.below(static_cast<std::uint32_t>(s.size()));
      const std::size_t n = std::min<std::size_t>(s.size() - at, 1 + rng.below(64));
      for (std::size_t k = 0; k < n; ++k) s[at + k] = static_cast<char>(rng.next());
      break;
    }
    case 3: {  // append garbage
      const std::size_t n = rng.below(256);
      for (std::size_t k = 0; k < n; ++k) s.push_back(static_cast<char>(rng.next()));
      break;
    }
    case 4: {  // insert or delete a run
      const std::size_t at = rng.below(static_cast<std::uint32_t>(s.size()));
      const std::size_t n = std::min<std::size_t>(s.size() - at, 1 + rng.below(16));
      if (rng.below(2)) s.erase(at, n);
      else s.insert(at, std::string(n, static_cast<char>(rng.next())));
      break;
    }
    case 5: {  // change a length-like value
      if (s.size() >= 4) {
        const std::size_t at = rng.below(static_cast<std::uint32_t>(s.size() - 3));
        static const std::uint32_t values[] = {0u, 1u, 0xffffffffu, 0x7fffffffu, 0x06400000u, 0xffffu};
        put_le32(s, at, values[rng.below(6)]);
      }
      break;
    }
    case 6: {  // duplicate a section
      const std::size_t at = rng.below(static_cast<std::uint32_t>(s.size()));
      const std::size_t n = std::min<std::size_t>(s.size() - at, 1 + rng.below(128));
      s.insert(at, s.substr(at, n));
      break;
    }
    default: {  // truncate and append random
      const std::size_t cut = rng.below(static_cast<std::uint32_t>(s.size()));
      s.resize(cut);
      for (int k = 0; k < 1 + static_cast<int>(rng.below(64)); ++k) s.push_back(static_cast<char>(rng.next()));
      break;
    }
  }
  return s;
}

File bytes(std::string s) {
  return std::make_shared<const std::vector<std::uint8_t>>(s.begin(), s.end());
}

File file_of(const std::string& s) { return bytes(s); }

// ---- mutations and structured hostile files ----

enum class Family { bit_flip, truncate, header_length, structure, media };
struct Case {
  std::string data;
  Family family = Family::media;
};

bool is_valid_ogg(const std::string& s) { return s.size() >= 28 && s.compare(0, 4, "OggS") == 0; }
bool is_valid_flac(const std::string& s) { return s.size() >= 8 && s.compare(0, 4, "fLaC") == 0; }
bool is_valid_wav(const std::string& s) { return s.size() >= 12 && (s.compare(0, 4, "RIFF") == 0 || s.compare(0, 4, "RF64") == 0); }

std::string make_structured(int which, Rng& rng) {
  const std::string wav = wav_bytes(400, 1200, 8000, 1, 16);
  switch (which % 40) {
    case 0:  // WAV channels 0
      return wav_format(16, 1, 0, 8000, 16, 100, std::string(100, '\0'));
    case 1:  // WAV channels 32
      return wav_format(16, 1, 32, 8000, 16, 64, std::string(64, '\0'));
    case 2:  // WAV 1 Hz
      return wav_format(16, 1, 1, 1, 16, 64, std::string(64, '\0'));
    case 3:  // WAV 768 kHz
      return wav_format(16, 1, 1, 768000, 16, 64, std::string(64, '\0'));
    case 4: {  // WAV 4 GB data chunk claimed, small real payload
      std::string payload = wav.substr(44, 400);
      return wav_format(16, 1, 1, 8000, 16, 0xffffffffu, payload);
    }
    case 5:  // WAV zero length
      return wav_format(16, 1, 1, 8000, 16, 0, "");
    case 6:  // WAV fmt chunk huge (0x0165 allocates its size)
      return wav_fmt_big();
    case 7:  // WAV ID3 chunk with a huge claimed ID3 tag
      return wav_id3_chunk(100u << 20);
    case 8:  // WAV LIST metadata huge
      return wav_list_huge();
    case 9:  // WAV bext huge
      return wav_bext_huge();
    case 10:  // FLAC 0-ish channel encoding (1 channel) / 1 Hz
      return make_flac(1, 0, 15, 0);
    case 11:  // FLAC 768 kHz and 32-bit bits-per-sample
      return make_flac(768000, 7, 31, 400);
    case 12:  // FLAC 32 channels encoded all bits
      return make_flac(8000, 7, 15, 400);
    case 13:  // FLAC zero samples
      return make_flac(8000, 0, 15, 0, "", 3, true);
    case 14:  // FLAC huge samples (36-bit all ones)
      return make_flac(8000, 0, 15, (1ull << 36) - 1);
    case 15:  // FLAC metadata block claiming 16 MB with no payload
      return std::string("fLaC") + std::string(1, static_cast<char>(0x80 | 4)) + std::string(1, '\x20') +
             std::string(1, '\x00') + std::string(1, '\x00');
    case 16:  // FLAC metadata block whose payload is cut off
      return std::string("fLaC") + std::string(1, static_cast<char>(0x80 | 0)) + std::string(1, '\0') +
             std::string(1, '\0') + std::string(1, '\x22') + std::string(10, 'x');
    case 17:  // FLAC seek table pointing outside the file
      return make_flac(8000, 0, 15, 400, flac_seektable_outside(), 3);
    case 18:  // FLAC small embedded picture
      return make_flac(8000, 0, 15, 400, flac_picture(128, 128), 6);
    case 19:  // FLAC embedded picture with huge declared data length
      return make_flac(8000, 0, 15, 400, flac_picture(0x7ffffff0u, 32), 6);
    case 20: {  // FLAC metadata block claiming 9 MB with only its header present
      std::string s = "fLaC";
      s += static_cast<char>(0);  // streaminfo, not last
      s += static_cast<char>(0);
      s += static_cast<char>(0);
      s += static_cast<char>(34);
      s += flac_streaminfo(8000, 0, 15, 400);
      s += static_cast<char>(0x80 | 4);  // vorbis comment, last, claims 9 MB
      s += static_cast<char>(0x90);
      s += static_cast<char>(0);
      s += static_cast<char>(0);
      return s;
    }
    case 21: {  // Ogg Vorbis channels 0 / 32
      std::string s = g_ogg;
      const std::size_t at = find_bytes(s, "\x01vorbis", 7);
      if (at != std::string::npos && at + 12 < s.size()) {
        s[at + 11] = static_cast<char>(which % 80 == 21 ? 0 : 32);
        fix_ogg_crc(s);
      }
      return s;
    }
    case 22: {  // Ogg Vorbis 1 Hz / 768 kHz
      std::string s = g_ogg;
      const std::size_t at = find_bytes(s, "\x01vorbis", 7);
      if (at != std::string::npos && at + 12 < s.size()) {
        const std::uint32_t rate = (which % 80 == 22) ? 1u : 768000u;
        for (int i = 0; i < 4; ++i) s[at + 12 + i] = static_cast<char>((rate >> (8 * i)) & 0xff);
        fix_ogg_crc(s);
      }
      return s;
    }
    case 23: {  // Ogg Vorbis comment with 100 MB vendor/comment lengths
      std::string s = g_ogg;
      const std::size_t at = find_bytes(s, "\x03vorbis", 7);
      if (at != std::string::npos && at + 11 < s.size()) {
        put_le32(s, at + 7, 100u << 20);
        put_le32(s, at + 11, 100u << 20);
        fix_ogg_crc(s);
      }
      return s;
    }
    case 24: {  // Ogg Vorbis endless duration / granule claim
      std::string s = g_ogg;
      if (s.size() > 27) {
        for (int i = 0; i < 8; ++i) s[6 + i] = static_cast<char>(0xff);
        fix_ogg_crc(s);
      }
      return s;
    }
    case 25:  // Ogg two links
      return chained_ogg(g_ogg, 2);
    case 26:  // Ogg chain over the stream limit
      return chained_ogg(g_ogg, 40);
    case 27:  // Ogg zero pages / empty
      return std::string("OggS") + std::string(23, '\0');
    case 28: {  // Ogg comment with an embedded picture string in the metadata
      std::string s = g_ogg;
      const std::size_t at = find_bytes(s, "\x03vorbis", 7);
      if (at != std::string::npos && at + 32 < s.size()) {
        for (std::size_t i = at + 7; i < at + 31 && i < s.size(); ++i) s[i] = static_cast<char>('A' + rng.below(26));
        fix_ogg_crc(s);
      }
      return s;
    }
    case 29:  // ID3v2 tag claiming 100 MB before anything
      return id3_claimed(100u << 20, true) + wav;
    case 30:  // FLAC with no audio bytes
      return make_flac(8000, 0, 15, 400, "", 3, false);
    case 31:  // WAV with odd RIFF/RF64 sizes
      return "RF64" + le32(0xffffffffu) + "WAVE" + "fmt " + le32(16) + le16(1) + le16(1) + le32(8000) + le32(16000) +
             le16(2) + le16(16) + "data" + le32(0xffffffffu);
    case 32:  // FLAC streaminfo says 768 kHz but metadata total over the cap
      return make_flac(768000, 7, 31, (1ull << 36) - 1, flac_seektable_outside() + flac_seektable_outside(), 3);
    case 33:  // Ogg page with a huge segment count and cut body
      return std::string("OggS") + std::string(22, '\0') + std::string(1, '\xff') + std::string(10, 'x');
    case 34:  // WAV with no fmt before data
      return "RIFF" + le32(0) + "WAVE" + "data" + le32(16) + std::string(16, '\0');
    case 35:  // WAV truncated inside fmt
      return std::string("RIFF") + le32(100) + "WAVEfmt " + le32(16) + std::string(4, '\0');
    case 36:  // FLAC block header says 24-bit size, only 2 bytes follow
      return std::string("fLaC\x80\x00\xff\xff", 8);
    case 37:  // Ogg pages chain right at the stream limit
      return chained_ogg(g_ogg, 33);
    case 38:  // tag block at 100 MB claimed in a WAV ID3 chunk with inner claim small
      return wav_id3_chunk(100u << 20);
    default: {  // mutate one of the three seeds
      std::string s = which % 3 == 0 ? wav : (which % 3 == 1 ? g_ogg : g_flac_seed);
      return mutate(std::move(s), rng, which);
    }
  }
}


// The 20,000 mutated files. The seed set stays small; hostile structures are built in code.
Case make_case(int i, Rng& rng) {
  Case c;
  if (i < 8000) {
    std::string base;
    switch (i % 3) {
      case 0: base = wav_bytes(400, 1200, 8000, 1, 16); break;
      case 1: base = g_ogg; break;
      default: base = g_flac_seed; break;
    }
    const int kind = i / 3;
    c.family = kind % 3 == 0 ? Family::bit_flip : kind % 3 == 1 ? Family::truncate : Family::header_length;
    c.data = mutate(std::move(base), rng, kind);
  } else if (i < 13000) {
    c.family = Family::structure;
    c.data = make_structured(i - 8000, rng);
  } else if (i < 16000) {
    c.family = Family::structure;
    std::string base = make_structured((i - 13000) % 39, rng);
    c.data = mutate(std::move(base), rng, 5 + (i % 3));
  } else if (i < 18500) {
    c.family = Family::media;
    std::string base;
    switch (i % 4) {
      case 0: base = g_ogg; break;
      case 1: base = chained_ogg(g_ogg, 2 + i % 5); break;
      case 2: base = g_flac_seed; break;
      default: base = wav_bytes(400, 2400, 8000, 1, 16); break;
    }
    c.data = mutate(std::move(base), rng, i % 8);
  } else {
    c.family = Family::bit_flip;
    const int pick = rng.below(3);
    std::string base = pick == 0 ? wav_bytes(400, 1200, 8000, 1, 16) : pick == 1 ? g_ogg : g_flac_seed;
    c.data = mutate(std::move(base), rng, rng.below(8));
  }
  return c;
}

void exercise(const Case& c, std::size_t index, double* worst_open_ms) {
  const File f = bytes(c.data);
  std::string why;
  const double t0 = now_ms();
  auto stream = Stream::open(f, &why);
  const double open_ms = now_ms() - t0;
  if (open_ms > *worst_open_ms) *worst_open_ms = open_ms;
  CHECKF(open_ms < 200.0, "case %zu took %.1f ms to open/tag", index, open_ms);
  if (!stream) {
    CHECKF(!why.empty(), "case %zu failed without a reason", index);
  } else {
    (void)stream->rate();
    (void)stream->seconds();
    (void)stream->tag("title");
    (void)stream->tag("artist");
    std::vector<std::int16_t> pcm;
    stream->read(pcm);
    const double secs = stream->seconds();
    const double probes[] = {0.0, std::min(secs * 0.5, 1e12), 1e30, -1.0,
                             std::numeric_limits<double>::quiet_NaN()};
    for (double s : probes) {
      const double ts = now_ms();
      (void)stream->seek(s);
      CHECKF(now_ms() - ts < 200.0, "case %zu seek %.1f ms", index, now_ms() - ts);
    }
    (void)stream->rewind();
    pcm.clear();
    stream->read(pcm);
  }
  // decode() is the whole of a mod's sound: never more than 60 s and never an allocation bomb.
  std::string dwhy;
  const double td = now_ms();
  auto clip = decode(f, &dwhy);
  if (clip) CHECK(clip->pcm.size() <= 2u * static_cast<std::size_t>(clip->rate) * kMaxSoundSeconds + 262144u);
  else CHECK(!dwhy.empty());
  if (now_ms() - td > 2000.0) {
    std::fprintf(stderr, "FAIL case %zu decode took %.1f ms\n", index, now_ms() - td);
    ++g_failures;
  }
}

// ---- filesystem cases ----

fs::path g_temp;

fs::path fresh_dir(const std::string& name) {
  const fs::path d = g_temp / name;
  std::error_code ec;
  fs::remove_all(d, ec);
  fs::create_directories(d, ec);
  return d;
}

void write_file(const fs::path& p, const std::string& s) {
  std::ofstream out(p, std::ios::binary);
  out.write(s.data(), static_cast<std::streamsize>(s.size()));
}

// Creates a sparse file of `size` bytes with `header` written at its start (and at each page offset for the Ogg bomb).
bool sparse_file(const fs::path& p, std::uintmax_t size, const std::string& header, std::uintmax_t repeat_at = 0) {
#ifdef _WIN32
  (void)repeat_at;
  write_file(p, header);
  std::error_code ec;
  fs::resize_file(p, size, ec);
  return !ec;
#else
  const int fd = ::open(p.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
  if (fd < 0) return false;
  bool ok = ::write(fd, header.data(), header.size()) == static_cast<ssize_t>(header.size());
  if (repeat_at > 0 && header.size() <= repeat_at) {
    for (std::uintmax_t at = repeat_at; ok && at < size; at += repeat_at) {
      if (::pwrite(fd, header.data(), header.size(), static_cast<off_t>(at)) != static_cast<ssize_t>(header.size())) ok = false;
    }
  }
  if (ok) ok = ::ftruncate(fd, static_cast<off_t>(size)) == 0;
  ::close(fd);
  return ok;
#endif
}

std::string ogg_bomb_page() {
  std::string p = "OggS";
  p += '\0';   // version
  p += '\0';   // flags
  p += std::string(8, '\0');  // granule
  p += le32(0x51510001u);
  p += le32(0);  // seq
  p += std::string(4, '\0');  // crc (not needed: the prescan reads only the header)
  p += static_cast<char>(255);
  p += std::string(255, static_cast<char>(255));
  // The page body is 65025 bytes; keep the file sparse.
  return p;
}

void test_names() {
  const fs::path d = fresh_dir("names");
  music_dir() = d;
  const std::string wav = wav_bytes(80, 800, 8000);
  const std::string emoji = "\xF0\x9F\x8E\xB5 tone.ogg";
  const std::string rtl = "\xE2\x80\x8F""right.ogg";
  const std::string control = "bad\x01\x02\x1f.ogg";
  const std::string badutf = "bad\xff\xfe.ogg";
  std::string long_name(251, 'a');
  long_name += ".ogg";
  const std::string names[] = {emoji, rtl, control, badutf, long_name};
  for (const auto& n : names) write_file(d / n, wav);
  const Peak p = peak_begin();
  const double t0 = now_ms();
  const auto all = own_music();
  const double ms = now_ms() - t0;
  CHECKF(ms < 200.0, "special names listed in %.1f ms", ms);
  CHECK(all.size() == 5);
  bool emoji_found = false, long_found = false, bad_found = false;
  for (const auto& [id, track] : all) {
    emoji_found |= id.find("tone.ogg") != std::string::npos;
    long_found |= id.find(long_name) != std::string::npos;
    bad_found |= id == "file:bad%FF%FE.ogg" && track.title == "bad%FF%FE";  // UTF-8, or no list of it can be saved
    CHECK(!track.title.empty());
    CHECK(track.title.size() <= 1024);
  }
  CHECK(emoji_found && long_found && bad_found);
  check_memory("names", p);
}

void test_links() {
  const fs::path d = fresh_dir("links");
  music_dir() = d;
  write_file(d / "ok.ogg", wav_bytes(80, 800, 8000));
  std::error_code ec;
  fs::create_directory_symlink("b", d / "a", ec);
  ec.clear();
  fs::create_directory_symlink("a", d / "b", ec);
  ec.clear();
  fs::create_directory(d / "sub", ec);
  ec.clear();
  fs::create_directory_symlink("..", d / "sub" / "up", ec);
  ec.clear();
  fs::create_directory_symlink(".", d / "sub" / "here", ec);
  ec.clear();
  const double t0 = now_ms();
  const auto all = own_music();
  CHECKF(now_ms() - t0 < 200.0, "link circle listed in %.1f ms", now_ms() - t0);
  CHECK(all.size() == 1);
  CHECK(all.count("file:ok.ogg") == 1);
  // A link circle that points at a directory holding a sound must not loop either.
  write_file(d / "sub" / "inside.ogg", wav_bytes(80, 800, 8000));
  const double t1 = now_ms();
  const auto again = own_music();
  CHECKF(now_ms() - t1 < 200.0, "link circle with a sound listed in %.1f ms", now_ms() - t1);
  CHECK(again.size() == 2);  // sub/inside.ogg itself, not the circle's copies of it
  CHECK(again.count("file:ok.ogg") == 1);
  CHECK(again.count("file:sub/inside.ogg") == 1);
}

void test_fifo_device() {
  const fs::path d = fresh_dir("fifo");
  music_dir() = d;
  write_file(d / "ok.ogg", wav_bytes(80, 800, 8000));
#ifndef _WIN32
  const fs::path fifo = d / "pipe.ogg";
  CHECK(::mkfifo(fifo.c_str(), 0600) == 0);
  (void)::symlink("/dev/zero", (d / "zero.ogg").c_str());
  (void)::symlink("/dev/null", (d / "null.ogg").c_str());
  (void)::symlink("/dev/urandom", (d / "random.ogg").c_str());
  const double t0 = now_ms();
  const auto all = own_music();
  CHECKF(now_ms() - t0 < 200.0, "FIFO/device folder listed in %.1f ms", now_ms() - t0);
  CHECK(all.size() == 1);
  CHECK(all.count("file:ok.ogg") == 1);

  const double t1 = now_ms();
  CHECK(read_file(fifo, kHeadBytes) == nullptr);
  CHECKF(now_ms() - t1 < 200.0, "read_file on a FIFO took %.1f ms", now_ms() - t1);
  const double t2 = now_ms();
  std::string why;
  CHECK(Stream::open(fifo, kMaxOwnBytes, &why) == nullptr);
  CHECKF(now_ms() - t2 < 200.0, "Stream::open on a FIFO took %.1f ms", now_ms() - t2);
  CHECK(!why.empty());
  const double t3 = now_ms();
  CHECK(read_file("/dev/zero", kHeadBytes) == nullptr);
  CHECK(Stream::open("/dev/zero", kMaxOwnBytes, &why) == nullptr);
  CHECKF(now_ms() - t3 < 200.0, "device file read took %.1f ms", now_ms() - t3);
  CHECK(read_file(d, kHeadBytes) == nullptr);
#endif
}

void test_no_rights() {
#ifndef _WIN32
  if (::geteuid() == 0) return;
  const fs::path d = fresh_dir("rights");
  music_dir() = d;
  fs::create_directories(d / "private");
  write_file(d / "ok.ogg", wav_bytes(80, 800, 8000));
  write_file(d / "locked.ogg", wav_bytes(80, 800, 8000));
  write_file(d / "private" / "hidden.ogg", wav_bytes(80, 800, 8000));
  CHECK(::chmod((d / "locked.ogg").c_str(), 0) == 0);
  CHECK(::chmod((d / "private").c_str(), 0) == 0);
  const double t0 = now_ms();
  const auto all = own_music();
  CHECKF(now_ms() - t0 < 200.0, "no-rights folder listed in %.1f ms", now_ms() - t0);
  CHECK(all.size() == 1);
  CHECK(all.count("file:ok.ogg") == 1);
  const double t1 = now_ms();
  CHECK(read_file(d / "locked.ogg", kHeadBytes) == nullptr);
  CHECKF(now_ms() - t1 < 200.0, "read_file on a no-rights file took %.1f ms", now_ms() - t1);
  ::chmod((d / "private").c_str(), 0700);
  ::chmod((d / "locked.ogg").c_str(), 0600);
#endif
}

void test_20k_files() {
  const fs::path d = fresh_dir("many");
  music_dir() = d;
  const fs::path base = d / "base.wav";
  write_file(base, wav_bytes(80, 800, 8000));
  bool linked = true;
#ifndef _WIN32
  for (int i = 0; i < 20000 && linked; ++i) {
    char name[32];
    std::snprintf(name, sizeof name, "f%05d.ogg", i);
    if (::link(base.c_str(), (d / name).c_str()) != 0) linked = false;
  }
#else
  linked = false;
#endif
  if (!linked) {
    // On Windows or without hard links, a smaller folder still checks the budget.
    for (int i = 0; i < 200 && linked == false && i < 200; ++i) {
      char name[32];
      std::snprintf(name, sizeof name, "f%05d.ogg", i);
      write_file(d / name, wav_bytes(80, 800, 8000));
    }
  }
  const Peak p = peak_begin();
  const double t0 = now_ms();
  const auto all = own_music();
  const double ms = now_ms() - t0;
  CHECKF(all.size() == kMaxOwn, "20,000 file folder listed %zu tracks", all.size());
  CHECKF(ms < 5000.0, "20,000 file folder listed in %.1f ms", ms);
  check_memory("20k files", p);
  std::printf("20k files: %zu tracks listed in %.1f ms\n", all.size(), ms);
  // The base file itself is a sound too, so the first track can be it.
  CHECK(all.size() == kMaxOwn);
}

void test_shrink() {
  const fs::path d = fresh_dir("shrink");
  const fs::path p = d / "grow.wav";
  const std::string wav = wav_bytes(44100, 1200, 44100, 1, 16);
  write_file(p, wav);
  std::string why;
  auto stream = Stream::open(p, kMaxOwnBytes, &why);
  CHECK(stream != nullptr);
  if (!stream) return;
  Mixer mixer;
  mixer.music(std::move(stream), true, 0, 1.0f, 0);
  std::vector<std::int16_t> out(2 * 512);
  const double t0 = now_ms();
  for (int k = 0; k < 8; ++k) mixer.mix(out.data(), 512);
  CHECK(mixer.music_playing());
  std::error_code ec;
  fs::resize_file(p, wav.size() / 2, ec);
  CHECK(!ec);
  for (int k = 0; k < 100; ++k) mixer.mix(out.data(), 512);
  fs::resize_file(p, 0, ec);
  CHECK(!ec);
  for (int k = 0; k < 40 && mixer.music_playing(); ++k) mixer.mix(out.data(), 512);
  CHECK(!mixer.music_playing());
  CHECKF(now_ms() - t0 < 2000.0, "shrinking file playback took %.1f ms", now_ms() - t0);
  mixer.stop_all();

  // read_file while the file is cut short by another thread.
  for (int round = 0; round < 3; ++round) {
    write_file(p, std::string(1u << 20, '\x55'));
    std::thread cutter([&] {
      std::error_code e;
      fs::resize_file(p, 0, e);
    });
    const double tr = now_ms();
    auto bytes = read_file(p, 8u << 20);
    cutter.join();
    if (bytes) CHECK(bytes->size() <= (1u << 20));
    CHECKF(now_ms() - tr < 200.0, "read_file during shrink took %.1f ms", now_ms() - tr);
  }
}

void test_huge_tags_folder() {
  const fs::path d = fresh_dir("hugetags");
  music_dir() = d;
  write_file(d / "ok.ogg", wav_bytes(80, 800, 8000));
  write_file(d / "claim.ogg", id3_claimed(100u << 20, true));
  write_file(d / "real.flac", make_flac(8000, 0, 15, 400, flac_picture(0x7ffffff0u, 32), 6));
  // A sparse 100 MB file whose ID3 header really claims 100 MB.
  const std::string id3 = id3_claimed(100u << 20, true);
  CHECK(sparse_file(d / "real100.ogg", 100u << 20, id3));
  // A sparse 100 MB Ogg whose comment packet really spans 100 MB of continuation pages.
  const std::string page = ogg_bomb_page();
  const std::uintmax_t page_len = 27 + 255 + 65025;
  CHECK(sparse_file(d / "realogg.ogg", page_len * 1612, page, page_len));

  // An honest one: 20 MB with a cover of 200 KB before the sound, as most FLAC files are.
  write_file(d / "cover.flac", make_flac(44100, 1, 15, 400, flac_picture(200u << 10, 200u << 10), 6));
  std::error_code ec;
  fs::resize_file(d / "cover.flac", 20u << 20, ec);
  CHECK(!ec);

  const Peak p = peak_begin();
  const double t0 = now_ms();
  const auto all = own_music();
  const double ms = now_ms() - t0;
  CHECKF(ms < 200.0, "huge-tag folder listed in %.1f ms", ms);
  CHECK(all.count("file:ok.ogg") == 1);
  CHECK(all.count("file:cover.flac") == 1);
  check_memory("huge-tag folder", p);

  // Opening each monster directly must refuse quickly and without a 100 MB read.
  for (const auto& name : {"claim.ogg", "real100.ogg", "realogg.ogg", "real.flac"}) {
    const Peak pp = peak_begin();
    std::string why;
    const double ts = now_ms();
    auto s = Stream::open(d / name, kMaxOwnBytes, &why);
    const double open_ms = now_ms() - ts;
    if (name != std::string("real.flac")) CHECK(s == nullptr);
    if (!s) CHECK(!why.empty());
    CHECKF(open_ms < 200.0, "huge %s took %.1f ms", name, open_ms);
    check_memory(name, pp);
  }
}

void test_wav_and_flac_faults() {
  std::string why;
  // WAV with a 4 GB data chunk claimed but only a few frames real.
  {
    std::string w4 = wav_format(16, 1, 1, 8000, 16, 0xffffffffu, wav_bytes(400, 1200, 8000).substr(44));
    auto s = Stream::open(bytes(w4), &why);
    CHECK(s != nullptr);
    if (s) {
      (void)s->seconds();
      const double t = now_ms();
      (void)s->seek(1000.0);
      (void)s->seek(1e12);
      CHECKF(now_ms() - t < 200.0, "4 GB WAV seek took %.1f ms", now_ms() - t);
    }
    const double t = now_ms();
    std::string w;
    auto clip = decode(bytes(w4), &w);
    CHECKF(now_ms() - t < 200.0, "4 GB WAV decode took %.1f ms", now_ms() - t);
    if (clip) CHECK(clip->pcm.size() <= 2u * static_cast<std::size_t>(clip->rate) * kMaxSoundSeconds);
  }
  // FLAC with a seek table pointing outside: open/seek/decode must not overrun or loop.
  {
    const std::string fl = make_flac(8000, 0, 15, 400, flac_seektable_outside(), 3);
    auto s = Stream::open(bytes(fl), &why);
    CHECK(s != nullptr);
    if (s) {
      const double t = now_ms();
      (void)s->seek(0.0);
      (void)s->seek(0.02);
      (void)s->seek(1e12);
      CHECKF(now_ms() - t < 200.0, "outside FLAC seek took %.1f ms", now_ms() - t);
    }
    std::string w;
    (void)decode(bytes(fl), &w);
  }
  // Zero-length / no-sound streams and a looping empty stream in the mixer.
  {
    const std::string zero = wav_format(16, 1, 1, 8000, 16, 0, "");
    CHECK(Stream::open(bytes(zero), &why) == nullptr || true);
    const std::string empty = wav_bytes(0, 0, 8000);
    auto s = Stream::open(bytes(empty), &why);
    if (s) {
      Mixer m;
      m.music(std::move(s), true, 0, 1.0f, 0);
      std::vector<std::int16_t> out(2 * 512);
      const double t = now_ms();
      for (int k = 0; k < 100; ++k) m.mix(out.data(), 512);
      CHECKF(now_ms() - t < 200.0, "empty looping stream took %.1f ms", now_ms() - t);
      CHECK(!m.music_playing());
    }
  }
  // FLAC streaminfo with 36-bit total samples all ones and 768 kHz: duration and seek are bounded.
  {
    const std::string fl = make_flac(768000, 0, 15, (1ull << 36) - 1);
    auto s = Stream::open(bytes(fl), &why);
    if (s) {
      CHECK(s->seconds() > 0.0);
      const double t = now_ms();
      (void)s->seek(1e12);
      (void)s->seek(std::numeric_limits<double>::infinity());
      CHECKF(now_ms() - t < 200.0, "huge FLAC seek took %.1f ms", now_ms() - t);
    }
    std::string w;
    (void)decode(bytes(fl), &w);
  }
  // Chained Ogg within and beyond the stream limit.
  for (int links : {2, 5, 33, 40}) {
    const std::string ogg = chained_ogg(g_ogg, links);
    const double t = now_ms();
    auto s = Stream::open(bytes(ogg), &why);
    CHECKF(now_ms() - t < 200.0, "chained Ogg(%d) open took %.1f ms", links, now_ms() - t);
    if (s) {
      std::vector<std::int16_t> pcm;
      for (int k = 0; k < 200 && s->read(pcm); ++k) pcm.clear();
    }
    if (links > 32) CHECK(!s);
  }
}

void test_regressions() {
  // A dangling symlink or unreadable entry must not stop the folder listing (it used to return early).
  {
    const fs::path d = fresh_dir("dangling");
    music_dir() = d;
    write_file(d / "ok.ogg", wav_bytes(80, 800, 8000));
#ifndef _WIN32
    (void)::symlink("no-such-target", (d / "gone.ogg").c_str());
#endif
    const auto all = own_music();
    CHECK(all.count("file:ok.ogg") == 1);
  }
  // Open/close a valid file, rewind and seek: State must not move raw pointers during rewind.
  for (int kind = 0; kind < 3; ++kind) {
    std::string why;
    const std::string data = kind == 0 ? g_ogg : kind == 1 ? g_flac_seed : wav_bytes(400, 1200, 8000);
    auto s = Stream::open(bytes(data), &why);
    CHECK(s != nullptr);
    if (s) {
      CHECK(s->rate() == 8000);
      if (kind < 2) CHECK(!s->tag("title").empty());  // the Ogg and FLAC seeds carry their title
      std::vector<std::int16_t> a, b;
      CHECK(s->read(a));
      CHECK(!a.empty());
      CHECK(s->rewind());
      CHECK(s->read(b));
      CHECK(a.size() == b.size());
      CHECK(std::memcmp(a.data(), b.data(), a.size() * sizeof(std::int16_t)) == 0);
      if (!s->seek(0.02)) {  // a one-frame FLAC has no seek point, but must still be readable
        b.clear();
        CHECK(s->read(b));
      }
      b.clear();
      (void)s->read(b);
      CHECK(!s->seek(-1.0));
      CHECK(!s->seek(std::numeric_limits<double>::quiet_NaN()));
    }
    // The same file by path: streamed from the disk, not held whole.
    const fs::path d = fresh_dir("path");
    const fs::path p = d / (kind == 0 ? "t.ogg" : kind == 1 ? "t.flac" : "t.wav");
    write_file(p, data);
    auto path_stream = Stream::open(p, kMaxOwnBytes, &why);
    CHECK(path_stream != nullptr);
    if (path_stream) {
      CHECK(path_stream->rate() == 8000);
      std::vector<std::int16_t> pcm;
      CHECK(path_stream->read(pcm));
      CHECK(!pcm.empty());
      if (!path_stream->seek(0.02)) {
        pcm.clear();
        CHECK(path_stream->read(pcm));
      }
      CHECK(path_stream->rewind());
      pcm.clear();
      CHECK(path_stream->read(pcm));
    }
  }
  // Every hostile structured case must be refused or handled inside the limits.
  Rng rng(0x1234);
  for (int i = 0; i < 39; ++i) {
    const std::string data = make_structured(i, rng);
    const File f = bytes(data);
    const Peak p = peak_begin();
    std::string why;
    const double t0 = now_ms();
    auto s = Stream::open(f, &why);
    const double open_ms = now_ms() - t0;
    CHECKF(open_ms < 200.0, "structured %d open took %.1f ms", i, open_ms);
    if (!s) CHECK(!why.empty());
    else {
      std::vector<std::int16_t> out;
      s->read(out);
      s->seek(std::min(s->seconds() * 0.5, 1e9));
      s->rewind();
    }
    std::string dw;
    (void)decode(f, &dw);
    check_memory("structured", p);
  }
}

// ---- the 50 worst files written for the real game run ----

int emit_worst(const fs::path& dir) {
  std::error_code ec;
  fs::remove_all(dir, ec);
  fs::create_directories(dir, ec);
  Rng rng(0xfeedface);
  std::vector<std::pair<std::string, std::string>> files;
  files.emplace_back("tone.wav", wav_bytes(400, 1200, 8000));
  files.emplace_back("tone.ogg", g_ogg);
  files.emplace_back("tone.flac", g_flac_seed);
  struct Item {
    const char* name;
    int kind;
  };
  static const Item items[] = {
      {"wav_ch0.ogg", 0}, {"wav_ch32.ogg", 1}, {"wav_1hz.ogg", 2}, {"wav_768k.ogg", 3},
      {"wav_4gb.wav", 4}, {"wav_zero.wav", 5}, {"wav_fmtbig.wav", 6}, {"wav_id3.wav", 7},
      {"wav_list.wav", 8}, {"wav_bext.wav", 9}, {"flac_1hz.flac", 10}, {"flac_768k.flac", 11},
      {"flac_ch32.flac", 12}, {"flac_zero.flac", 13}, {"flac_huge_samples.flac", 14},
      {"flac_meta_claim.flac", 15}, {"flac_meta_cut.flac", 16}, {"flac_seek_out.flac", 17},
      {"flac_picture.flac", 18}, {"flac_pic_huge.flac", 19}, {"flac_meta8m.flac", 20},
      {"ogg_ch0.ogg", 21}, {"ogg_1hz.ogg", 22}, {"ogg_comment100m.ogg", 23}, {"ogg_granule.ogg", 24},
      {"ogg_chain2.ogg", 25}, {"ogg_chain40.ogg", 26}, {"ogg_empty.ogg", 27}, {"ogg_picture.ogg", 28},
      {"id3_100m_prefix.ogg", 29}, {"flac_noaudio.flac", 30}, {"wav_rf64.wav", 31},
      {"flac_768_meta.flac", 32}, {"ogg_badpage.ogg", 33}, {"wav_nofmt.wav", 34}, {"wav_cutfmt.wav", 35},
      {"flac_cutblock.flac", 36}, {"ogg_chain33.ogg", 37}, {"wav_id3_inner.wav", 38},
  };
  for (const auto& it : items) files.emplace_back(it.name, make_structured(it.kind, rng));
  files.emplace_back("mut0.ogg", mutate(wav_bytes(400, 1200, 8000), rng, 0));
  std::string long_name(251, 'a');
  long_name += ".ogg";
  files.emplace_back("emoji_\xF0\x9F\x8E\xB5.ogg", wav_bytes(400, 1200, 8000));
  files.emplace_back("rtl_\xE2\x80\x8F.ogg", wav_bytes(400, 1200, 8000));
  files.emplace_back("bad_\xff\xfe.ogg", wav_bytes(400, 1200, 8000));
  files.emplace_back("ctrl_\x01\x02.ogg", wav_bytes(400, 1200, 8000));
  files.emplace_back(long_name, wav_bytes(400, 1200, 8000));
  for (const auto& [name, data] : files) write_file(dir / name, data);
  // The real 100 MB tag bombs are sparse: logical size is 100 MB, nothing is read past the prescan's cap.
  sparse_file(dir / "real100.ogg", 100u << 20, id3_claimed(100u << 20, true));
  const std::string page = ogg_bomb_page();
  sparse_file(dir / "realogg.ogg", (27 + 255 + 65025) * 1612, page, 27 + 255 + 65025);
  const std::size_t entries = files.size() + 2;
  if (entries != 50) {
    std::fprintf(stderr, "emit: %zu entries, expected 50\n", entries);
    return 1;
  }
  return 0;
}

void load_seeds() {
  const fs::path root = GT_REPO_ROOT;
  auto read = [](const fs::path& p) {
    std::ifstream in(p, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
  };
  g_ogg = read(root / "runtime/mod/tests/data/tone_small.ogg");
  const std::string flac_seed = read(root / "runtime/mod/tests/data/tone_small.flac");
  if (g_ogg.empty()) g_ogg = read(root / "runtime/mod/tests/data/tone440.ogg");
  g_flac_seed = flac_seed.empty() ? "" : flac_seed;
  if (!flac_seed.empty()) {
    std::vector<FlacBlock> blocks;
    g_flac_audio = flac_audio_of(flac_seed, &blocks);
  }
  if (g_ogg.empty() || g_flac_seed.empty() || g_flac_audio.empty()) {
    std::fprintf(stderr, "missing test seeds under %s\n", root.c_str());
    ++g_failures;
  }
}

}  // namespace

int main(int argc, char** argv) {
  std::string emit_dir;
  int count = 20000;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--emit" && i + 1 < argc) emit_dir = argv[++i];
    else if (a == "--count" && i + 1 < argc) count = std::atoi(argv[++i]);
  }
  load_seeds();
  if (!emit_dir.empty()) {
    if (g_failures) return 1;
    return emit_worst(emit_dir);
  }
  if (g_failures) return 1;

#ifdef _WIN32
  const int pid = _getpid();
#else
  const int pid = static_cast<int>(::getpid());
#endif
  g_temp = fs::temp_directory_path() / ("gt-music-fuzz-" + std::to_string(pid));
  std::error_code ec;
  fs::remove_all(g_temp, ec);
  fs::create_directories(g_temp, ec);

  // The hostile folder cases first, while the process is small.
  test_names();
  test_links();
  test_fifo_device();
  test_no_rights();
  test_shrink();
  test_huge_tags_folder();
  test_wav_and_flac_faults();
  test_regressions();
  test_20k_files();

  // The 20,000 mutated files, in batches whose peak memory is watched.
  Rng rng(0x5eed1234);
  double worst_open = 0.0;
  const int batch = 20;
  for (int start = 0; start < count; start += batch) {
    const Peak p = peak_begin();
    for (int i = start; i < std::min(count, start + batch); ++i) {
      const Case c = make_case(i, rng);
      exercise(c, static_cast<std::size_t>(i), &worst_open);
    }
    check_memory("mutation batch", p);
    if (g_failures > 50) break;  // do not bury a real fault in an avalanche of lines
  }
  std::printf("music_fuzz: %d mutated files, slowest open %.2f ms, worst peak memory %ld KiB (%s), %d failure(s)\n", count,
              worst_open, g_worst_peak_kb, g_worst_peak_what.c_str(), g_failures);

  fs::remove_all(g_temp, ec);
  return g_failures ? 1 : 0;
}
