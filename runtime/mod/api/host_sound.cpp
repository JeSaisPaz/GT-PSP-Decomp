// gtts:sound's host functions: mods' own sounds through the mixer (mod/sound_mixer.hpp), and which music the
// mods want. The game's own effects and tracks are played by the library's script (gtts/sound.ts).
#include "mod/api/gtts_host.hpp"
#include "mod/sound_mixer.hpp"
#include "mod/sound_packages.hpp"

#include "core/core.hpp"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iterator>

namespace gt::mod {
namespace {

using gt::sound::Mixer;

constexpr const char* kEffects[] = {"ok", "cancel", "cursor", "start", "return", "coin", "count_s", "count_d"};
constexpr std::size_t kCacheBytes = 64u << 20;  // of decoded sounds

Mixer& mixer() {
  static Mixer m;
  if (!gt::core::g_audio_mix_hook)
    gt::core::g_audio_mix_hook = [](std::int16_t* out, std::uint32_t frames) { m.mix(out, frames); };
  return m;
}

// What each mod asked to hear, the latest last; the last one plays, and when it goes the one before comes back.
struct Music {
  int id = 0, mod = -1;
  std::string track;
  gt::sound::File file;  // the mod's own; none: a track of the game
  bool loop = true, raced = false;
  float volume = 1.0f;
  int fade_ms = 0;
};
std::vector<Music> g_music;
int g_ids = 0, g_heard = 0;  // the id of the request that is playing

const char* who(int mod) {
  return mod >= 0 && static_cast<std::size_t>(mod) < host_mods().size() ? host_mods()[static_cast<std::size_t>(mod)].id.c_str() : "?";
}

// Starts what is now last; the game's own tracks the script starts when it sees their id.
void apply(int fade_ms) {
  const Music* top = g_music.empty() ? nullptr : &g_music.back();
  if ((top ? top->id : 0) == g_heard) return;
  g_heard = top ? top->id : 0;
  mixer().stop_music(top ? top->fade_ms : fade_ms);
  if (top && top->file)
    if (auto stream = gt::sound::Stream::open(top->file))  // it was opened once already, to check it
      mixer().music(std::move(stream), top->loop, top->fade_ms, top->volume, top->mod);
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
  std::ifstream in(path, std::ios::binary);
  if (ec || !in) {
    refused = failure("not_found", "the mod has no " + name);
    return nullptr;
  }
  if (size > gt::sound::kMaxFileBytes) {
    refused = failure("bad_sound", name + " is larger than 16 MiB");
    return nullptr;
  }
  return std::make_shared<const std::vector<std::uint8_t>>(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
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
  static std::map<std::pair<int, std::string>, std::shared_ptr<const gt::sound::Clip>> clips;
  static std::size_t bytes = 0;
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
    bytes += clip->pcm.size() * sizeof(std::int16_t);
    if (bytes > kCacheBytes) {  // voices keep what they are playing
      clips.clear();
      bytes = 0;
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

// (track, options): the script has checked a track of the game.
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
  if (track->starts_with("sounds/")) {
    Value refused;
    m.file = read_sound(c.mod, *track, refused);
    if (!m.file) return refused;
    std::string why;
    if (!gt::sound::Stream::open(m.file, &why)) return failure("bad_sound", *track + ": " + why);
  }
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

// A track of the game without a loop has ended.
Value ended(HostContext&, std::span<const Value> args) {
  if (const std::int32_t* id = arg(args, 0).integer()) drop([&](const Music& m) { return m.id == *id; }, 0);
  return Value{};
}

// The library's work of a frame, while anything of a mod's is heard. The arguments are the player's volumes for
// sounds in menus, races and replays, then for music. Answers the music to hear now.
Value frame(HostContext& c, std::span<const Value> args) {
  const auto place = static_cast<std::size_t>(c.place);
  float sounds = 1.0f, tracks = 1.0f;
  amount(arg(args, place), 1.0f, 1.0f, sounds);
  amount(arg(args, 3 + place), 1.0f, 1.0f, tracks);
  mixer().set_gains(sounds, tracks);
  // Leaving a race ends the music heard in it.
  if (c.place == Place::Menu) drop([](const Music& m) { return m.raced; }, 0);
  else
    for (Music& m : g_music) m.raced = true;
  if (!g_music.empty() && g_music.back().file && g_heard == g_music.back().id && !mixer().music_playing())
    drop([](const Music& m) { return m.id == g_heard; }, 0);  // the mod's own, without a loop, has ended
  Value::Map told{{"busy", !g_music.empty() || mixer().voices() > 0}, {"id", 0}};
  if (!g_music.empty()) {
    const Music& m = g_music.back();
    told = {{"busy", true},       {"id", m.id},       {"game", m.file == nullptr}, {"track", m.track},
            {"loop", m.loop},     {"fadeMs", m.fade_ms}, {"volume", m.volume * tracks}};
  }
  return told;
}

void stopped(int mod) {
  mixer().stop_owner(mod);
  drop([mod](const Music& m) { return m.mod == mod; }, 0);
}

}  // namespace

void register_sound_host() {
  host_register("sound.play", &play);
  host_register("sound.stop", &stop);
  host_register("sound.music", &music);
  host_register("sound.musicStop", &stop_music);
  host_register("sound.musicEnded", &ended);
  host_register("sound.frame", &frame);
  host_on_stop(&stopped);
}

}  // namespace gt::mod
