// gt.car.v1 (the model of a mod's car) and gt.carpaint.v1 (a paint design beside it), as docs/gtcar-v1.md describes
// them. The files come from strangers: `read` checks everything once, and what it gives points into the file, without
// copies. It refuses exactly what `check` in rust/gtcar/src/format.rs refuses.
//
// Metres, +Y up, +Z forward, right-handed: +X is the car's left. Vertices are relative to the pivot of their part.
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace gt::car {

// The same limits as in rust/gtcar/src/lib.rs.
inline constexpr std::size_t kMaxFileBytes = 64u << 20;
inline constexpr std::size_t kMaxParts = 256, kMaxMeshes = 4096, kMaxMaterials = 256, kMaxPictures = 256, kMaxColours = 32;
inline constexpr std::size_t kMaxVertices = 1'000'000, kMaxTriangles = 2'000'000;
inline constexpr std::uint32_t kMaxLevels = 4, kMaxPictureSide = 4096;
inline constexpr float kMaxReach = 50.0f;
inline constexpr std::uint32_t kNone = 0xffffffffu;

enum class PartKind : std::uint32_t {
  Body, WheelFrontLeft, WheelFrontRight, WheelRearLeft, WheelRearRight, Glass,
  HeadLight, TailLight, BrakeLight, ReverseLight, Indicator, NumberPlate,
  Interior, SteeringWheel, SpeedNeedle, EngineSpeedNeedle,  // from the driver's seat only
};
enum class MaterialKind : std::uint32_t { Paint, Metal, Chrome, Glass, Rubber, Plastic, Light };
enum class PictureFormat : std::uint32_t { Colour /* BC7 sRGB */, Pair /* BC5 */ };

// The records as they lie in the file.
struct Part {
  PartKind kind;
  std::uint32_t levels, first_mesh, meshes[kMaxLevels];
  float pivot[3];
  float axis[3], angles[2], values[2];  // steering wheel and needles: see `angle`

  // How far the part is turned around `axis` when the game has this value (km/h, turns per minute, or -1 for steered
  // fully to the right to 1 for the left).
  float angle(float value) const noexcept {
    const float at = std::clamp((value - values[0]) / (values[1] - values[0]), 0.0f, 1.0f);
    return angles[0] + (angles[1] - angles[0]) * at;
  }
};
struct Mesh {
  std::uint32_t material, first_vertex, vertices, first_index, indices;  // indices count from first_vertex
};
struct Material {
  MaterialKind kind;
  std::uint32_t flags;
  float colour[4], glow[3], roughness, metal;
  std::uint32_t colour_picture, normal_picture, surface_picture;  // or kNone

  bool two_sided() const noexcept { return (flags & 1u) != 0; }
  bool cut_out() const noexcept { return (flags & 2u) != 0; }
  bool game_light() const noexcept { return (flags & 4u) != 0; }
};
struct Picture {
  PictureFormat format;
  std::uint32_t width, height, sizes, first_block, blocks;
};
struct Colour {
  char name_field[64];
  float paint[3], metallic, pearl[3], pearl_strength;
  std::uint32_t design;  // 1: the file design_file(...) of rust/gtcar belongs to it

  std::string_view name() const noexcept { return name_field; }  // ends within the field
};
struct Eye {
  float position[3], direction[3];
};
struct Vertex {
  float position[3], normal[3], tangent[4], uv[2];
};
struct Block {
  std::uint8_t bytes[16];
};
static_assert(sizeof(Part) == 68 && sizeof(Mesh) == 20 && sizeof(Material) == 56 && sizeof(Picture) == 24 &&
              sizeof(Colour) == 100 && sizeof(Eye) == 24 && sizeof(Vertex) == 48 && sizeof(Block) == 16);

struct Car {
  std::span<const Part> parts;
  std::span<const Mesh> meshes;
  std::span<const Material> materials;
  std::span<const Picture> pictures;
  std::span<const Colour> colours;
  std::span<const Eye> eye;  // none or one: where the view from the driver's seat starts, when the car has an interior
  std::span<const Vertex> vertices;
  std::span<const std::uint32_t> indices;
  std::span<const Block> blocks;

  // The meshes of a level of detail; a part with fewer levels keeps its last one.
  std::span<const Mesh> level(const Part& part, std::uint32_t level) const noexcept {
    std::uint32_t first = part.first_mesh;
    level = std::min(level, part.levels - 1);
    for (std::uint32_t i = 0; i < level; ++i) first += part.meshes[i];
    return meshes.subspan(first, part.meshes[level]);
  }
};

struct Design {
  std::span<const std::uint32_t> materials;  // rising
  std::span<const Picture> pictures;  // one for each, or one for all
  std::span<const Block> blocks;

  // What takes the place of the colour picture of materials[i].
  std::size_t picture(std::size_t i) const noexcept { return pictures.size() == 1 ? 0 : i; }
};

// Null when the file is good, else why not. `file` starts at a multiple of 4 and stays while `out` is used; `out` is
// only set when the file is good.
const char* read(std::span<const std::uint8_t> file, Car& out) noexcept;
const char* read(std::span<const std::uint8_t> file, Design& out) noexcept;

}  // namespace gt::car
