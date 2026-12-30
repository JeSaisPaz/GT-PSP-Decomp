// A car's own model as the GPU renderer takes it, made from its .gtcar file, and where its parts go in a view.
// Space and vertices are those of gt.car.v1: metres, +X left, +Y up, +Z forward, the origin on the ground in the middle
// between the wheels, counter-clockwise seen from outside, vertices from the pivot of their part.
#pragma once

#include "ge/backend.hpp"
#include "mod/gtcar.hpp"

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace gt::platform {

// As the shader reads them: struct Material of shaders/gpu_car.frag.
struct CarMaterial {
    float colour[4], glow[3], roughness, metal;
    uint32_t kind, flags;  // of gt::car::Material; flags also has kPictures and the ones after it
    uint32_t unused;
    enum : uint32_t { kColourPicture = 4, kNormalPicture = 8, kSurfacePicture = 16, kGameLight = 32 };
};
static_assert(sizeof(CarMaterial) == 48);

struct CarModel {
    // What moves by itself; all other parts of the file are the body.
    enum Part : uint8_t { kBody, kFrontLeft, kFrontRight, kRearLeft, kRearRight, kInterior, kSteeringWheel, kSpeed, kEngineSpeed, kParts };
    enum Lamp : uint8_t { kAlways, kHead, kTail, kBrake, kReverse, kIndicator };
    // One draw call: all of a level of detail with the same part, material and lamp.
    struct Draw {
        uint8_t part = 0, level = 0;
        uint8_t lamp = 0;  // what its glow shines with
        bool glass = false, two_sided = false, cut_out = false;
        uint32_t material = 0, first_index = 0, indices = 0;
        float centre[3] = {};  // of a glass, in its part, to draw the far ones first
    };
    // A wheel seen as a blur: what is at each distance from its axle, all the way round, as rings around it.
    struct Blur {
        uint32_t first_index = 0, indices = 0;
        float hollow = 0;  // metres from the axle within which it is seen through: the wheel itself is not drawn there
    };
    struct Turn {
        std::array<float, 3> pivot{}, axis{1, 0, 0};
        float angles[2] = {}, values[2] = {0, 1};
    };

    bool game_light = false;                          // a copy of one of the game's cars, lit as those
    std::vector<uint8_t> file, design;                // what the spans below point into
    std::vector<gt::car::Vertex> vertices;
    std::vector<uint32_t> indices;                    // from the first vertex of the car
    std::vector<Draw> draws;
    std::vector<CarMaterial> materials;
    struct Picture {
        gt::car::Picture is;
        std::span<const gt::car::Block> blocks;
    };
    std::vector<Picture> pictures;
    std::vector<std::array<uint32_t, 3>> used;        // of each material: its colour, normal and surface picture, or kNone
    std::vector<gt::car::Colour> colours;
    std::array<Turn, kParts> turns{};
    std::array<Blur, 4> blurs{};
    Blur under;                                       // the soft shadow on the ground below it
    std::array<uint32_t, gt::car::kMaxLevels> triangles{};  // of each level of detail; 0: there is none
    float radius = 0;                                 // around the car's middle, half a metre above its origin
    bool interior = false;                            // the driver's view shows it, from `eye`
    gt::car::Eye eye{{0.35f, 1.1f, 0.0f}, {0, 0, 1}};
};

// The model for a car in one colour. `design` is the paint design of that colour, or empty. Null, with the reason in
// `why`, when a file is damaged. Takes as long as the files are large: not for the game's thread.
std::shared_ptr<const CarModel> make_car_model(std::vector<uint8_t> file, std::vector<uint8_t> design, std::string& why);

// Part to camera, as rows with the translation last: GeDraw::world. A wheel is steered and tilted, but not turned.
void place_part(const ge::CarMark& mark, const CarModel& model, uint32_t part, float out[3][4]);

// What a car reflects, from the game's mirror ball (DXT1, `side` pixels, a power of two): the picture, then each half
// as large and rougher, down to one pixel. R in the low byte.
std::vector<std::vector<uint32_t>> reflection_sizes(const uint8_t* dxt1, uint32_t side);

} // namespace gt::platform
