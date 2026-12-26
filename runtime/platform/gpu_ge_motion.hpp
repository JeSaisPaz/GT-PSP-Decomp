// Where things were one game frame ago, for pictures between two game frames. MIT licensed; own code.
#pragma once

#include "platform/gpu_ge_draw.hpp"

#include <cstdint>
#include <vector>

namespace gt::platform {

// The batches of a game frame. ids: equal for the same mesh in the next frame, 0 when it cannot be told.
// contents: of its first vertices, to tell when the game writes them anew.
struct FrameDraws {
    std::vector<GeDraw> draws;
    std::vector<uint64_t> ids, contents;
};

// The part of a GeDraw that moves; shaders/gpu_ge_draw.glsl.
struct Pose {
    float world[3][4], view[3][4], proj[4][4], texm[3][4], uv[4];
};

struct Motion {
    std::vector<Pose> from;  // of each batch of the newer frame, in the older one
    bool cut = false;        // the camera jumped: nothing to be shown between the two
    uint32_t matched = 0;    // batches with a mesh in both frames
    bool known = false;      // the camera's motion, in its own coordinates:
    float angle = 0.0f, move[3] = {};  // radians, metres
};

// Batches without a match move with the camera: the game multiplies it into every world matrix, so what most
// matrices have in common between the frames is its motion. So do meshes whose vertices are new but whose matrix is
// not: the game has multiplied the camera into the vertices (the markings on the road).
// before: the motion one frame earlier, null when there is none.
Motion find_motion(const FrameDraws& older, const FrameDraws& newer, const Motion* before);

// When pictures are shown between game frames. A rate that is a multiple of 60 is timed from the arrival of each game
// frame: its k pictures show 1/k ... 1 of the way from the frame before, so the newer one is complete one picture before
// the next arrives (delay: a game frame less a picture). Other rates run with the clock, a whole game frame late.
// frame: how long the last game frame lasted, seconds.
// k, or 0 for a rate that runs with the clock.
uint32_t pictures_per_frame(uint32_t rate, float frame);
// The way from the older frame to the newer one, 0..1, `since` seconds after the newer arrived.
float picture_time(uint32_t rate, float frame, float since);

} // namespace gt::platform
