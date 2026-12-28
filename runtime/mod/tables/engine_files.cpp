#include "mod/tables/engine_files.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "mod/tables/json.hpp"

namespace gt::mod::tables {
namespace {

using Bytes = std::vector<std::uint8_t>;

template <class T>
T get(const Bytes& b, std::size_t at) {
  T v;
  std::memcpy(&v, b.data() + at, sizeof v);
  return v;
}
template <class T>
void put(Bytes& b, std::size_t at, T v) {
  std::memcpy(b.data() + at, &v, sizeof v);
}

struct Loop {
  std::uint16_t rpm, from, to, volume;
  std::uint32_t pitch, sound;
};
static_assert(sizeof(Loop) == 16);

// As rust/gtcore/src/sound.rs: sounds/engine/<file> or sounds/engine/<folder>/<file>.
bool engine_file(std::string_view path) {
  constexpr std::string_view kFolder = "sounds/engine/";
  if (!path.starts_with(kFolder)) return false;
  path.remove_prefix(kFolder.size());
  const std::size_t slash = path.find('/');
  const auto plain = [](std::string_view name) {
    return !name.empty() && name.size() <= 100 && name[0] != '.' && std::all_of(name.begin(), name.end(), [](char c) {
      return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '-';
    });
  };
  if (slash != std::string_view::npos && !plain(path.substr(0, slash))) return false;
  const std::string_view name = slash == std::string_view::npos ? path : path.substr(slash + 1);
  return plain(name) && (name.ends_with(".wav") || name.ends_with(".ogg"));
}

struct Reader {
  std::string* why;

  bool fail(std::string text) {
    *why = std::move(text);
    return false;
  }
  bool number(const Json& v, const std::string& name, double low, double high, float* out) {
    if (!v.is_number() || !(v.number >= low && v.number <= high)) return fail(name + " is not a number it can be");
    *out = static_cast<float>(v.number);
    return true;
  }
  bool file(const Json& v, const std::string& name, std::string* out) {
    if (!v.is_string() || !engine_file(v.string)) return fail(name + " names no recording in sounds/engine/");
    *out = v.string;
    return true;
  }
  bool loops(const Json& v, const std::string& name, std::vector<EngineLoop>* out) {
    if (!v.is_array() || v.array.empty() || v.array.size() > kMaxEngineLoops) return fail(name + " is no list of 1 to 16 recordings");
    for (const Json& one : v.array) {
      const Json *rpm = one.get("rpm"), *path = one.get("file");
      float speed = 0;
      EngineLoop loop;
      if (!rpm || !path || !number(*rpm, name + ": rpm", kEngineRpmLow, kEngineRpmHigh, &speed) || !file(*path, name + ": file", &loop.file))
        return fail(name + ": each recording needs rpm, 200 to 20000, and file");
      loop.rpm = static_cast<int>(speed);
      out->push_back(std::move(loop));
    }
    std::sort(out->begin(), out->end(), [](const EngineLoop& a, const EngineLoop& b) { return a.rpm < b.rpm; });
    for (std::size_t i = 1; i < out->size(); ++i)
      if ((*out)[i].rpm == (*out)[i - 1].rpm) return fail(name + " has two recordings of one engine speed");
    return true;
  }
  bool set(const Json& v, const std::string& name, EngineLoops* out) {
    const Json *on = v.get("on"), *off = v.get("off");
    if (!on) return fail(name + "on is missing");
    return loops(*on, name + "on", &out->on) && (!off || loops(*off, name + "off", &out->off));
  }
};

// The loops of a file, checked: every sound begins inside it.
bool read_loops(const Bytes& file, std::vector<Loop>* out) {
  if (file.size() < 0x24 || std::memcmp(file.data(), "ESGX", 4) != 0 || get<std::uint32_t>(file, 0x14) != 0) return false;
  const std::uint32_t count = get<std::uint32_t>(file, 0x0c), list = get<std::uint32_t>(file, 0x10);
  if (count == 0 || count > 64 || list != 0x24 || file.size() < list + std::size_t{count} * 16) return false;
  for (std::uint32_t i = 0; i < count; ++i) {
    const Loop loop = get<Loop>(file, list + i * 16);
    if (loop.rpm == 0 || loop.sound < engine_tag_at(count) || loop.sound > file.size() || file.size() - loop.sound < 0x40) return false;
    out->push_back(loop);
  }
  return true;
}

// The header with `loops`, their tag, and `sounds` behind it.
Bytes write_file(const Bytes& like, const std::vector<Loop>& loops, const Engine& engine, const Bytes& sounds) {
  const std::uint32_t tag_at = engine_tag_at(static_cast<std::uint32_t>(loops.size())), first = tag_at + sizeof(EngineTag);
  Bytes out(like.begin(), like.begin() + 0x24);
  out.resize(first);
  put<std::uint32_t>(out, 0x08, first);
  put<std::uint32_t>(out, 0x0c, static_cast<std::uint32_t>(loops.size()));
  for (std::size_t i = 0; i < loops.size(); ++i) put(out, 0x24 + i * 16, loops[i]);
  out.insert(out.end(), sounds.begin(), sounds.end());
  EngineTag tag;
  tag.id = engine.id;
  tag.size = static_cast<std::uint32_t>(out.size());
  tag.own = engine.own();
  put(out, tag_at, tag);
  return out;
}

}  // namespace

bool parse_engine(std::string_view text, Engine* out, std::string* why) {
  Json root;
  std::string error;
  if (text.size() > 64u << 10 || !parse_json(text, &root, &error) || !root.is_object()) {
    *why = "it cannot be read";
    return false;
  }
  Reader read{why};
  Engine e;
  if (const Json* like = root.get("like"); like != nullptr) {
    if (!like->is_string() || like->string.empty() || like->string.size() > 64) return read.fail("like names no car");
    e.like = like->string;
    float rpm = 0;
    for (const auto& [name, value] : root.object) {
      if (name == "like") continue;
      if (name == "pitch" ? !read.number(value, name, 0.25, 4, &e.pitch)
          : name == "volume" ? !read.number(value, name, 0, 2, &e.volume)
          : name == "exhaust" ? !read.number(value, name, 0, 2, &e.exhaust)
          : name == "turbo" ? !read.number(value, name, 0, 4, &e.turbo)
          : name == "shiftRpm" ? !read.number(value, name, -10000, 10000, &rpm)
                               : !read.fail("unknown " + name))
        return false;
    }
    e.shift_rpm = static_cast<int>(rpm);
  } else {
    if (!read.set(root, "", &e.loops)) return false;
    for (const auto& [name, value] : root.object) {
      if (name == "on" || name == "off") continue;
      if (name == "gears") {
        if (!value.is_object() || value.object.size() > static_cast<std::size_t>(kMaxEngineGears)) return read.fail("gears is no map of gears");
        for (const auto& [gear, set] : value.object) {
          if (gear.size() != 1 || gear[0] < '1' || gear[0] > '0' + kMaxEngineGears) return read.fail("gears: 1 to 8, not " + gear);
          if (!read.set(set, "gears " + gear + ": ", &e.gears[gear[0] - '0'])) return false;
        }
      } else if (name == "volume" ? !read.number(value, name, 0, 2, &e.volume)
                 : name == "shift" ? !read.file(value, name, &e.shift)
                 : name == "turbo" ? !read.file(value, name, &e.whistle)
                 : name == "blowOff" ? !read.file(value, name, &e.blow_off)
                                     : !read.fail("unknown " + name)) {
        return false;
      }
    }
  }
  *out = std::move(e);
  return true;
}

bool make_engine_file(const Bytes& file, const Engine& engine, bool exhaust, Bytes* out) {
  std::vector<Loop> loops;
  if (!read_loops(file, &loops)) return false;
  if (engine.own()) {
    // One loop at 1000 a minute, which the game is told all along (mod/engine_sound.cpp), of a wave of the game's, silent.
    std::uint32_t end = static_cast<std::uint32_t>(file.size());
    for (const Loop& l : loops)
      if (l.sound > loops[0].sound) end = std::min(end, l.sound);
    Bytes sound(file.begin() + loops[0].sound, file.begin() + end);
    if (std::memcmp(sound.data(), "SGXD", 4) != 0) return false;
    const std::uint32_t data = get<std::uint32_t>(sound, 8);
    if (data < 0x40 || data >= sound.size()) return false;
    for (std::size_t at = data; at + 16 <= sound.size(); at += 16) {
      sound[at] = 0;
      std::fill(sound.begin() + static_cast<std::ptrdiff_t>(at) + 2, sound.begin() + static_cast<std::ptrdiff_t>(at) + 16, std::uint8_t{0});
    }
    Loop one{1000, 0, 0x7fff, 0x4000, 0x1000, engine_tag_at(1) + static_cast<std::uint32_t>(sizeof(EngineTag))};
    *out = write_file(file, {one}, engine, sound);
    return true;
  }
  const std::uint32_t old_first = engine_tag_at(static_cast<std::uint32_t>(loops.size()));
  int before = 0;
  for (std::size_t i = 0; i < loops.size(); ++i) {
    Loop& l = loops[i];
    if (before >= 0x7ffe) return false;
    // Which loop is heard moves; each keeps its note at every engine speed.
    const int rpm = std::clamp(l.rpm + engine.shift_rpm, std::max(before + 1, kEngineRpmLow), 0x7ffe);
    const auto moved = [&](std::uint16_t v) {
      return static_cast<std::uint16_t>(std::clamp(v + rpm - l.rpm, before + 1, 0x7fff));
    };
    const double pitch = l.pitch * static_cast<double>(engine.pitch) * rpm / l.rpm;
    const double volume = l.volume * static_cast<double>(engine.volume) * (exhaust ? engine.exhaust : 1.0f);
    l.from = i == 0 ? 0 : std::min(moved(l.from), static_cast<std::uint16_t>(rpm));
    l.to = i + 1 == loops.size() ? 0x7fff : std::max(moved(l.to), static_cast<std::uint16_t>(rpm));
    l.rpm = static_cast<std::uint16_t>(rpm);
    l.pitch = static_cast<std::uint32_t>(std::clamp(pitch, 1.0, 65535.0));
    l.volume = static_cast<std::uint16_t>(std::clamp(volume, 0.0, 32767.0));
    l.sound += sizeof(EngineTag);
    before = i + 1 == loops.size() ? 0x7fff : l.to;
  }
  *out = write_file(file, loops, engine, Bytes(file.begin() + old_first, file.end()));
  return true;
}

}  // namespace gt::mod::tables
