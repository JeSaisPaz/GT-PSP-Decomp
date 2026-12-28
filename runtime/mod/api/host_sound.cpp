// gtts:sound's host functions: mods' own sounds and all music through the mixer (mod/sound_mixer.hpp), and which
// music the mods want. The game's effects are played by the library's script (gtts/sound.ts).
#include "mod/api/gtts_host.hpp"
#include "mod/replace.hpp"
#include "mod/sound_files.hpp"
#include "mod/sound_mixer.hpp"
#include "mod/sound_packages.hpp"

#include "core/core.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <map>
#include <numbers>
#include <thread>

namespace gt::sound {

// Its library of music on the disc, sound_gt/library/bgm.lib, has 48-byte entries with the file of each and a table
// of groups that list entries.
const std::map<std::string, std::string>& game_tracks() {
  static const std::map<std::string, std::string> all = [] {
    std::map<std::string, std::string> found;
    std::vector<std::uint8_t> lib;
    if (!gt::sound::disc() || !gt::sound::disc()("sound_gt/library/bgm.lib", &lib)) return found;
    const auto word = [&](std::size_t at) {
      std::uint32_t v = 0;
      if (at + 4 <= lib.size()) std::memcpy(&v, lib.data() + at, 4);
      return v;
    };
    const auto text = [&](std::size_t at) {
      std::string out;
      while (at < lib.size() && lib[at] != 0) out.push_back(static_cast<char>(lib[at++]));
      return out;
    };
    const std::uint32_t entries = word(16), groups = word(20), table = word(28);
    for (std::uint32_t g = 0; g < std::min(groups, 256u); ++g) {
      const std::size_t at = word(table + 4 * g);
      const std::string name = text(word(at));
      for (std::uint32_t k = 0; k < std::min(word(at + 16), entries); ++k) {
        const std::uint32_t entry = word(at + 20 + 4 * k);
        if (entry < entries) found[name + ":" + std::to_string(k)] = "sound_gt/track/" + text(word(0x20 + 48 * entry + 24));
      }
    }
    return found;
  }();
  return all;
}

}  // namespace gt::sound

namespace gt::mod {
namespace {

using gt::sound::Mixer;

constexpr const char* kEffects[] = {"ok", "cancel", "cursor", "start", "return", "coin", "count_s", "count_d"};
constexpr std::size_t kCacheBytes = 64u << 20;  // of decoded sounds

Mixer& mixer() {
  static Mixer m;
  static const bool mixed = [] {  // beside what is mixed already (mod/replace.cpp)
    gt::core::g_audio_mix_hook = [before = gt::core::g_audio_mix_hook](std::int16_t* out, std::uint32_t frames) {
      if (before) before(out, frames);
      m.mix(out, frames);
    };
    return true;
  }();
  return m;
}

// A file of the player's being opened. The disk may be slow (a network drive, a disk that has to spin up), and the
// game must not wait for it: a thread opens the file, then reads it once so that playing it finds it in the cache.
struct Loading {
  std::atomic<bool> done{false};  // the two below are the thread's until it is set
  std::unique_ptr<gt::sound::Stream> stream;
  std::string why;
};

std::shared_ptr<Loading> load(std::filesystem::path path) {
  auto loading = std::make_shared<Loading>();
  std::thread([loading, path = std::move(path)] {
    loading->stream = gt::sound::Stream::open(path, gt::sound::kMaxOwnBytes, &loading->why);
    loading->done.store(true, std::memory_order_release);
    gt::sound::warm(path, gt::sound::kMaxOwnBytes);
  }).detach();
  return loading;
}

// Decoded sounds of mods, and how much they take.
std::map<std::pair<int, std::string>, std::shared_ptr<const gt::sound::Clip>> clips;
std::size_t clip_bytes = 0;

// What each mod asked to hear, the latest last; the last one plays, and when it goes the one before comes back.
struct Music {
  int id = 0, mod = -1;
  std::string track;
  gt::sound::File file;
  std::filesystem::path own_path;  // the player's own file, read from disk as it plays
  std::shared_ptr<Loading> loading;  // of it, until it has started
  bool loop = true, raced = false, paused = false;
  float volume = 1.0f;
  int fade_ms = 0;
};
std::vector<Music> g_music;
int g_ids = 0, g_heard = 0;  // the id of the request that is playing

const char* who(int mod) {
  return mod >= 0 && static_cast<std::size_t>(mod) < host_mods().size() ? host_mods()[static_cast<std::size_t>(mod)].id.c_str() : "?";
}

// Starts what is now last.
void apply(int fade_ms) {
  Music* top = g_music.empty() ? nullptr : &g_music.back();
  if ((top ? top->id : 0) == g_heard) {
    mixer().pause_music(top && top->paused);
    return;
  }
  g_heard = top ? top->id : 0;
  mixer().stop_music(top ? top->fade_ms : fade_ms);
  if (top && !top->own_path.empty())
    top->loading = load(top->own_path);  // frame() starts it
  else if (top)
    if (auto stream = gt::sound::Stream::open(top->file))  // it was opened once already, to check it
      mixer().music(std::move(stream), top->loop, top->fade_ms, top->volume, top->mod);
  mixer().pause_music(top && top->paused);
}

template <class Pred>
void drop(Pred gone, int fade_ms) {
  std::erase_if(g_music, gone);
  apply(fade_ms);
}

// The bytes of `name`, a file of the calling mod's sounds folder.
gt::sound::File read_sound(int mod, const std::string& name, Value& refused) {
  const std::string_view file = std::string_view(name).substr(std::min<std::size_t>(name.size(), 7));
  const bool plain = !file.empty() && file.size() <= 100 && file[0] != '.' && std::all_of(file.begin(), file.end(), [](char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '-';
  });
  if (!name.starts_with("sounds/") || !plain || !(file.ends_with(".ogg") || file.ends_with(".wav"))) {
    refused = failure("invalid_value", "a sound of the mod is \"sounds/<name>.ogg\" or \".wav\"");
    return nullptr;
  }
  const auto package = mod >= 0 && static_cast<std::size_t>(mod) < host_mods().size()
                           ? gt::sound::packages().find(host_mods()[static_cast<std::size_t>(mod)].id)
                           : gt::sound::packages().end();
  if (package == gt::sound::packages().end()) {
    refused = failure("unavailable", "only for a mod");
    return nullptr;
  }
  const auto path = package->second / "sounds" / std::string(file);
  std::error_code ec;
  const auto size = std::filesystem::file_size(path, ec);
  if (ec) {
    refused = failure("not_found", "the mod has no " + name);
    return nullptr;
  }
  if (size > gt::sound::kMaxFileBytes) {
    refused = failure("bad_sound", name + " is larger than 16 MiB");
    return nullptr;
  }
  auto bytes = gt::sound::read_file(path, gt::sound::kMaxFileBytes);
  if (!bytes) {
    refused = failure("not_found", "the mod has no " + name);
    return nullptr;
  }
  return bytes;
}

gt::sound::File game_track(const std::string& track) {
  const auto known = gt::sound::game_tracks().find(track);
  if (known == gt::sound::game_tracks().end()) return nullptr;
  if (const auto* own = replaced_track(known->second))  // a mod's in its place
    if (auto bytes = gt::sound::read_file(*own, gt::sound::kMaxFileBytes)) return bytes;
  auto bytes = std::make_shared<std::vector<std::uint8_t>>();
  if (!gt::sound::disc()(known->second, bytes.get())) return nullptr;
  return bytes;
}

bool listed(const std::string& track) { return track.starts_with("file:"); }

// The player's file with this id. Every track of his starts through here, in a race too: the folder, which may be large
// or far away, is only gone through again when the file was not in it the last time.
std::map<std::string, gt::sound::OwnTrack> g_own;
const gt::sound::OwnTrack* own_track(const std::string& id) {
  if (!g_own.contains(id)) g_own = gt::sound::own_music();
  const auto found = g_own.find(id);
  return found != g_own.end() ? &found->second : nullptr;
}

// A number of 0..`most`, `otherwise` when nil; false for anything else.
bool amount(const Value& value, float most, float otherwise, float& out) {
  const auto n = value.nil() ? std::optional<float>(otherwise) : value.number();
  if (!n || *n < 0.0f || *n > most) return false;
  out = *n;
  return true;
}

Value play(HostContext& c, std::span<const Value> args) {
  const std::string* name = arg(args, 0).text();
  float volume = 1.0f;
  if (name == nullptr) return failure("invalid_value", "name: a text is needed");
  if (!amount(arg(args, 1), 1.0f, 1.0f, volume)) return failure("invalid_value", "volume: a number from 0 to 1 is needed");
  if (!name->starts_with("sounds/")) {
    if (std::find(std::begin(kEffects), std::end(kEffects), *name) == std::end(kEffects))
      return failure("not_found", "the game has no sound of this name");
    return success(0);  // the script plays it
  }
  if (c.mod < 0) return failure("unavailable", "only for a mod");
  std::shared_ptr<const gt::sound::Clip>& cached = clips[{c.mod, *name}];
  std::shared_ptr<const gt::sound::Clip> clip = cached;
  if (!clip) {
    Value refused;
    const gt::sound::File file = read_sound(c.mod, *name, refused);
    std::string why;
    if (file) clip = gt::sound::decode(file, &why);
    if (!clip) {
      clips.erase({c.mod, *name});
      return refused.nil() ? failure("bad_sound", *name + ": " + why) : refused;
    }
    cached = clip;
    clip_bytes += clip->pcm.size() * sizeof(std::int16_t);
    if (clip_bytes > kCacheBytes) {  // voices keep what they are playing
      clips.clear();
      clip_bytes = 0;
    }
  }
  return success(mixer().play(std::move(clip), volume, c.mod));
}

Value stop(HostContext&, std::span<const Value> args) {
  const std::int32_t* id = arg(args, 0).integer();
  if (id == nullptr || *id <= 0) return failure("invalid_value", "id: the number playSound gave is needed; the game's own sounds cannot be stopped");
  if (!mixer().stop(*id)) return failure("not_found", "no such sound is playing");
  return success();
}

// (track, options)
Value music(HostContext& c, std::span<const Value> args) {
  const std::string* track = arg(args, 0).text();
  const Value& options = arg(args, 1);
  if (track == nullptr) return failure("invalid_value", "track: a text is needed");
  if (!options.nil() && options.map() == nullptr && !(options.list() && options.list()->empty()))
    return failure("invalid_value", "options: a map of loop, fadeMs and volume is needed");
  Music m;
  float fade = 0.0f;
  const Value& loop = options["loop"];
  if (!loop.nil() && loop.boolean() == nullptr) return failure("invalid_value", "options.loop: true or false is needed");
  if (!amount(options["fadeMs"], 60000.0f, 0.0f, fade)) return failure("invalid_value", "options.fadeMs: 0 to 60000 is needed");
  if (!amount(options["volume"], 1.0f, 1.0f, m.volume)) return failure("invalid_value", "options.volume: 0 to 1 is needed");
  if (c.mod < 0) return failure("unavailable", "only for a mod");
  Value refused;
  if (track->starts_with("sounds/")) {
    m.file = read_sound(c.mod, *track, refused);
    if (!m.file) return refused;
  } else if (listed(*track)) {
    const auto* own = own_track(*track);
    if (own == nullptr) return failure("not_found", "no such track; see tracks()");
    m.own_path = own->path;
  } else {
    m.file = game_track(*track);
    if (!m.file) return failure("not_found", "the game has no such track; see tracks()");
  }
  // A file of the player's was opened when it was listed; if it no longer opens, its music ends at once.
  std::string why;
  if (m.own_path.empty() && !gt::sound::Stream::open(m.file, &why)) return failure("bad_sound", *track + ": " + why);
  m.id = ++g_ids;
  m.mod = c.mod;
  m.track = *track;
  m.loop = loop.boolean() == nullptr || *loop.boolean();
  m.fade_ms = static_cast<int>(fade);
  std::erase_if(g_music, [&](const Music& old) { return old.mod == c.mod; });
  if (!g_music.empty())
    std::fprintf(stderr, "[mods] %s: its music takes over from %s's\n", who(c.mod), who(g_music.back().mod));
  g_music.push_back(std::move(m));
  apply(0);
  return success();
}

Value stop_music(HostContext& c, std::span<const Value> args) {
  float fade = 0.0f;
  if (!amount(arg(args, 0), 60000.0f, 0.0f, fade)) return failure("invalid_value", "fadeMs: 0 to 60000 is needed");
  if (c.mod < 0) return failure("unavailable", "only for a mod");
  drop([&](const Music& m) { return m.mod == c.mod; }, static_cast<int>(fade));
  return success();
}

Value pause(HostContext& c, std::span<const Value> args) {
  const bool* paused = arg(args, 0).boolean();
  if (paused == nullptr) return failure("invalid_value", "paused: true or false is needed");
  if (c.mod < 0) return failure("unavailable", "only for a mod");
  for (Music& m : g_music)
    if (m.mod == c.mod) {
      m.paused = *paused;
      apply(0);
      return success();
    }
  return failure("not_found", "the mod has no music");
}

// What the mod's music is and where it stands.
Value status(HostContext& c, std::span<const Value>) {
  if (c.mod < 0) return failure("unavailable", "only for a mod");
  for (const Music& m : g_music)
    if (m.mod == c.mod) {
      const bool heard = m.id == g_heard;
      const double position = heard ? mixer().music_position() : 0.0, duration = heard ? mixer().music_seconds() : 0.0;
      return success(Value::Map{{"track", m.track},
                                {"paused", m.paused},
                                {"heard", heard},
                                {"position", static_cast<float>(position)},
                                {"duration", static_cast<float>(duration)}});
    }
  return failure("not_found", "the mod has no music");
}

// Shows the player the folder of his own music in the system's file manager.
Value open_folder(HostContext& c, std::span<const Value>) {
  if (c.mod < 0 || who(c.mod)[0] != '@') return failure("unavailable", "only for the game's own parts");
  std::error_code ec;
  const auto& folder = gt::sound::music_dir();
  std::filesystem::create_directories(folder, ec);
  if (folder.empty() || ec || !gt::core::g_open_url) return failure("unavailable", "the folder cannot be opened");
  std::string url = "file://";
  const std::string path = gt::sound::utf8_path(std::filesystem::absolute(folder, ec));
  if (!path.starts_with('/')) url += '/';  // a drive of Windows
  for (const unsigned char ch : path) {
    if (std::isalnum(ch) || std::strchr("/:-_.~", ch)) url += static_cast<char>(ch);
    else url += '%', url += "0123456789ABCDEF"[ch >> 4], url += "0123456789ABCDEF"[ch & 15];
  }
  if (!gt::core::g_open_url(url.c_str())) return failure("unavailable", "the folder cannot be opened");
  return success();
}

Value own_tracks(HostContext&, std::span<const Value>) {
  Value::List out;
  g_own = gt::sound::own_music();
  for (const auto& [id, own] : g_own)
    out.push_back(Value::Map{{"track", id}, {"title", own.title}, {"artist", own.artist}, {"own", true}});
  return success(std::move(out));
}

Value seek(HostContext& c, std::span<const Value> args) {
  const auto seconds = arg(args, 0).number();
  if (!seconds || !(*seconds >= 0.0f)) return failure("invalid_value", "seconds: a number from 0 up is needed");
  if (c.mod < 0) return failure("unavailable", "only for a mod");
  for (const Music& m : g_music)
    if (m.mod == c.mod) {
      if (m.id != g_heard) return failure("unavailable", "another mod's music is over it");
      mixer().seek_music(std::min(static_cast<double>(*seconds), mixer().music_seconds()));
      return success();
    }
  return failure("not_found", "the mod has no music");
}

// The library's work of a frame, while anything of a mod's is heard. The arguments are the player's volumes for
// sounds in menus, races and replays, then for music. Answers the music to hear now.
Value frame(HostContext& c, std::span<const Value> args) {
  const auto place = static_cast<std::size_t>(c.place);
  float sounds = 1.0f, tracks = 1.0f;
  amount(arg(args, place), 1.0f, 1.0f, sounds);
  amount(arg(args, 3 + place), 1.0f, 1.0f, tracks);
  // The game's own player puts its music out 3 dB over the setting's factor (measured against the track files).
  mixer().set_gains(sounds, tracks * std::numbers::sqrt2_v<float>);
  // Leaving a race ends the music a mod had in it; a part of the game ("@...") looks after its own.
  if (c.place == Place::Menu) drop([](const Music& m) { return m.raced && who(m.mod)[0] != '@'; }, 0);
  else
    for (Music& m : g_music) m.raced = true;
  if (!g_music.empty() && g_heard == g_music.back().id && g_music.back().loading &&
      g_music.back().loading->done.load(std::memory_order_acquire)) {
    Music& m = g_music.back();
    const std::shared_ptr<Loading> loaded = std::move(m.loading);
    if (loaded->stream) {
      mixer().music(std::move(loaded->stream), m.loop, m.fade_ms, m.volume, m.mod);
      mixer().pause_music(m.paused);
    } else {
      std::fprintf(stderr, "[mods] %s: %s: %s\n", who(m.mod), m.track.c_str(), loaded->why.c_str());
      drop([](const Music& gone) { return gone.id == g_heard; }, 0);
    }
  }
  if (!g_music.empty() && g_heard == g_music.back().id && !g_music.back().loading && !mixer().music_playing())
    drop([](const Music& m) { return m.id == g_heard; }, 0);  // without a loop, it has ended
  return Value::Map{{"busy", !g_music.empty() || mixer().voices() > 0}, {"music", !g_music.empty()}};
}

void stopped(int mod) {
  mixer().stop_owner(mod);
  drop([mod](const Music& m) { return m.mod == mod; }, 0);
  // Its files may be others when it is read again (the test connection's reload).
  std::erase_if(clips, [mod](const auto& c) {
    if (c.first.first != mod) return false;
    if (c.second) clip_bytes -= c.second->pcm.size() * sizeof(std::int16_t);
    return true;
  });
}

}  // namespace

void register_sound_host() {
  host_register("sound.play", &play);
  host_register("sound.stop", &stop);
  host_register("sound.music", &music);
  host_register("sound.musicStop", &stop_music);
  host_register("sound.seek", &seek);
  host_register("sound.pause", &pause);
  host_register("sound.status", &status);
  host_register("sound.library", &own_tracks);
  host_register("sound.openFolder", &open_folder);
  host_register("sound.frame", &frame);
  host_on_stop(&stopped);
}

}  // namespace gt::mod
