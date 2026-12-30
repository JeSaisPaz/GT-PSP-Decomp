// A mod's race track (gt.track.v1) as the GPU renderer takes it: what of it a camera sees, in which of its versions, the
// light of one time of day, and in which order it is read. Without the graphics card, which is gpu_track.hpp's.
// Space is that of the file and of the game's course: metres, +Y up, right-handed.
#pragma once

#include "mod/gttrack.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace gt::platform {

// What rust/trackmake works out of a time's sky (`sky::SkyLight`), so that our shaders and the game's cars have the same
// light: the file "light" beside the course's own files. A white wall shows `around` plus the sun's colour times the cosine.
struct TrackLight {
    std::array<float, 3> sun{0, 1, 0}, sun_colour{};    // the direction to it; black: there is no sun
    std::array<std::array<float, 3>, 9> around{};       // 1, y, z, x, xy, yz, 3zz - 1, xz, xx - yy
    float sky = 1;                                      // what the sky's picture is multiplied by when it is shown
};
std::optional<TrackLight> read_track_light(std::span<const uint8_t> file);

enum class TrackDetail : uint8_t { Full, Lower };

using Plane = std::array<float, 4>;  // a point p is inside when dot(xyz, p) + w > 0; xyz of length 1

// Triangles of one material, drawn once for each of `instances` entries of the list of what is seen.
struct TrackDraw {
    uint32_t mesh, material, first_instance, instances;
    float distance;  // of the nearest one, to its near side
};

// One lamp as the shaders read it (shaders/gpu_track.glsl).
struct TrackLamp {
    float at[4], direction[4], colour[4];  // reach; cosine of the outer angle; of the inner one. The colour has the strength in it
    float shadow[16];                      // track to its shadow picture, columns first
};

// Squares of the ground with the lamps that reach them, the strongest first: they never move.
struct LampGrid {
    static constexpr uint32_t kMost = 32;  // lamps of a square
    float x = 0, z = 0, side = 16;
    uint32_t across = 0, down = 0;
    std::vector<uint32_t> cells;  // first, count of each square; then the lamps' numbers

    std::span<const uint32_t> at(float px, float pz) const;
};

struct TrackModel {
    std::unique_ptr<gt::track::File> file;
    uint32_t time = 0;
    TrackLight light;
    float exposure = 1;
    bool lamps_on = false;

    struct Ball {
        float centre[3], radius, scale;
    };
    struct Level {
        uint32_t first_mesh = 0, meshes = 0;
        float until = 0;
    };
    struct Model {
        uint32_t levels = 0;
        std::array<Level, gt::track::kMaxLevels> level{};
    };
    std::vector<Model> models;
    std::vector<Ball> balls;       // around each placed model
    std::vector<uint32_t> first_vertex, first_index;  // of each mesh, in the track's one buffer of each
    uint64_t vertices = 0, indices = 0;
    std::vector<TrackLamp> lamps;  // none while the lamps are off
    LampGrid grid;

    // Opens the file and works all this out. Null, with the reason in `why`, when it cannot be used. Reads little: the
    // large sections are the loader's.
    static std::shared_ptr<const TrackModel> open(const std::filesystem::path& path, uint32_t time, const TrackLight& light, std::string& why);

    struct View {
        std::span<const Plane> planes;
        float eye[3];
        float detail = 1;       // distances count as this many times as far
        float least = 0;        // smaller things (their ball's radius) are left out
    };
    // Adds what `view` sees: to `seen` the numbers of the placed models, to `draws` what to draw them with, near things
    // first. `first`: the place of seen[0] in the card's list. Stops when `most` places are used up.
    void gather(const View& view, uint32_t first, uint32_t most, std::vector<uint32_t>& seen, std::vector<TrackDraw>& draws) const;
};

// The three pictures of what the sun sees around the camera, near to far: each is kept until the camera has left an
// eighth of its side behind it.
struct SunView {
    static constexpr uint32_t kSide = 2048, kViews = 3;
    static constexpr std::array<float, kViews> kHalf{22, 90, 700};  // metres to each side
    std::array<float, 16> matrix{};  // track to picture, columns first
    std::array<int64_t, 3> square{INT64_MAX, 0, 0};
    float texel = 0;                 // metres

    // False when the picture there is still good.
    bool follow(uint32_t which, const std::array<float, 3>& to_sun, const float eye[3]);
    std::array<Plane, 4> planes(uint32_t which) const;
};

// The light of the lamps on a car, for the game's two lights: what the two strongest give, and all others from everywhere.
struct CarLamps {
    struct One {
        std::array<float, 3> colour{}, to{0, 1, 0};
    };
    std::array<One, 2> strongest{};
    uint32_t count = 0;                // of `strongest`
    std::array<float, 3> others{};
};
CarLamps lamps_on(const TrackModel& track, const float at[3]);

// How the pictures fit the card: how many of the largest sizes each one leaves out so that all of them, with a sky, take
// at most `bytes`. Nothing when even 64 pixels a side do not fit.
std::optional<std::vector<uint8_t>> picture_cuts(std::span<const gt::track::Picture> pictures, uint64_t sky_bytes, uint64_t bytes);
uint64_t picture_bytes(uint32_t width, uint32_t height, uint32_t cut = 0);
inline uint32_t picture_sizes(uint32_t width, uint32_t height) { return static_cast<uint32_t>(std::bit_width(std::max(width, height))); }

// Of a sky as the file has it (E5B9G9R9, `width` x `height`): half-size pictures from 1024 wide down to 1x1, linear, without
// the sun's disc, which would shine a second time in everything that mirrors.
std::vector<std::vector<uint32_t>> mirrored_sky(std::span<const uint32_t> sky, uint32_t width, uint32_t height, float most);

} // namespace gt::platform
