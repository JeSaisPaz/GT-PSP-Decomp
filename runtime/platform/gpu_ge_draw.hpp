// What one GPU batch draws with: the struct GeDraw of shaders/gpu_ge_draw.glsl, which has the comments. MIT; own code.
#pragma once

#include <cstdint>

namespace gt::platform {

struct GpuLight {
    float vec[4], att[4], spot[4], amb[4], dif[4], spec[4];
};
struct GeDraw {
    float world[3][4], view[3][4], proj[4][4], texm[3][4];
    float vp_scale[4], vp_centre[4], uv[4], fog[4];
    uint32_t vertex[4], offset[4];
    float material[4], emissive[4], mat_amb[4], mat_dif[4], mat_spec[4], ambient[4];
    GpuLight light[4];
    uint32_t flags[4], colour[4], tex[4];
    int32_t lod[4];
    uint32_t dither[4], colour_test[4];
    float track[3][4];
};
static_assert(sizeof(GeDraw) == 928);
inline constexpr uint32_t kVertexShade = 1u << 16;  // of vertex[3]
inline constexpr uint32_t kVertexModern = 1u << 17;  // likewise: what a model copied of the game's cars is lit as those of mods

} // namespace gt::platform
