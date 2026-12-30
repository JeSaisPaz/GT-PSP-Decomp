#include "mod/car_models.hpp"

#include "mod/api/race_memory.hpp"
#include "mod/api/race_scene.hpp"
#include "mod/gtcar.hpp"
#include "mod/pc_natives.hpp"
#include "mod/sound_packages.hpp"
#include "mod/track_scenery.hpp"
#include "native/race_hooks.h"
#include "platform/car_model.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <map>
#include <optional>
#include <thread>
#include <unordered_map>
#include <utility>

namespace gt::mod {
namespace {

using race::at;
using Clock = std::chrono::steady_clock;

// The game's car object, and its owner: the race's car or the menu's. kFiles: of the object, then of what is there.
constexpr std::uint32_t kPlace = 0x460, kWheels = 0x70, kWheelSize = 0xd4, kWheelPose = 0x14, kOwner = 0xb04;
constexpr std::uint32_t kBody = 0x20, kBodyFiles = 8, kFiles = 0x68;
// Of the owner's functions: how solid it is, how dark its two shadows are, its brake, its paint, one of its wheels, what a dashboard shows; of the wheel's: its radius.
constexpr std::uint32_t kFade = 0x48, kShadowed = 0x4c, kUnder = 0xec, kBrake = 0x64, kPaint = 0x100, kWheel = 0x40, kRadius = 0x2c;
constexpr std::uint32_t kEngineSpeed = 0x7c /* turns per minute */, kSpeed = 0x90 /* metres per second */, kGear = 0xb8 /* the letter */;
constexpr float kFullLock = 0.6f;  // radians the front wheels turn at most
constexpr const char *kRaceModel = ".race.gtcar", *kInRaces = "#race";  // of the game's cars most have another model there
constexpr const char* kRaceGame = ".race.psp";
constexpr auto kUnused = std::chrono::seconds(30);  // a model nothing has drawn for so long goes when other cars come

template <class R, class... A>
R ask(std::uint32_t object, std::uint32_t function, A... more) {
  return reinterpret_cast<R(GT_GUEST_ABI*)(std::uint32_t, A...)>(
      static_cast<std::uintptr_t>(at<std::uint32_t>(at<std::uint32_t>(object) + function)))(object, more...);
}

// A model in one colour, or in all that have no paint design.
struct Model {
  struct Reading {
    std::atomic<bool> done{false};  // the two below are the thread's until it is set
    std::shared_ptr<const platform::CarModel> model;
    std::string why;
  };
  std::shared_ptr<Reading> reading;
  std::shared_ptr<const platform::CarModel> model;
  std::uint32_t number = 0;  // the renderer's
  bool failed = false;
  Clock::time_point used{};
};
struct Named {
  std::string car;  // as the log calls it
  std::filesystem::path file;
  std::map<std::uint32_t, bool> designs;  // by colour: there is one
  std::map<std::uint32_t, Model> models;  // by colour, kNone for those without a design
};
struct Car {
  Named* named = nullptr;
  std::uint32_t files = 0;                      // where the game has them, to tell its shadow
  std::optional<float> ground;                  // the road's height in the game's car while it stands
  std::array<std::optional<float>, 4> rolled{};  // of each wheel, 0 .. 2 pi
  std::array<float, 4> step{};                   // and how far in the last game frame
  std::array<float, 3> place{};
};
CarRenderer g_renderer;
std::unordered_map<std::string, Named> g_named;  // by the name of the files, with kInRaces for a race's own model
std::unordered_map<std::uint32_t, Car> g_cars;   // by the game's object, as long as it lives
// Marks live until the game's list is drawn, which is before the next picture's is made.
std::array<ge::CarMark, 256> g_marks;
std::uint32_t g_next = 0;

std::vector<std::uint8_t> file_bytes(const std::filesystem::path& path) {
  std::error_code error;
  const auto size = std::filesystem::file_size(path, error);
  if (error || size > car::kMaxFileBytes) return {};
  std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size));
  std::ifstream in(path, std::ios::binary);
  if (!in.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()))) return {};
  return bytes;
}

// The model of a car in a colour, begun to be read when it is new. Its `failed` means the game's own car.
Model& model_of(Named& named, std::uint32_t colour) {
  std::filesystem::path design = named.file;
  design.replace_extension("." + std::to_string(colour) + ".gtpaint");
  auto [known, first] = named.designs.try_emplace(colour, false);
  if (first) {
    std::error_code error;
    known->second = std::filesystem::exists(design, error);
  }
  Model& model = named.models[known->second ? colour : car::kNone];
  model.used = Clock::now();
  if (model.number != 0 || model.failed) return model;
  if (model.reading == nullptr) {
    model.reading = std::make_shared<Model::Reading>();
    std::thread([out = model.reading, file = named.file, design = known->second ? design : std::filesystem::path(), make = g_renderer.make] {
      try {
        std::vector<std::uint8_t> bytes = file_bytes(file), paint = design.empty() ? std::vector<std::uint8_t>{} : file_bytes(design);
        if (bytes.empty()) out->why = "there is no such file, or it is too large";
        else if (!design.empty() && paint.empty()) out->why = "its paint design cannot be read";
        else out->model = make(std::move(bytes), std::move(paint), out->why);
      } catch (const std::exception& e) {  // no memory for it
        out->why = e.what();
      }
      out->done.store(true, std::memory_order_release);
    }).detach();
  }
  if (!model.reading->done.load(std::memory_order_acquire)) return model;
  std::string why = model.reading->why;
  if (model.reading->model != nullptr) model.number = g_renderer.add(model.reading->model, why);
  model.failed = model.number == 0;
  if (!model.failed) model.model = model.reading->model;
  model.reading.reset();
  std::fprintf(stderr, model.failed ? "[cars] %s: %s: the game's own car is shown: %s\n" : "[cars] %s: %s\n", named.car.c_str(),
               named.file.filename().string().c_str(), why.c_str());
  return model;
}

void drop_unused() {
  for (auto& [name, named] : g_named)
    std::erase_if(named.models, [](const auto& entry) {
      const Model& model = entry.second;
      if (model.number == 0 || Clock::now() - model.used < kUnused) return false;
      g_renderer.drop(model.number);
      return true;
    });
}

// The game's cars look along -Z with +X on their right: turned half round, and up from the road.
std::array<float, 16> from_car_space(const float* m, float ground) {
  std::array<float, 16> out;
  for (std::size_t r = 0; r < 4; ++r) {
    out[r] = -m[r];
    out[4 + r] = m[4 + r];
    out[8 + r] = -m[8 + r];
    out[12 + r] = m[12 + r] + m[4 + r] * ground;
  }
  return out;
}

std::uint32_t put(const ge::CarMark& mark) {
  g_marks[g_next] = mark;
  g_next = (g_next + 1) % g_marks.size();
  return 0x11000000u | static_cast<std::uint32_t>(g_next == 0 ? g_marks.size() : g_next);
}

ge::CarMark mark_of(std::uint32_t object, std::uint32_t owner, const Car& car, const Model& model, std::uint32_t colour, const float* body) {
  ge::CarMark mark;
  mark.car = object;
  mark.model = model.number;
  mark.colour = colour;
  mark.modern = g_modern_cars;
  mark.brake = ask<float>(owner, kBrake) > 0.1f;  // as the game's car has it
  mark.night = std::max(race::night(), track_night());
  mark.body = from_car_space(body, *car.ground);
  return mark;
}

// The pictures cars reflect: which one; a file of textures they are in, or up to four of address, width, width and
// format; and how much of it, red to blue.
constexpr std::uint32_t kReflection = pc::kImageBase + 0x5431bcu, kReflectionFile = pc::kImageBase + 0x5431c0u,
                        kReflections = pc::kImageBase + 0x5431c4u, kReflects = pc::kImageBase + 0x543204u;

void find_reflection(ge::CarMark& mark) {
  constexpr std::uint32_t kDxt1 = 8;
  const std::uint32_t number = at<std::uint32_t>(kReflection), file = at<std::uint32_t>(kReflectionFile);
  if (file != 0) {
    // As 0x0034e578 uses it: the words for the drawing list that set the texture, or the place of a list that does.
    const std::uint32_t texture = at<std::uint32_t>(file + 0x18) + number * 0x98, list = at<std::uint32_t>(texture) & 0x0fffffffu;
    std::uint32_t address = at<std::uint32_t>(texture + 0x48), format = at<std::uint8_t>(texture + 0x24), sides = at<std::uint16_t>(texture + 0x4e);
    if (list != 0) {
      address = format = sides = 0;
      for (std::uint32_t i = 0; i < 64; ++i) {
        const std::uint32_t word = at<std::uint32_t>(list + i * 4);
        switch (word >> 24) {
          case 0xa0: address |= word & 0xffffffu; break;
          case 0xa8: address |= (word & 0xff0000u) << 8; break;
          case 0xb8: sides = word & 0xffffu; break;
          case 0xc3: format = word & 0xffu; break;
          case 0x0b: i = 64; break;  // back to the list before
          default: break;
        }
      }
    }
    address &= 0x0fffffffu;
    if (address != 0 && format == kDxt1 && (sides & 15u) == (sides >> 8 & 15u)) {
      mark.reflection = &at<std::uint8_t>(address);
      mark.reflection_size = 1u << (sides & 15u);
    }
  } else if (number < 4 && at<std::uint32_t>(kReflections + number * 16) != 0 && at<std::uint32_t>(kReflections + number * 16 + 12) == kDxt1) {
    mark.reflection = &at<std::uint8_t>(at<std::uint32_t>(kReflections + number * 16));
    mark.reflection_size = at<std::uint32_t>(kReflections + number * 16 + 4);
  }
  for (std::uint32_t c = 0; c < 3; ++c) mark.reflects[c] = mark.reflection != nullptr ? at<float>(kReflects + c * 4) : 0.4f;  // of white
}

std::uint32_t begin(std::uint32_t object, std::uint32_t to_camera, bool inside) {
  const auto it = g_cars.find(object);
  if (it == g_cars.end()) return 0;
  Car& car = it->second;
  const std::uint32_t owner = at<std::uint32_t>(object + kOwner), colour = ask<std::uint32_t>(owner, kPaint);
  const Model& model = model_of(*car.named, colour);
  if (model.failed || (inside && model.model != nullptr && !model.model->interior)) return 0;
  const float* body = &at<float>(to_camera);
  std::array<float, 4> bottom, radius;
  std::array<std::array<float, 9>, 4> turn;  // each wheel in the car
  for (std::uint32_t w = 0; w < 4; ++w) {
    const float* pose = &at<float>(object + kWheels + w * kWheelSize + kWheelPose);
    // In the game's car: the body's matrix only turns, or mirrors.
    const auto turned = [&](std::size_t axis, const float* v) {
      return body[axis * 4] * v[0] + body[axis * 4 + 1] * v[1] + body[axis * 4 + 2] * v[2];
    };
    const float at_wheel[3] = {pose[12] - body[12], pose[13] - body[13], pose[14] - body[14]};
    radius[w] = ask<float>(ask<std::uint32_t>(owner, kWheel, w), kRadius);
    bottom[w] = turned(1, at_wheel) - radius[w];
    // A right wheel is the left one's model turned half round, which one modelled in its place is not.
    const float side = (w & 1u) != 0 ? 1.0f : -1.0f;
    for (std::size_t c = 0; c < 3; ++c)
      for (std::size_t r = 0; r < 3; ++r)
        turn[w][c * 3 + r] = turned(r, pose + c * 4) * (r == 1 ? 1.0f : -1.0f) * (c == 1 ? 1.0f : side);
  }
  // shortcut: the car stands when it is first drawn, on the grid or in a menu; a start from a rolling lap is a few
  // millimetres off. Take it from the car's data when its place there is known.
  if (!car.ground) car.ground = (bottom[0] + bottom[1] + bottom[2] + bottom[3]) / 4;
  if (const std::uint32_t files = at<std::uint32_t>(object + kBody); files != 0)
    if (const std::uint32_t inner = at<std::uint32_t>(files + kBodyFiles); inner != 0) car.files = at<std::uint32_t>(inner + kFiles);

  ge::CarMark mark = mark_of(object, owner, car, model, colour, body);
  mark.part = inside ? ge::CarMark::kInside : ge::CarMark::kOutside;
  mark.place = from_car_space(&at<float>(object + kPlace), *car.ground);
  const std::array<float, 3> place{mark.place[12], mark.place[13], mark.place[14]};
  float gone = 0;  // forward since the last game frame
  for (std::size_t c = 0; c < 3; ++c) gone += (place[c] - car.place[c]) * mark.place[8 + c];
  if (!(std::fabs(gone) < 5)) gone = 0;  // set down somewhere else
  const bool moved = place != car.place;
  car.place = place;
  for (std::size_t w = 0; w < 4; ++w) {
    mark.rise[w] = bottom[w] - *car.ground;
    // Steering and camber turn the axle, which is the first column; around it the wheel has rolled.
    const std::array<float, 9>& t = turn[w];
    const float up_length = std::sqrt(std::max(1 - t[1] * t[1], 1e-6f));
    const std::array<float, 3> axle{t[0], t[1], t[2]}, up{-t[1] * t[0] / up_length, up_length, -t[1] * t[2] / up_length};
    const std::array<float, 3> ahead{axle[1] * up[2] - axle[2] * up[1], axle[2] * up[0] - axle[0] * up[2], axle[0] * up[1] - axle[1] * up[0]};
    mark.turn[w] = {axle[0], axle[1], axle[2], up[0], up[1], up[2], ahead[0], ahead[1], ahead[2]};
    const float angle = std::atan2(t[3] * ahead[0] + t[4] * ahead[1] + t[5] * ahead[2], t[3] * up[0] + t[4] * up[1] + t[5] * up[2]);
    // The angle comes round every turn, and a fast wheel makes more than one between two frames: the way the car has
    // gone tells how many. The other views of the same frame find everything where it was.
    if (!car.rolled[w]) {
      car.step[w] = 0;
    } else if (moved || angle != *car.rolled[w]) {
      constexpr float kTurn = 6.2831853f;
      const float step = angle - *car.rolled[w], expected = gone / std::max(radius[w], 0.1f);
      car.step[w] = step + kTurn * std::round((expected - step) / kTurn);
    }
    car.rolled[w] = angle;
    mark.roll[w] = angle;
    mark.rolled[w] = car.step[w];
  }
  mark.reverse = ask<std::uint32_t>(owner, kGear) == 'R';
  if (inside) {
    mark.speed = std::fabs(ask<float>(owner, kSpeed)) * 3.6f;
    mark.engine_speed = ask<float>(owner, kEngineSpeed);
    // Turned to the left, a front wheel's axle points back.
    mark.steering = std::clamp(-(std::asin(mark.turn[0][2]) + std::asin(mark.turn[1][2])) / 2 / kFullLock, -1.0f, 1.0f);
  }
  if (inside && model.model != nullptr)  // the camera is at the eyes of the game's driver: this car's come there
    for (std::size_t r = 0; r < 3; ++r) {
      const float* eye = model.model->eye.position;
      mark.body[12 + r] = -(mark.body[r] * eye[0] + mark.body[4 + r] * eye[1] + mark.body[8 + r] * eye[2]);
    }
  find_reflection(mark);
  return put(mark);
}

// A car of the game: on a mod's track the renderer knows the light there, and lights its lamps; with g_modern_cars it lights
// the car as it does those of mods.
ge::CarMark game_car(std::uint32_t object, std::uint32_t to_camera, bool inside) {
  ge::CarMark mark;
  mark.car = object;
  mark.model = ge::CarMark::kGames;
  mark.part = inside ? ge::CarMark::kInside : ge::CarMark::kOutside;
  mark.night = track_night();
  const std::uint32_t owner = at<std::uint32_t>(object + kOwner);
  mark.brake = ask<float>(owner, kBrake) > 0.1f;
  const float* body = &at<float>(to_camera);
  float ground = 0;
  for (std::uint32_t w = 0; w < 4; ++w) {
    const float* pose = &at<float>(object + kWheels + w * kWheelSize + kWheelPose);
    std::array<float, 3> place{};
    for (std::size_t a = 0; a < 3; ++a)
      for (std::size_t c = 0; c < 3; ++c) place[a] += body[a * 4 + c] * (pose[12 + c] - body[12 + c]);
    ground += (place[1] - ask<float>(ask<std::uint32_t>(owner, kWheel, w), kRadius)) / 4;
    mark.axles[0] += std::fabs(place[0]) / 4;
    mark.axles[w < 2 ? 1 : 2] -= place[2] / 2;  // it looks along -Z
  }
  mark.body = from_car_space(body, ground);
  mark.place = from_car_space(&at<float>(object + kPlace), ground);
  mark.modern = g_modern_cars;
  if (mark.modern) find_reflection(mark);
  return mark;
}

std::uint32_t shadow(std::uint32_t files, std::uint32_t to_camera, bool under) {
  for (auto& [object, car] : g_cars) {
    if (car.files != files || !car.ground) continue;
    const std::uint32_t owner = at<std::uint32_t>(object + kOwner), colour = ask<std::uint32_t>(owner, kPaint);
    // A ghost keeps the game's: both need the stencil.
    if (ask<float>(owner, kFade) < 0.9f) return 0;
    const Model& model = model_of(*car.named, colour);
    if (model.failed || (model.model != nullptr && model.model->game_light)) return 0;  // of a copy the game has the car itself
    ge::CarMark mark = mark_of(object, owner, car, model, colour, &at<float>(to_camera));
    mark.part = under ? ge::CarMark::kUnder : ge::CarMark::kShadow;
    for (auto& turn : mark.turn) turn = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    mark.darkness = ask<float>(owner, under ? kUnder : kShadowed) * (under ? 0.75f : 0.55f);  // as dark as the game's
    return put(mark);
  }
  return 0;
}

}  // namespace

void add_car_models(std::span<const tables::CarModelFile> models, std::vector<gt::vfs::Vfs::ModOverride>& files) {
  for (const tables::CarModelFile& model : models)
    for (const auto& [name, like] : model.names) {
      const std::u8string packed(model.file.begin(), model.file.end());
      const std::filesystem::path file = model.made.empty() ? sound::packages()[model.mod] / std::filesystem::path(packed) : model.made;
      Named& named = g_named[name] = {"mod " + model.mod + ": car " + model.label, file, {}, {}};
      std::filesystem::path race = named.file;
      std::error_code error;
      if (std::filesystem::exists(race.replace_extension(kRaceModel), error)) g_named[name + kInRaces] = {named.car, race, {}, {}};
      for (const char* folder : {"car/race/", "car/hq/", "car/interior/", "car/info/", "wheel/race/", "wheel/hq/"}) {
        gt::vfs::Vfs::ModOverride second;
        second.path = folder + name;
        second.aside = true;
        second.same_as = folder + like;
        // The bonnet before the driver's eyes is of the game's own car, whose colour a painted car's folder may change.
        std::filesystem::path painted = named.file;
        if (std::string_view(folder) == "car/race/" && !model.made.empty() &&
            std::filesystem::exists(painted.replace_extension(kRaceGame), error)) {
          std::ifstream in(painted, std::ios::binary);
          second.bytes.assign(std::istreambuf_iterator<char>(in), {});
          if (!second.bytes.empty()) second.same_as.clear();
        }
        files.push_back(std::move(second));
      }
    }
}

void set_car_model(const std::string& name, const std::filesystem::path& file) { g_named[name] = {name, file, {}, {}}; }

void set_car_renderer(CarRenderer renderer) { g_renderer = std::move(renderer); }

const ge::CarMark* car_mark(std::uint32_t number) { return number - 1 < g_marks.size() ? &g_marks[number - 1] : nullptr; }

std::uint32_t car_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c) {
  const bool models = !g_named.empty() && g_renderer.add;
  if (g_tell_game_cars && point == GT_CAR_END) return 0x11000000u | kGameCarEnd;
  if (point == GT_CAR_BEGIN) {
    const std::uint32_t mark = models ? begin(a, b, c != 0) : 0;
    if (mark != 0) return mark;
    return g_tell_game_cars ? 0x11000000u | kGameCar : track_shown() || g_modern_cars ? put(game_car(a, b, c != 0)) : 0;
  }
  if (point == GT_CAR_END) return 0x11000000u;
  if (!models) return 0;
  switch (point) {
    case GT_CAR_LOADED: {
      drop_unused();
      const std::string name = &at<char>(b);
      auto it = c == 0 ? g_named.find(name + kInRaces) : g_named.end();
      if (it == g_named.end()) it = g_named.find(name);
      if (it == g_named.end()) it = g_named.find("*");
      if (it == g_named.end()) return 0;
      g_cars[a] = {};
      g_cars[a].named = &it->second;
      return 1;
    }
    case GT_CAR_GONE: g_cars.erase(a); break;
    case GT_CAR_SHADOW: return shadow(a, b, c == 2);
    default: break;
  }
  return 0;
}

}  // namespace gt::mod
