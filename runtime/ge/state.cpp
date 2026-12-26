// GT native runtime: GE register file, saved context, raster state (MIT).
#include "ge/state.hpp"

#include <bit>

namespace gt::ge {
namespace {

inline uint32_t d24(uint32_t w) { return w & 0x00FFFFFFu; }
inline bool bit0(const CommandWords& cmd, uint32_t n) { return (cmd[n] & 1u) != 0; }
inline uint32_t rgb_a(uint32_t w, uint32_t a) { return d24(w) | (a << 24); }

// Saved-context command ranges (inclusive), in storage order from word 17.
struct Range { uint8_t first, last; };
constexpr Range kContextRanges[] = {
    {0x00, 0x02}, {0x10, 0x10}, {0x12, 0x28}, {0x2C, 0x33}, {0x36, 0x38}, {0x42, 0x4D},
    {0x50, 0x51}, {0x53, 0x58}, {0x5B, 0xB5}, {0xB8, 0xC3}, {0xC5, 0xD0}, {0xD2, 0xE9},
    {0xEB, 0xEC}, {0xEE, 0xEE}, {0xF0, 0xF6}, {0xF8, 0xF9},
};
constexpr uint32_t kRangeStart = 17;
constexpr uint32_t kMatrixStart = 226;
constexpr uint32_t kEndWord = 0x0C000000u;

inline uint32_t f24(float f) { return std::bit_cast<uint32_t>(f) >> 8; }

} // namespace

void apply_state_word(GeContext& c, uint32_t word) {
    const uint32_t op = word >> 24, data = d24(word);
    c.cmd[op] = word;
    switch (op) {
    case 0x01: c.vertex_addr = ge_address(c, data); break;
    case 0x02: c.index_addr = ge_address(c, data); break;
    case 0x13: c.offset_addr = data << 8; break;
    case 0x2B: ++c.uploads.bone; break;
    case 0x3B: ++c.uploads.world; break;
    case 0x3D: ++c.uploads.view; break;
    case 0x3F: ++c.uploads.projection; break;
    case 0x41: ++c.uploads.texgen; break;
    default: break;
    }
    update_transform_state(c.transform, op, data);
}

void save_context(const GeContext& c, uint32_t out[512]) {
    for (uint32_t i = 0; i < 512; ++i) out[i] = 0;
    out[5] = c.vertex_addr;
    out[6] = c.index_addr;
    out[7] = c.offset_addr;
    uint32_t w = kRangeStart;
    for (const Range& r : kContextRanges)
        for (uint32_t n = r.first; n <= r.last; ++n) out[w++] = (n << 24) | d24(c.cmd[n]);
    const TransformState& t = c.transform;
    w = kMatrixStart;
    out[w++] = 0x2Au << 24;
    for (const auto& m : t.bones)
        for (float f : m) out[w++] = (0x2Bu << 24) | f24(f);
    auto put = [&](uint32_t num, const float* m, uint32_t n) {
        out[w++] = num << 24;
        for (uint32_t i = 0; i < n; ++i) out[w++] = ((num + 1) << 24) | f24(m[i]);
    };
    put(0x3A, t.world.data(), 12);
    put(0x3C, t.view.data(), 12);
    put(0x3E, t.projection.data(), 16);
    put(0x40, t.texture.data(), 12);
    out[w++] = (0x2Au << 24) | (t.bone_cursor & 0x7Fu);
    out[w++] = (0x3Au << 24) | (t.world_cursor & 0xFu);
    out[w++] = (0x3Cu << 24) | (t.view_cursor & 0xFu);
    out[w++] = (0x3Eu << 24) | (t.projection_cursor & 0xFu);
    out[w++] = (0x40u << 24) | (t.texture_cursor & 0xFu);
    out[w] = kEndWord;  // word 384
}

bool restore_context(GeContext& c, const uint32_t in[512]) {
    uint32_t end = 0;
    for (uint32_t i = kMatrixStart; i < 512; ++i)
        if (in[i] == kEndWord) { end = i; break; }
    if (end == 0) return false;
    uint32_t w = kRangeStart;
    for (const Range& r : kContextRanges)
        for (uint32_t n = r.first; n <= r.last; ++n) c.cmd[n] = (n << 24) | d24(in[w++]);
    for (uint32_t i = kMatrixStart; i < end; ++i) apply_state_word(c, in[i]);
    c.vertex_addr = in[5];
    c.index_addr = in[6];
    c.offset_addr = in[7];
    return true;
}

GeState build_ge_state(const CommandWords& cmd) {
    GeState s;
    s.fb_addr = framebuffer_address(cmd);
    s.fb_stride = cmd[0x9D] & 0x7FCu;
    s.fb_format = static_cast<PixelFormat>(cmd[0xD2] & 3u);
    s.depth_addr = depthbuffer_address(cmd);
    s.depth_stride = cmd[0x9F] & 0x7FCu;

    s.scissor_x0 = static_cast<int32_t>(cmd[0xD4] & 0x3FFu);
    s.scissor_y0 = static_cast<int32_t>((cmd[0xD4] >> 10) & 0x3FFu);
    s.scissor_x1 = static_cast<int32_t>(cmd[0xD5] & 0x3FFu) + 1;
    s.scissor_y1 = static_cast<int32_t>((cmd[0xD5] >> 10) & 0x3FFu) + 1;

    s.cull_enable = bit0(cmd, 0x1D);
    s.cull_front_face = true;              // "front" below = the culled winding
    s.cull_front_ccw = bit0(cmd, 0x9B);    // 0 culls CW, 1 culls CCW (NDC, y down)

    const uint32_t mrgb = d24(cmd[0xE8]), ma = cmd[0xE9] & 0xFFu;
    s.mask_rgb = mrgb;
    s.mask_alpha = ma;
    s.color_write_mask = static_cast<uint8_t>(((mrgb & 0xFFu) != 0xFFu ? 1u : 0u) |
                                              (((mrgb >> 8) & 0xFFu) != 0xFFu ? 2u : 0u) |
                                              (((mrgb >> 16) & 0xFFu) != 0xFFu ? 4u : 0u) |
                                              (ma != 0xFFu ? 8u : 0u));
    s.blend_enable = bit0(cmd, 0x21);
    s.blend_src = cmd[0xDF] & 0xFu;
    s.blend_dst = (cmd[0xDF] >> 4) & 0xFu;
    s.blend_equation = (cmd[0xDF] >> 8) & 7u;
    s.blend_fix_src = rgb_a(cmd[0xE0], 0xFF);
    s.blend_fix_dst = rgb_a(cmd[0xE1], 0xFF);
    s.alpha_test_enable = bit0(cmd, 0x22);
    s.alpha_test_func = cmd[0xDB] & 7u;
    s.alpha_test_ref = (cmd[0xDB] >> 8) & 0xFFu;
    s.alpha_test_mask = (cmd[0xDB] >> 16) & 0xFFu;
    s.color_test_enable = bit0(cmd, 0x27);
    s.color_test_func = cmd[0xD8] & 3u;
    s.color_test_ref = d24(cmd[0xD9]);
    s.color_test_mask = d24(cmd[0xDA]);
    s.logic_op_enable = bit0(cmd, 0x28);
    s.logic_op = cmd[0xE6] & 0xFu;

    s.depth_test_enable = bit0(cmd, 0x23);
    s.depth_write_enable = s.depth_test_enable && !bit0(cmd, 0xE7);  // no z writes without ztest
    s.depth_func = cmd[0xDE] & 7u;
    s.depth_clamp_enable = bit0(cmd, 0x1C);
    s.stencil_test_enable = bit0(cmd, 0x24);
    s.stencil_func = cmd[0xDC] & 7u;
    s.stencil_ref = (cmd[0xDC] >> 8) & 0xFFu;
    s.stencil_mask = (cmd[0xDC] >> 16) & 0xFFu;
    s.stencil_write_mask = static_cast<uint8_t>(~ma);
    s.stencil_fail_op = cmd[0xDD] & 7u;
    s.stencil_zfail_op = (cmd[0xDD] >> 8) & 7u;
    s.stencil_zpass_op = (cmd[0xDD] >> 16) & 7u;

    s.dither_enable = bit0(cmd, 0x20);
    s.antialias_enable = bit0(cmd, 0x25);
    s.patch_cull_enable = bit0(cmd, 0x26);
    s.clear_mode = bit0(cmd, 0xD3);

    s.texture_enable = bit0(cmd, 0x1E);
    s.tex_func = cmd[0xC9] & 7u;
    s.tex_use_alpha = (cmd[0xC9] & 0x100u) != 0;
    s.tex_double_color = (cmd[0xC9] & 0x10000u) != 0;
    s.tex_env_color = rgb_a(cmd[0xCA], 0xFF);
    s.tex_min_filter = cmd[0xC6] & 1u;
    s.tex_mag_filter = (cmd[0xC6] >> 8) & 1u;
    s.tex_wrap_u = cmd[0xC7] & 1u;
    s.tex_wrap_v = (cmd[0xC7] >> 8) & 1u;
    s.tex_max_level = (cmd[0xC2] >> 16) & 7u;
    set_texture_level(s, cmd);

    s.fog_enable = bit0(cmd, 0x1F);
    s.fog_color = rgb_a(cmd[0xCF], 0xFF);
    s.fog_end = decode_float24(d24(cmd[0xCD]));
    s.fog_slope = decode_float24(d24(cmd[0xCE]));

    s.depth_range_min = static_cast<float>(cmd[0xD6] & 0xFFFFu) / 65535.0f;
    s.depth_range_max = static_cast<float>(cmd[0xD7] & 0xFFFFu) / 65535.0f;
    s.vp_xscale = decode_float24(d24(cmd[0x42]));
    s.vp_yscale = decode_float24(d24(cmd[0x43]));
    s.vp_zscale = decode_float24(d24(cmd[0x44]));
    s.vp_xcenter = decode_float24(d24(cmd[0x45]));
    s.vp_ycenter = decode_float24(d24(cmd[0x46]));
    s.vp_zcenter = decode_float24(d24(cmd[0x47]));
    s.vp_xoffset = static_cast<int32_t>(cmd[0x4C] & 0xFFFFu);
    s.vp_yoffset = static_cast<int32_t>(cmd[0x4D] & 0xFFFFu);
    for (uint32_t y = 0; y < 4; ++y)
        for (uint32_t x = 0; x < 4; ++x) {
            const int32_t n = static_cast<int32_t>((cmd[0xE2 + y] >> (4 * x)) & 0xFu);
            s.dither_matrix[y * 4 + x] = static_cast<int8_t>(n >= 8 ? n - 16 : n);
        }

    s.flat_shading = (cmd[0x50] & 1u) == 0;
    s.tex_filter_word = d24(cmd[0xC6]);
    s.tex_lod_slope = decode_float24(d24(cmd[0xD0]));

    if (s.clear_mode) {
        // Clear mode: CLEARMODE bits 8/9/10 select colour/alpha+stencil/depth
        // writes; every test, blend and texture stage is bypassed.
        const uint32_t cm = cmd[0xD3];
        s.color_write_mask = static_cast<uint8_t>(((cm & 0x100u) ? 7u : 0u) | ((cm & 0x200u) ? 8u : 0u));
        s.depth_write_enable = (cm & 0x400u) != 0;
        s.depth_test_enable = false;
        s.blend_enable = s.alpha_test_enable = s.color_test_enable = false;
        s.logic_op_enable = s.stencil_test_enable = s.fog_enable = s.texture_enable = false;
        s.cull_enable = false;
    }

    uint32_t f = 0;
    if (s.texture_enable) f |= kShaderTextureEnabled | kShaderTextureFunction;
    if (s.alpha_test_enable) f |= kShaderAlphaTest;
    if (s.fog_enable) f |= kShaderFog;
    if (s.fb_format != PixelFormat::Rgba8888) f |= kShaderFramebufferQuantize;
    if (s.logic_op_enable && s.logic_op != 3) f |= kShaderLogicOp;
    if (s.color_test_enable) f |= kShaderColorTest;
    if (s.stencil_test_enable) f |= kShaderStencilTest;
    if (s.depth_clamp_enable) f |= kShaderDepthClamp;
    s.shader_features = f;
    return s;
}

} // namespace gt::ge
