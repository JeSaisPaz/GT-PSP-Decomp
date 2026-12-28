#include "mod/replace.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <memory>
#include <system_error>

#include "core/core.hpp"
#include "mod/pictures.hpp"
#include "mod/sound_files.hpp"
#include "mod/sound_mixer.hpp"
#include "mod/sound_packages.hpp"

namespace gt::mod {
namespace {

namespace fs = std::filesystem;

std::string lower(std::string s) {
  for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return s;
}

std::string utf8(const fs::path& path) {
  const std::u8string s = path.u8string();
  return {s.begin(), s.end()};
}

// The files of `dir`, by name.
std::vector<fs::path> files_in(const fs::path& dir) {
  std::vector<fs::path> files;
  std::error_code ec;
  for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) files.push_back(it->path());
  std::sort(files.begin(), files.end());
  return files;
}

// Why the file is not taken as a picture for one of the game's; "" when it is.
std::string refused_picture(const fs::path& file) {
  std::error_code ec;
  if (fs::file_size(file, ec) > kReplacePictureBytes || ec) return "is larger than 8 MiB or cannot be read";
  std::uint8_t head[33];
  if (!std::ifstream(file, std::ios::binary).read(reinterpret_cast<char*>(head), sizeof head)) return "is no PNG file";
  std::uint32_t width = 0, height = 0;
  std::string why;
  return gt::ge::png_header(head, width, height, &why) ? "" : "cannot be used: " + why;
}

// The game's sounds a mod may replace, by the names of gtts:sound, and where the game keeps their samples: waves of
// its SGD banks (seen at __sceSasSetVoice while it plays them; a stereo sound has two). Its "return" makes none.
struct Effect {
  const char* name;
  const char* bank;
  int waves[2];  // -1: none
};
constexpr const char* kMenuBank = "sound_gt/se/gtpspsys.sgd";
constexpr const char* kRaceBank = "sound_gt/se/gtpsp_race.sgd";
constexpr Effect kEffects[] = {
    {"ok", kMenuBank, {2, 3}},        {"cancel", kMenuBank, {5, -1}},     {"cursor", kMenuBank, {4, -1}},
    {"start", kMenuBank, {0, 1}},     {"coin", kMenuBank, {7, -1}},       {"count_s", kRaceBank, {14, 15}},
    {"count_d", kRaceBank, {12, 13}},
};

// The sample of wave `index` of a bank: "SGXD", then chunks; WAVE has 56-byte records after its count, with the
// sample's size and its offset in the data, which begins where the header's third word says.
std::vector<std::uint8_t> wave(const std::vector<std::uint8_t>& bank, int index) {
  const auto word = [&](std::size_t at) {
    std::uint32_t v = 0;
    if (at + 4 <= bank.size()) std::memcpy(&v, &bank[at], 4);
    return v;
  };
  const std::uint64_t data = word(8);
  for (std::size_t at = 16; at + 16 <= bank.size(); at += 8 + word(at + 4)) {
    if (std::memcmp(&bank[at], "WAVE", 4) != 0) continue;
    if (index < 0 || static_cast<std::uint32_t>(index) >= word(at + 12)) break;
    const std::size_t record = at + 16 + 56 * static_cast<std::size_t>(index);
    const std::uint64_t size = word(record + 44), offset = data + word(record + 48);
    if (size == 0 || offset + size > bank.size()) break;
    return {bank.begin() + static_cast<std::ptrdiff_t>(offset), bank.begin() + static_cast<std::ptrdiff_t>(offset + size)};
  }
  return {};
}

// A mod's music in the place of one of the game's, at 44.1 kHz.
class Track final : public gt::hle::Pcm {
 public:
  Track(std::unique_ptr<gt::sound::Stream> stream, std::uint32_t samples)
      : stream_(std::move(stream)), samples_(samples), step_(stream_->rate() / double{gt::sound::kRate}) {}
  std::uint32_t samples() const override { return samples_; }
  void read(std::int16_t* out, std::uint32_t frames) override {
    for (std::uint32_t i = 0; i < frames; ++i, out += 2, at_ += step_) {
      while (static_cast<std::size_t>(at_) + 2 > window_.size() / 2 && !ended_) ended_ = !stream_->read(window_);
      const auto from = static_cast<std::size_t>(at_), next = from + 1;
      const double part = at_ - static_cast<double>(from);
      for (std::size_t c = 0; c < 2; ++c) {
        const double a = from < window_.size() / 2 ? window_[2 * from + c] : 0, b = next < window_.size() / 2 ? window_[2 * next + c] : a;
        out[c] = static_cast<std::int16_t>(std::lrint(a + (b - a) * part));
      }
    }
    // What lies behind is not needed again.
    const std::size_t done = std::min(static_cast<std::size_t>(at_), window_.size() / 2);
    window_.erase(window_.begin(), window_.begin() + static_cast<std::ptrdiff_t>(2 * done));
    at_ -= static_cast<double>(done);
  }
  void rewind() override {
    ended_ = !stream_->rewind();
    window_.clear();
    at_ = 0;
  }

 private:
  std::unique_ptr<gt::sound::Stream> stream_;
  std::uint32_t samples_;
  double step_, at_ = 0;  // source samples per one of ours, and where the next lies in window_
  std::vector<std::int16_t> window_;
  bool ended_ = false;
};

struct Sample {
  std::vector<std::uint8_t> original;
  std::shared_ptr<const gt::sound::Clip> clip;
  std::string name;
  std::uint64_t heard = 0;  // when it last began
};
struct Music {
  std::vector<std::uint8_t> head;  // of the game's file
  fs::path file;
  std::string name;
};

std::vector<Sample> g_samples;
std::vector<Music> g_music;
std::map<std::string, fs::path> g_tracks;  // by the game's file

}  // namespace

std::vector<gt::ge::Replacement>& replaced_pictures() {
  static std::vector<gt::ge::Replacement> pictures;
  return pictures;
}

Replaced find_replacements(const std::vector<ProfileMod>& mods, const std::function<void(const std::string&)>& log) {
  std::map<std::string, std::pair<fs::path, std::string>> pictures, sounds;  // by key or name: file and mod
  for (const ProfileMod& mod : mods) {
    std::size_t taken = 0;
    std::map<std::string, std::size_t> over;  // how many of each earlier mod's
    const auto take = [&](auto& into, const std::string& key, const fs::path& file) {
      auto& slot = into[key];
      if (!slot.second.empty() && slot.second != mod.id) ++over[slot.second];
      slot = {file, mod.id};
    };
    for (const fs::path& file : files_in(fs::path(mod.path) / "pictures" / "replace")) {
      if (lower(utf8(file.extension())) != ".png") continue;
      std::string why = refused_picture(file);
      if (why.empty() && taken == kModPictures) why = "is one more than the " + std::to_string(kModPictures) + " a mod may replace";
      if (why.empty()) {
        const std::string key = lower(utf8(file.stem()));
        take(pictures, key, file);
        ++taken;
        // A palette's name without a size stands for every size: an earlier mod's files of single sizes give way.
        if (key.starts_with("p-") && std::count(key.begin(), key.end(), '-') == 2) {
          const std::string sized = key + '-';
          for (auto it = pictures.lower_bound(sized); it != pictures.end() && it->first.starts_with(sized);) {
            if (it->second.second == mod.id) {
              ++it;
              continue;
            }
            ++over[it->second.second];
            it = pictures.erase(it);
          }
        }
      } else {
        log("[mods] " + mod.id + ": pictures/replace/" + utf8(file.filename()) + " skipped: it " + why);
      }
    }
    for (const fs::path& file : files_in(fs::path(mod.path) / "sounds" / "replace")) {
      const std::string kind = lower(utf8(file.extension())), name = utf8(file.stem());
      if (kind != ".ogg" && kind != ".wav") continue;
      std::error_code ec;
      if (fs::file_size(file, ec) > gt::sound::kMaxFileBytes || ec)
        log("[mods] " + mod.id + ": sounds/replace/" + utf8(file.filename()) + " skipped: it is larger than 16 MiB or cannot be read");
      else
        take(sounds, name, file);
    }
    if (taken != 0) log("[mods] " + mod.id + " replaces " + std::to_string(taken) + " of the game's pictures");
    for (const auto& [other, count] : over)
      log("[mods] " + mod.id + " wins over " + other + " for " + std::to_string(count) + " pictures and sounds");
  }
  Replaced out;
  out.pictures.reserve(pictures.size());
  for (const auto& [key, at] : pictures) out.pictures.push_back({key, at.first});
  for (const auto& [name, at] : sounds) out.sounds.emplace(name, at.first);
  return out;
}

void replace_sounds(const std::map<std::string, fs::path>& sounds, const std::function<void(const std::string&)>& log) {
  g_samples.clear();  // of before a reload: the hooks find nothing of it any more
  g_music.clear();
  g_tracks.clear();
  if (sounds.empty() || !gt::sound::disc()) return;
  std::map<std::string, std::vector<std::uint8_t>> banks;
  for (const auto& [name, file] : sounds) {
    const std::string what = "[mods] sounds/replace/" + utf8(file.filename()) + " ";
    const auto effect = std::find_if(std::begin(kEffects), std::end(kEffects), [&](const Effect& e) { return name == e.name; });
    if (effect != std::end(kEffects)) {
      std::string why = "is longer than 60 seconds or cannot be decoded";
      const auto bytes = gt::sound::read_file(file, gt::sound::kMaxFileBytes);
      const auto clip = bytes ? gt::sound::decode(bytes, &why) : nullptr;
      if (!clip) {
        log(what + "skipped: it " + why);
        continue;
      }
      auto& bank = banks[effect->bank];
      if (bank.empty()) gt::sound::disc()(effect->bank, &bank);
      for (const int index : effect->waves)
        if (auto original = wave(bank, index); !original.empty()) g_samples.push_back({std::move(original), clip, name});
      log(what + "replaces the game's sound " + name);
      continue;
    }
    // "menu-0" is the track "menu:0".
    std::string track = name;
    if (const std::size_t dash = track.rfind('-'); dash != std::string::npos) track[dash] = ':';
    const auto known = gt::sound::game_tracks().find(track);
    std::vector<std::uint8_t> original;
    std::string why;
    if (known == gt::sound::game_tracks().end() || !gt::sound::disc()(known->second, &original)) {
      log(what + "skipped: the game has no sound or music of this name");
    } else if (const auto stream = gt::sound::Stream::open(file, gt::sound::kMaxFileBytes, &why); !stream || stream->seconds() <= 0) {
      log(what + "skipped: it cannot be played" + (why.empty() ? "" : ": " + why));
    } else {
      original.resize(std::min<std::size_t>(original.size(), 4096));
      g_music.push_back({std::move(original), file, name});
      g_tracks[known->second] = file;
      log(what + "replaces the game's music " + track);
    }
  }
  static bool effects_hooked = false;  // the mix hook chains: once only
  if (!g_samples.empty() && !effects_hooked) {
    effects_hooked = true;
    static gt::sound::Mixer mixer;
    gt::core::g_audio_mix_hook = [before = gt::core::g_audio_mix_hook](std::int16_t* out, std::uint32_t frames) {
      if (before) before(out, frames);
      mixer.mix(out, frames);
    };
    gt::core::g_sample_hook = [](const std::uint8_t* sample, std::uint32_t size, std::int32_t left, std::int32_t right) {
      for (Sample& s : g_samples) {
        if (s.original.size() != size || std::memcmp(s.original.data(), sample, size) != 0) continue;
        // The two sides of a stereo sound begin together; one of ours for both.
        const std::uint64_t now = gt::core::virtual_time_us() + 1;
        bool begun = false;
        for (const Sample& other : g_samples) begun = begun || (other.name == s.name && other.heard != 0 && now - other.heard < 30000);
        s.heard = now;
        if (!begun) mixer.play(s.clip, std::min(1.0f, static_cast<float>(std::max(std::abs(left), std::abs(right))) / 0x1000), -1);
        return true;
      }
      return false;
    };
  }
  if (!g_music.empty()) {
    gt::core::g_music_hook = [log](const std::uint8_t* head, std::uint32_t size) -> std::unique_ptr<gt::hle::Pcm> {
      for (const Music& m : g_music) {
        if (std::memcmp(m.head.data(), head, std::min<std::size_t>(size, m.head.size())) != 0) continue;
        std::string why;
        auto stream = gt::sound::Stream::open(m.file, gt::sound::kMaxFileBytes, &why);
        const double seconds = stream ? stream->seconds() : 0;
        if (seconds <= 0) return nullptr;
        log("[mods] music: " + m.name + " of a mod");
        return std::make_unique<Track>(std::move(stream), std::max(1u, static_cast<std::uint32_t>(seconds * gt::sound::kRate)));
      }
      return nullptr;
    };
  }
}

const fs::path* replaced_track(const std::string& file) {
  const auto at = g_tracks.find(file);
  return at != g_tracks.end() ? &at->second : nullptr;
}

}  // namespace gt::mod
