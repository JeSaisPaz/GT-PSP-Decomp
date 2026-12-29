// gtts:scene: the light on the cars, the fog and the sky of a race's course. The game keeps light and fog in one block
// per course and reads it for every picture; it is changed right before (race_hooks.c) and gets its own numbers back
// the same way. The sky is a picture that carries its own light: its colour goes into the drawing list (ge/engine.cpp).
#pragma once

#include "mod/api/gtts_host.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace gt::mod::race {

// Red, green, blue from 0 to 1 of the sunlight, of the light without sun, of the fog and of the sky; the fog's metres.
inline constexpr std::size_t kSun = 0, kAmbient = 3, kFog = 6, kFogStart = 9, kFogEnd = 10, kSky = 11,
                             kSceneFields = 14;
using Scene = std::array<std::optional<float>, kSceneFields>;

// What mod `mod` wants, on top of what it wanted before; the last mod wins. Returns those it was taken from.
ModSet change_scene(int mod, const Scene& change);
void reset_scene(int mod);
void leave_scene();
bool own_fog();  // a mod sets how far the fog is: the player's setting for clear air does not move it

void scene_picture(std::uint32_t light);  // the game's side: the block, about to be used
float night();                           // 0 .. 1, by a mod's light in the last picture: how far cars of mods have their lamps on
std::uint32_t sky_word();                // the drawing list's word that gives the sky a mod's colour, 0 for its own

}  // namespace gt::mod::race
