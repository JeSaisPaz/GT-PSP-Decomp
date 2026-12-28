#include "mod/engine_sound.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <thread>

#include "core/core.hpp"
#include "hle/sas.hpp"
#include "mod/api/race_memory.hpp"
#include "mod/engine_blend.hpp"
#include "mod/sound_files.hpp"
#include "mod/sound_mixer.hpp"
#include "mod/sound_packages.hpp"

namespace gt::mod {
namespace {

using race::at;
using sound::EngineBlend;
using sound::EngineSounds;
using sound::Recording;
using sound::RecordingPtr;

constexpr std::uint32_t kGame = 0x08804000u;
// The game's CarSound: its sources, and what the engine does, smoothed.
constexpr std::uint32_t kEngine = 0xd4, kExhaust = 0xdc, kWhistle = 0xec, kWhistle2 = 0xf4, kBlowOff = 0xfc;
constexpr std::uint32_t kInside = 0x2c, kSilent = 0x2d, kView = 0x2f;
constexpr std::uint32_t kEngineLevel = 0x114, kExhaustLevel = 0x118, kRpm = 0x128, kPull = 0x170;
constexpr std::uint32_t kLevels = kGame + 0x4e5fa8;  // 24 a view: engine, exhaust, whistle, ...
// A source: the file it plays, how loud, how fast, and whether it was told to begin anew.
constexpr std::uint32_t kFile = 0x48, kLoud = 0x4c, kSpeed = 0x50, kAnew = 0x58;

// A turbo of the game at its loudest: its two sounds are loud ones, played at a tenth and less.
constexpr float kWhistleFull = 0.1f, kBlowOffFull = 0.06f;

constexpr std::size_t kMostCars = 8;               // more than a race has; the one not heard for longest goes
constexpr std::uint64_t kForgetUs = 60'000'000, kGoneUs = 500'000;
constexpr std::size_t kMostFileBytes = 4u << 20;   // as rust/gtcore/src/sound.rs, and the seconds too
constexpr double kMostLoopSeconds = 10.0, kMostSeconds = 300.0;

std::vector<tables::Engine> g_engines;

struct Decoded {
  std::atomic<bool> done{false};  // the two below are the thread's until it is set
  std::shared_ptr<EngineSounds> sounds;  // null: not to be had
  std::string why;
};

RecordingPtr read_recording(const std::filesystem::path& folder, const std::string& file, bool loop, double& seconds, std::string& why) {
  const auto bytes = sound::read_file(folder / std::filesystem::path(file), kMostFileBytes + 1);
  std::string reason;
  if (!bytes) reason = "it is missing";
  else if (bytes->size() > kMostFileBytes) reason = "it is larger than 4 MiB";
  const auto clip = reason.empty() ? sound::decode(bytes, &reason) : nullptr;
  if (!clip) {
    why = file + ": " + reason;
    return nullptr;
  }
  const double length = static_cast<double>(clip->pcm.size() / 2) / clip->rate;
  seconds += length;
  if (length > kMostLoopSeconds || seconds > kMostSeconds) {
    why = file + (length > kMostLoopSeconds ? ": it is longer than 10 seconds" : ": the engine's recordings are longer than 300 seconds together");
    return nullptr;
  }
  auto out = std::make_shared<Recording>();
  out->rate = clip->rate;
  out->pcm.resize(clip->pcm.size() / 2);
  for (std::size_t i = 0; i < out->pcm.size(); ++i)  // the car stands somewhere: one channel, placed by the game
    out->pcm[i] = static_cast<std::int16_t>((clip->pcm[2 * i] + clip->pcm[2 * i + 1]) / 2);
  if (loop) sound::mend_loop(out->pcm, out->rate);
  return out;
}

void read_engine(const tables::Engine& engine, const std::filesystem::path& folder, Decoded& out) {
  auto sounds = std::make_shared<EngineSounds>();
  double seconds = 0.0;
  const auto loops = [&](const std::vector<tables::EngineLoop>& from, std::vector<sound::EngineLoopSound>& to) {
    for (const auto& loop : from) {
      auto recording = read_recording(folder, loop.file, true, seconds, out.why);
      if (!recording) return false;
      to.push_back({static_cast<float>(loop.rpm), std::move(recording)});
    }
    return true;
  };
  const auto set = [&](int gear, const tables::EngineLoops& from) {
    auto& to = sounds->sets.emplace_back();
    to.gear = gear;
    return loops(from.on, to.on) && loops(from.off, to.off);
  };
  const auto one = [&](const std::string& file, bool loop, RecordingPtr& to) {
    return file.empty() || (to = read_recording(folder, file, loop, seconds, out.why)) != nullptr;
  };
  bool good = set(0, engine.loops);
  for (const auto& [gear, from] : engine.gears) good = good && set(gear, from);
  if (good && one(engine.shift, false, sounds->shift) && one(engine.whistle, true, sounds->whistle) && one(engine.blow_off, false, sounds->blow_off))
    out.sounds = std::move(sounds);
}

// The recordings of an engine, once for all cars that have it and only while one is on the course. Read beside the game.
std::shared_ptr<Decoded> decoded(std::size_t index) {
  static std::map<std::size_t, std::weak_ptr<Decoded>> all;
  if (auto known = all[index].lock()) return known;
  auto fresh = std::make_shared<Decoded>();
  all[index] = fresh;
  const auto package = sound::packages().find(g_engines[index].mod);
  std::thread([fresh, engine = g_engines[index], folder = package != sound::packages().end() ? package->second : std::filesystem::path()] {
    read_engine(engine, folder, *fresh);
    fresh->done.store(true, std::memory_order_release);
  }).detach();
  return fresh;
}

// A car with an engine of a mod, by where the game has its engine's file: every car has files of its own.
struct Car {
  std::uint32_t engine_file = 0, exhaust_file = 0;
  std::size_t index = 0;
  std::shared_ptr<Decoded> sounds;
  std::unique_ptr<EngineBlend> blend;
  std::uint64_t seen_us = 0;
  std::array<float, 3> turbo{};  // what was last written over the game's three turbo sounds
  // What both voices of the car play now.
  std::uint32_t round = 0;
  std::vector<std::int16_t> mixed;
};
std::vector<Car> g_cars;

// The tag in a file the game has loaded, when it is one made for a mod's engine.
const tables::EngineTag* tag_of(std::uint32_t file) {
  if (file < kGame || std::memcmp(&at<char>(file), "ESGX", 4) != 0) return nullptr;
  const std::uint32_t loops = at<std::uint32_t>(file + 0x0c);
  if (loops == 0 || loops > 64) return nullptr;
  const auto* tag = &at<tables::EngineTag>(file + tables::engine_tag_at(loops));
  return tag->magic == tables::EngineTag{}.magic ? tag : nullptr;
}

const std::int16_t* play(std::uint32_t vag, std::uint32_t pitch, std::uint32_t frames, std::uint32_t round) {
  const std::uint64_t now = gt::core::virtual_time_us();
  for (Car& car : g_cars) {
    // A car the game no longer works out is gone, and other sounds may lie where its files were.
    if (!g_engines[car.index].own() || now - car.seen_us > kGoneUs) continue;
    bool ours = false;
    for (const std::uint32_t file : {car.engine_file, car.exhaust_file}) {
      const auto* tag = file != 0 && vag > file && vag - file < 0x10000 ? tag_of(file) : nullptr;
      ours = ours || (tag != nullptr && vag - file < tag->size);
    }
    if (!ours) continue;
    if (car.round != round || car.mixed.size() != frames) {
      car.round = round;
      car.mixed.assign(frames, 0);
      if (car.blend) car.blend->render(car.mixed.data(), frames, static_cast<float>(pitch) / 0x1000);
    }
    return car.mixed.data();
  }
  return nullptr;
}

std::uint32_t file_of(std::uint32_t source) { return source != 0 ? at<std::uint32_t>(source + kFile) : 0; }

Car& car_of(std::uint32_t file, std::size_t index) {
  const std::uint64_t now = gt::core::virtual_time_us();
  std::erase_if(g_cars, [&](const Car& c) { return c.engine_file != file && now - c.seen_us > kForgetUs; });
  auto it = std::find_if(g_cars.begin(), g_cars.end(), [&](const Car& c) { return c.engine_file == file; });
  if (it != g_cars.end() && it->index != index) {  // another car's, where one was before
    g_cars.erase(it);
    it = g_cars.end();
  }
  if (it == g_cars.end()) {
    if (g_cars.size() >= kMostCars)
      g_cars.erase(std::min_element(g_cars.begin(), g_cars.end(), [](const Car& a, const Car& b) { return a.seen_us < b.seen_us; }));
    Car fresh;
    fresh.engine_file = file;
    fresh.index = index;
    if (g_engines[index].own()) fresh.sounds = decoded(index);
    g_cars.push_back(std::move(fresh));
    it = g_cars.end() - 1;
  }
  it->seen_us = now;
  return *it;
}

// Our loudness over the game's, which writes its own anew when it has one.
void louder(std::uint32_t source, float factor, float& written) {
  if (source == 0) return;
  float& loud = at<float>(source + kLoud);
  if (loud != written) loud *= factor;
  written = loud;
}

}  // namespace

void set_engines(std::vector<tables::Engine> engines) {
  g_engines = std::move(engines);
  g_cars.clear();
  gt::hle::Sas::replace = std::any_of(g_engines.begin(), g_engines.end(), [](const auto& e) { return e.own(); }) ? &play : nullptr;
}

void car_sound(std::uint32_t sound, int gear) {
  if (g_engines.empty()) return;
  const std::uint32_t engine = at<std::uint32_t>(sound + kEngine), exhaust = at<std::uint32_t>(sound + kExhaust);
  const auto* tag = engine != 0 ? tag_of(file_of(engine)) : nullptr;
  if (tag == nullptr) return;
  const auto found = std::find_if(g_engines.begin(), g_engines.end(), [&](const auto& e) { return e.id == tag->id; });
  if (found == g_engines.end()) return;
  Car& car = car_of(file_of(engine), static_cast<std::size_t>(found - g_engines.begin()));
  const std::uint32_t whistle = at<std::uint32_t>(sound + kWhistle), whistle2 = at<std::uint32_t>(sound + kWhistle2),
                      blow_off = at<std::uint32_t>(sound + kBlowOff);
  if (!found->own()) {
    if (found->turbo != 1.0f) {
      louder(whistle, found->turbo, car.turbo[0]);
      louder(whistle2, found->turbo, car.turbo[1]);
      louder(blow_off, found->turbo, car.turbo[2]);
    }
    return;
  }

  car.exhaust_file = file_of(exhaust);
  if (!car.blend) {
    if (!car.sounds->done.load(std::memory_order_acquire)) return;
    if (!car.sounds->sounds) {
      if (!car.sounds->why.empty()) gt::core::log_line("[mods] " + found->mod + ": engine: " + car.sounds->why);
      car.sounds->why.clear();
      return;
    }
    car.blend = std::make_unique<EngineBlend>(car.sounds->sounds);
  }

  // The view, as 0x00110268 chooses it.
  const auto kind = at<std::int8_t>(sound + kView);
  const bool inside = at<std::uint8_t>(sound + kInside) != 0;
  const std::uint32_t view = kind == 0 || kind == 1 ? (inside ? 0u : 1u) : kind == 2 || kind == 3 ? (inside ? 2u : 3u) : 4u;
  const float* levels = &at<float>(kLevels + view * 96);

  EngineBlend::Drive drive;
  drive.rpm = std::clamp(at<float>(sound + kRpm), 100.0f, 30000.0f);
  drive.load = at<float>(sound + kPull);
  drive.gear = gear;
  if (!found->whistle.empty() && whistle != 0) {
    drive.whistle = std::min(at<float>(whistle + kLoud) / kWhistleFull, 1.0f) * 0.5f;
    drive.whistle_pitch = std::clamp(at<float>(whistle + kSpeed), 0.1f, 4.0f);
    at<float>(whistle + kLoud) = 0.0f;
    if (whistle2 != 0) at<float>(whistle2 + kLoud) = 0.0f;
  }
  if (!found->blow_off.empty() && blow_off != 0) {
    if ((at<std::uint8_t>(blow_off + kAnew) & 1u) != 0) car.blend->blow_off(std::min(at<float>(blow_off + kLoud) / kBlowOffFull, 1.0f));
    at<std::uint8_t>(blow_off + kAnew) &= 0xfeu;
    at<float>(blow_off + kLoud) = 0.0f;
  }
  car.blend->drive(drive);

  // As loud as the author recorded it at this engine speed and load: only the view and the distance are the game's.
  const bool silent = at<std::int8_t>(sound + kSilent) >= 3;
  for (const auto& [source, level] : {std::pair{engine, at<float>(sound + kEngineLevel) * levels[0]},
                                      std::pair{exhaust, at<float>(sound + kExhaustLevel) * levels[1]}}) {
    if (source == 0 || silent) continue;
    at<float>(source + kLoud) = level * found->volume;
    at<float>(source + kSpeed) = 1000.0f;  // the silent loop's own: its voice's pitch is then that of the movement alone
  }
}

}  // namespace gt::mod
