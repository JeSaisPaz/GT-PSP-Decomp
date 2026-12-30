// Cars with a model of their own (gtts:data addCar and setCarModel, docs/gtcar-v1.md): which of the game's car objects is
// one, and where it is in each view it is drawn in. The game names a car's files when it makes the object
// (race_hooks.c); that name tells the car, in a race as in a menu.
#pragma once

#include "ge/backend.hpp"
#include "mod/tables/content.hpp"
#include "vfs/vfs.hpp"

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace gt::platform {
struct CarModel;
}

namespace gt::mod {

// The models of the mods in use. Their cars' names get the game's files of the car they are like in `files`.
void add_car_models(std::span<const tables::CarModelFile> models, std::vector<gt::vfs::Vfs::ModOverride>& files);
// Cars whose files have this name ("00200022") are drawn with this .gtcar file; "*": all that have no other.
void set_car_model(const std::string& name, const std::filesystem::path& file);

// Who draws them (GpuGe). Without one every car is the game's.
struct CarRenderer {
  // From a thread of its own: the file and the paint design of the colour, if any. Null, and why, when one is damaged.
  std::function<std::shared_ptr<const platform::CarModel>(std::vector<std::uint8_t>, std::vector<std::uint8_t>, std::string&)> make;
  std::function<std::uint32_t(std::shared_ptr<const platform::CarModel>, std::string&)> add;  // CarMark::model; 0: it cannot
  std::function<void(std::uint32_t)> drop;
};
void set_car_renderer(CarRenderer renderer);
const ge::CarMark* car_mark(std::uint32_t number);  // of a mark in the drawing list; null: none has this number

// While set, the game's own cars are marked in the drawing list as well: kGameCar before one, kGameCarEnd after it. No car
// has these numbers, so nothing but the picture probe (app/picture_probe.hpp) heeds them.
inline bool g_tell_game_cars = false;
inline constexpr std::uint32_t kGameCar = 0xfffffe, kGameCarEnd = 0xffffff;

// The setting car_lighting, while the renderer that knows it draws: the game's own cars are marked for modern light.
inline std::atomic<bool> g_modern_cars{false};

// The game's side: GT_CAR_... of race_hooks.h.
std::uint32_t car_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c);

}  // namespace gt::mod
