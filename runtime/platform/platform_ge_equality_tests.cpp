// Solid-quad per-fragment equality gate: raw Vulkan GE backend vs Exact
// software renderer runtime/ge/softraster (same GeState, same GeBackend draw
// stream, 1x headless). All attributes are uniform and the full-viewport
// quad is edge-free over the test scissor so only per-fragment semantics are
// compared (raster/interpolation deltas are GPU-mode ledger properties).
// MIT licensed; own code.
#include "core/guest.hpp"
#include "ge/softraster/softraster.hpp"
#include "platform/backend.hpp"
#include "platform/window.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

namespace ge = gt::ge;
using gt::platform::SdlGeBackend;

constexpr uint32_t kFbAddr = 0x040CC000u;
constexpr uint32_t kDepthAddr = 0x04180000u;
constexpr uint32_t kStride = 480;
constexpr uint32_t kW = 480;
constexpr uint32_t kH = 272;

uint8_t* vram_at(std::vector<uint8_t> &vram, uint32_t addr) {
    const uint32_t off = (addr - 0x04000000u) & 0x1FFFFFu;
    return vram.data() + off;
}

int x5(int c) { return (c << 3) | (c >> 2); }

std::vector<uint8_t> read_soft_rgba(const std::vector<uint8_t> &vram, ge::PixelFormat fmt) {
    std::vector<uint8_t> out(static_cast<size_t>(kW) * kH * 4);
    const uint8_t *base = vram.data() + ((kFbAddr - 0x04000000u) & 0x1FFFFFu);
    for (uint32_t y = 0; y < kH; ++y) {
        for (uint32_t x = 0; x < kW; ++x) {
            uint8_t *o = &out[(static_cast<size_t>(y) * kW + x) * 4];
            if (fmt == ge::PixelFormat::Rgba8888) {
                const uint8_t *p = base + (static_cast<size_t>(y) * kStride + x) * 4;
                o[0] = p[0]; o[1] = p[1]; o[2] = p[2]; o[3] = p[3];
            } else {
                const uint8_t *p = base + (static_cast<size_t>(y) * kStride + x) * 2;
                const uint32_t v = p[0] | (static_cast<uint32_t>(p[1]) << 8);
                if (fmt == ge::PixelFormat::Rgb565) {
                    const uint32_t r = v & 31u, g = (v >> 5) & 63u, b = (v >> 11) & 31u;
                    o[0] = static_cast<uint8_t>(x5(static_cast<int>(r)));
                    o[1] = static_cast<uint8_t>((g << 2) | (g >> 4));
                    o[2] = static_cast<uint8_t>(x5(static_cast<int>(b)));
                    o[3] = 0;
                } else if (fmt == ge::PixelFormat::Rgba5551) {
                    const uint32_t r = v & 31u, g = (v >> 5) & 31u, b = (v >> 10) & 31u;
                    o[0] = static_cast<uint8_t>(x5(static_cast<int>(r)));
                    o[1] = static_cast<uint8_t>(x5(static_cast<int>(g)));
                    o[2] = static_cast<uint8_t>(x5(static_cast<int>(b)));
                    o[3] = (v & 0x8000u) ? 255 : 0;
                } else {
                    o[0] = static_cast<uint8_t>((v & 15u) * 17u);
                    o[1] = static_cast<uint8_t>(((v >> 4) & 15u) * 17u);
                    o[2] = static_cast<uint8_t>(((v >> 8) & 15u) * 17u);
                    o[3] = static_cast<uint8_t>(((v >> 12) & 15u) * 17u);
                }
            }
        }
    }
    return out;
}

ge::Vertex full_tri_vertex(float x, float y, float z, uint32_t rgba, float u = 0.0f,
                           float v = 0.0f, float q = 1.0f, float fog = 1.0f) {
    ge::Vertex o;
    o.x = x; o.y = y; o.z = z; o.w = 1.0f;
    o.rgba = rgba;
    o.u = u; o.v = v; o.q = q; o.fog = fog;
    return o;
}

void draw_full_solid(ge::GeBackend &b, const ge::GeState &st, uint32_t rgba, float z,
                     float u = 0.0f, float v = 0.0f) {
    b.set_state(st);
    // Huge clip-space triangle strictly containing the viewport; uniform
    // attributes -> affine and perspective-correct interpolation coincide.
    const ge::Vertex verts[3] = {
        full_tri_vertex(-5.0f, -5.0f, z, rgba, u, v),
        full_tri_vertex(9.0f, -5.0f, z, rgba, u, v),
        full_tri_vertex(-5.0f, 9.0f, z, rgba, u, v),
    };
    b.draw(ge::Primitive::Triangles, verts, 3);
}

ge::GeState base_state(ge::PixelFormat fmt) {
    ge::GeState s;
    s.fb_addr = kFbAddr;
    s.fb_stride = kStride;
    s.fb_format = fmt;
    s.depth_addr = kDepthAddr;
    s.depth_stride = kStride;
    s.scissor_x0 = 224; s.scissor_y0 = 120; s.scissor_x1 = 256; s.scissor_y1 = 152;
    return s;
}

ge::GeState reset_state(ge::PixelFormat fmt) {
    ge::GeState s = base_state(fmt);
    s.scissor_x0 = 0; s.scissor_y0 = 0; s.scissor_x1 = kW; s.scissor_y1 = kH;
    return s;
}

int g_failures = 0;
int g_cases = 0;
const char *g_path = "?";

bool compare_case(const char *name, ge::PixelFormat fmt, const std::vector<uint8_t> &vk,
                  const std::vector<uint8_t> &soft) {
    ++g_cases;
    if (vk.size() != soft.size()) {
        std::fprintf(stderr, "FAIL %s [%s] fmt=%u size mismatch\n", name, g_path, unsigned(fmt));
        ++g_failures;
        return false;
    }
    size_t diff = 0;
    int maxd = 0;
    size_t first = 0;
    for (size_t i = 0; i < vk.size(); ++i) {
        if (vk[i] != soft[i]) {
            ++diff;
            const int d = std::abs(int(vk[i]) - int(soft[i]));
            if (d > maxd) maxd = d;
            if (!first) first = i;
        }
    }
    if (diff != 0) {
        const size_t px = first / 4;
        const uint32_t x = static_cast<uint32_t>(px % kW);
        const uint32_t y = static_cast<uint32_t>(px / kW);
        std::fprintf(stderr,
                     "FAIL %s [%s] fmt=%u diff_bytes=%zu max_delta=%d first_px=(%u,%u) "
                     "vk=%u,%u,%u,%u soft=%u,%u,%u,%u\n",
                     name, g_path, unsigned(fmt), diff, maxd, x, y, vk[first - first % 4],
                     vk[first - first % 4 + 1], vk[first - first % 4 + 2], vk[first - first % 4 + 3],
                     soft[first - first % 4], soft[first - first % 4 + 1],
                     soft[first - first % 4 + 2], soft[first - first % 4 + 3]);
        ++g_failures;
        return false;
    }
    return true;
}

struct Harness {
    std::vector<uint8_t> ram;
    std::vector<uint8_t> vram;
    gt::GuestView guest;
    ge::SoftRaster soft;
    SdlGeBackend vk;
    gt::platform::Window window;
    ge::TextureHandle softTex = ge::kNoTexture;
    ge::TextureHandle vkTex = ge::kNoTexture;

    Harness() : ram(64u << 20, 0), vram(2u << 20, 0),
                guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(),
                      static_cast<uint32_t>(vram.size())},
                soft(guest) {}
};

bool setup(Harness &h, bool forceFallback) {
    if (SDL_GetEnvironmentVariable(SDL_GetEnvironment(), "SDL_VIDEODRIVER") == nullptr) {
        SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "offscreen", SDL_HINT_OVERRIDE);
    }
    gt::platform::WindowOptions wo;
    wo.headless = true;
    wo.internal_scale = 1;
    if (!h.window.create("ge_equality", wo)) {
        std::fprintf(stderr, "window create failed\n");
        return false;
    }
    gt::platform::BackendOptions bo;
    bo.internal_scale = 1;
    bo.force_copy_fallback = forceFallback;
    if (!h.vk.init(&h.window, bo)) {
        std::fprintf(stderr, "backend init failed\n");
        return false;
    }
    g_path = h.vk.framebuffer_read_path();
    // 64x64 RGBA8 texture with a known pattern.
    std::vector<uint8_t> tex(64u * 64u * 4u);
    for (uint32_t y = 0; y < 64; ++y) {
        for (uint32_t x = 0; x < 64; ++x) {
            uint8_t *p = &tex[(y * 64 + x) * 4];
            p[0] = static_cast<uint8_t>(16 + (x * 3 + y) % 200);
            p[1] = static_cast<uint8_t>(200 - (y * 2) % 150);
            p[2] = static_cast<uint8_t>(32 + (x * 5) % 200);
            p[3] = static_cast<uint8_t>((x + y) % 2 ? 255 : 128);
        }
    }
    ge::TextureLevel lvl{};
    lvl.rgba8 = tex.data();
    lvl.width = 64;
    lvl.height = 64;
    ge::TextureUpload up{};
    up.levels = &lvl;
    up.level_count = 1;
    h.vkTex = h.vk.upload_texture(up);
    h.softTex = h.soft.upload_texture(up);
    return h.vkTex != ge::kNoTexture && h.softTex != ge::kNoTexture;
}

// Runs a case on both backends (clean full clear, then body) and compares the
// complete 480x272 RGBA framebuffer.
bool run_both(Harness &h, const std::string &name, ge::PixelFormat fmt,
              const std::function<void(ge::GeBackend &, ge::TextureHandle)> &body) {
    const ge::GeState rst = reset_state(fmt);
    for (ge::GeBackend *b : {static_cast<ge::GeBackend *>(&h.vk),
                             static_cast<ge::GeBackend *>(&h.soft)}) {
        b->begin_frame(kFbAddr, kStride, fmt);
        b->set_state(rst);
        ge::ClearDesc cd{};
        cd.color = true;
        cd.alpha = true;
        cd.depth = true;
        cd.rgba = 0;
        cd.depth_value = 0.0f;
        b->clear(cd);
        body(*b, b == &h.vk ? h.vkTex : h.softTex);
        b->end_frame();
    }
    std::vector<uint8_t> vk;
    uint32_t w = 0, hgt = 0;
    if (!h.vk.read_target(kFbAddr, vk, w, hgt) || w != kW || hgt != kH) {
        std::fprintf(stderr, "FAIL %s [%s] read_target failed\n", name.c_str(), g_path);
        ++g_failures;
        return false;
    }
    std::vector<uint8_t> soft = read_soft_rgba(h.vram, fmt);
    return compare_case(name.c_str(), fmt, vk, soft);
}

void measure_pair(Harness &h, const char *name, ge::PixelFormat fmt,
                  const std::function<void(ge::GeBackend &, ge::TextureHandle)> &body) {
    const ge::GeState rst = reset_state(fmt);
    for (ge::GeBackend *b : {static_cast<ge::GeBackend *>(&h.vk),
                             static_cast<ge::GeBackend *>(&h.soft)}) {
        b->begin_frame(kFbAddr, kStride, fmt);
        b->set_state(rst);
        ge::ClearDesc cd{};
        cd.color = true; cd.alpha = true; cd.depth = true;
        b->clear(cd);
        body(*b, b == &h.vk ? h.vkTex : h.softTex);
        b->end_frame();
    }
    std::vector<uint8_t> vk;
    uint32_t w = 0, hgt = 0;
    if (!h.vk.read_target(kFbAddr, vk, w, hgt)) return;
    const std::vector<uint8_t> soft = read_soft_rgba(h.vram, fmt);
    size_t diff_pixels = 0, diff_bytes = 0;
    int maxd = 0;
    double sum = 0.0;
    for (size_t px = 0; px < static_cast<size_t>(kW) * kH; ++px) {
        bool changed = false;
        for (int c = 0; c < 4; ++c) {
            const int d = std::abs(int(vk[px * 4 + c]) - int(soft[px * 4 + c]));
            if (d) { changed = true; ++diff_bytes; sum += d; if (d > maxd) maxd = d; }
        }
        if (changed) ++diff_pixels;
    }
    std::printf("gpu_mode_measure %s fmt=%u diff_pixels=%zu/%u diff_bytes=%zu max_delta=%d "
                "mean_abs_channel=%.4f\n",
                name, unsigned(fmt), diff_pixels, kW * kH, diff_bytes, maxd,
                diff_bytes ? sum / double(diff_bytes) : 0.0);
}

void run_measurements(Harness &h) {
    const ge::PixelFormat fmt = ge::PixelFormat::Rgba8888;
    // Attribute interpolation: uniform w=1 but varying vertex colour (GPU
    // float interpolation vs softraster 12.4 fixed-point planes).
    measure_pair(h, "color_gradient_w1", fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
        ge::GeState s = base_state(fmt);
        ge::Vertex v[3];
        v[0] = full_tri_vertex(-5.0f, -5.0f, 0.5f, 0xFF0000FFu);
        v[1] = full_tri_vertex(9.0f, -5.0f, 0.5f, 0xFF00FF00u);
        v[2] = full_tri_vertex(-5.0f, 9.0f, 0.5f, 0xFFFF0000u);
        b.set_state(s);
        b.draw(ge::Primitive::Triangles, v, 3);
    });
    // Perspective-correct float attribute interpolation (varying w) vs the
    // softraster screen-affine colour plane.
    measure_pair(h, "color_gradient_perspective_w", fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
        ge::GeState s = base_state(fmt);
        ge::Vertex v[3];
        v[0] = full_tri_vertex(-5.0f, -5.0f, 0.5f, 0xFF0000FFu);
        v[0].w = 1.0f;
        v[1] = full_tri_vertex(27.0f, -15.0f, 1.5f, 0xFF00FF00u);
        v[1].w = 3.0f;
        v[2] = full_tri_vertex(-10.0f, 18.0f, 1.0f, 0xFFFF0000u);
        v[2].w = 2.0f;
        b.set_state(s);
        b.draw(ge::Primitive::Triangles, v, 3);
    });
    // Triangle edge coverage / fill rule.
    measure_pair(h, "triangle_edges", fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
        ge::GeState s = base_state(fmt);
        ge::Vertex v[3];
        v[0] = full_tri_vertex(-0.05f, -0.05f, 0.5f, 0xFFFFFFFFu);
        v[1] = full_tri_vertex(0.08f, -0.02f, 0.5f, 0xFFFFFFFFu);
        v[2] = full_tri_vertex(-0.01f, 0.09f, 0.5f, 0xFFFFFFFFu);
        b.set_state(s);
        b.draw(ge::Primitive::Triangles, v, 3);
    });
    // GPU line rasterisation vs softraster DDA.
    measure_pair(h, "line_dda_vs_gpu", fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
        ge::GeState s = base_state(fmt);
        ge::Vertex v[2];
        v[0] = full_tri_vertex(-0.06f, -0.10f, 0.5f, 0xFFFFFFFFu);
        v[1] = full_tri_vertex(0.06f, 0.10f, 0.5f, 0xFFFFFFFFu);
        b.set_state(s);
        b.draw(ge::Primitive::Lines, v, 2);
    });
    // GPU point rasterisation vs softraster point_at (pixel centre).
    measure_pair(h, "point", fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
        ge::GeState s = base_state(fmt);
        ge::Vertex v;
        v = full_tri_vertex(0.0f, 0.0f, 0.5f, 0xFFFFFFFFu);
        b.set_state(s);
        b.draw(ge::Primitive::Points, &v, 1);
    });
}

void draw_bg(ge::GeBackend &b, const ge::GeState &st, uint32_t rgba, float z, bool writeDepth) {
    ge::GeState s = st;
    s.blend_enable = false;
    s.logic_op_enable = false;
    s.dither_enable = false;
    s.alpha_test_enable = false;
    s.color_test_enable = false;
    s.stencil_test_enable = false;
    s.depth_test_enable = writeDepth;
    s.depth_write_enable = writeDepth;
    s.depth_func = 1;
    s.depth_range_min = 0.0f;
    s.depth_range_max = 1.0f;
    s.mask_rgb = 0;
    s.mask_alpha = 0;
    s.color_write_mask = 0xF;
    draw_full_solid(b, s, rgba, z);
}

const uint32_t kBg = 0x80604020u;     // R=0x20 G=0x40 B=0x60 A=0x80
const uint32_t kFg = 0xC880E678u;     // R=0x78 G=0xE6 B=0x80 A=0xC8

} // namespace

int main(int argc, char **argv) {
    bool forceFallback = false;
    bool measureOnly = false;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--fallback") == 0) forceFallback = true;
        if (std::strcmp(argv[i], "--measure-gpu-mode") == 0) measureOnly = true;
    }
    Harness h;
    if (!setup(h, forceFallback)) return 2;
    std::printf("platform_ge_equality_tests: framebuffer_read_path=%s scale=1\n", g_path);
    if (measureOnly) {
        run_measurements(h);
        h.vk.shutdown();
        h.window.destroy();
        return 0;
    }
    // Pacer skip signal: display-target rasterisation and present skipped,
    // render-to-texture target at another address still renders.
    {
        const ge::PixelFormat fmt = ge::PixelFormat::Rgba8888;
        const uint32_t rtAddr = 0x04080000u;
        ge::GeState rst = reset_state(fmt);
        h.vk.set_display_target(kFbAddr);
        h.vk.set_skip_display_frame(true);
        h.vk.begin_frame(kFbAddr, kStride, fmt);
        h.vk.set_state(rst);
        h.vk.clear(ge::ClearDesc{true, true, true, 0xFFFF0000u, 0.0f});
        draw_full_solid(h.vk, base_state(fmt), 0xFF00FF00u, 0.5f);
        h.vk.end_frame();
        std::vector<uint8_t> skipped;
        uint32_t sw = 0, sh = 0;
        bool skip_ok = h.vk.read_target(kFbAddr, skipped, sw, sh) &&
                       std::all_of(skipped.begin(), skipped.end(), [](uint8_t v) { return v == 0; });
        ge::GeState rt = base_state(fmt);
        rt.fb_addr = rtAddr;
        h.vk.begin_frame(rtAddr, kStride, fmt);
        h.vk.set_state(rt);
        ge::Vertex v[3] = {full_tri_vertex(-5, -5, 0.5f, 0xFFFFFFFFu),
                           full_tri_vertex(9, -5, 0.5f, 0xFFFFFFFFu),
                           full_tri_vertex(-5, 9, 0.5f, 0xFFFFFFFFu)};
        h.vk.draw(ge::Primitive::Triangles, v, 3);
        h.vk.end_frame();
        std::vector<uint8_t> rtPixels;
        skip_ok = skip_ok && h.vk.read_target(rtAddr, rtPixels, sw, sh) &&
                  std::any_of(rtPixels.begin(), rtPixels.end(), [](uint8_t x) { return x != 0; });
        h.vk.set_skip_display_frame(false);
        h.vk.begin_frame(kFbAddr, kStride, fmt);
        h.vk.set_state(rst);
        draw_full_solid(h.vk, base_state(fmt), 0xFF00FF00u, 0.5f);
        h.vk.end_frame();
        std::vector<uint8_t> drawn;
        skip_ok = skip_ok && h.vk.read_target(kFbAddr, drawn, sw, sh) &&
                  std::any_of(drawn.begin(), drawn.end(), [](uint8_t x) { return x != 0; });
        std::printf("platform_ge_equality_tests: %s path=%s skip_signal=%s\n",
                    g_failures == 0 ? "PASS" : "FAIL", g_path, skip_ok ? "ok" : "FAIL");
        if (!skip_ok) ++g_failures;
    }

    const ge::PixelFormat formats[4] = {ge::PixelFormat::Rgb565, ge::PixelFormat::Rgba5551,
                                        ge::PixelFormat::Rgba4444, ge::PixelFormat::Rgba8888};

    // 1. Blend equations 0..5, factors 0..10 (including 2x alpha 6..9 and FIX
    //    10 with distinct src/dst colours), over a background so dst is nonzero.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        const char *fname = fi == 0 ? "565" : fi == 1 ? "5551" : fi == 2 ? "4444" : "8888";
        for (int eq = 0; eq <= 5; ++eq) {
            const int pairs[][2] = {{0, 0}, {1, 2}, {2, 3}, {4, 5}, {6, 7}, {8, 9}, {10, 10},
                                    {3, 10}, {10, 4}};
            for (const auto &pr : pairs) {
                ge::GeState s = base_state(fmt);
                s.blend_enable = true;
                s.blend_equation = static_cast<uint8_t>(eq);
                s.blend_src = static_cast<uint8_t>(pr[0]);
                s.blend_dst = static_cast<uint8_t>(pr[1]);
                s.blend_fix_src = 0x40302010u;
                s.blend_fix_dst = 0xC0A08060u;
                char name[96];
                std::snprintf(name, sizeof(name), "blend_%s_eq%d_src%d_dst%d", fname, eq, pr[0], pr[1]);
                run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
                    ge::GeState bg = base_state(fmt);
                    draw_bg(b, bg, kBg, 0.4f, false);
                    draw_full_solid(b, s, kFg, 0.5f);
                });
            }
        }
    }
    // 2. Blend with separate FIX src/dst and equations 1/2 (negative terms).
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        for (int eq = 0; eq <= 5; ++eq) {
            ge::GeState s = base_state(fmt);
            s.blend_enable = true;
            s.blend_equation = static_cast<uint8_t>(eq);
            s.blend_src = 10;
            s.blend_dst = 10;
            s.blend_fix_src = 0x2010F030u;
            s.blend_fix_dst = 0xD04090E0u;
            char name[80];
            std::snprintf(name, sizeof(name), "blend_fix_%u_eq%d", unsigned(fmt), eq);
            run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
                ge::GeState bg = base_state(fmt);
                draw_bg(b, bg, kBg, 0.4f, false);
                draw_full_solid(b, s, kFg, 0.5f);
            });
        }
    }
    // 3. Logic ops 0..15 with dither off/on and formats.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        for (int op = 0; op < 16; ++op) {
            for (int dith = 0; dith < 2; ++dith) {
                ge::GeState s = base_state(fmt);
                s.logic_op_enable = true;
                s.logic_op = static_cast<uint8_t>(op);
                s.dither_enable = dith != 0;
                for (int k = 0; k < 16; ++k) s.dither_matrix[k] = static_cast<int8_t>((k % 7) - 3);
                char name[80];
                std::snprintf(name, sizeof(name), "logic_%u_op%d_d%d", unsigned(fmt), op, dith);
                run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
                    ge::GeState bg = base_state(fmt);
                    draw_bg(b, bg, kBg, 0.4f, false);
                    draw_full_solid(b, s, kFg, 0.5f);
                });
            }
        }
    }
    // 4. Mask protection (partial bits) and channel write masks across formats.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        const uint32_t masks[][2] = {{0x808080u, 0x0F0F0Fu}, {0x0F0F0Fu, 0x808080u},
                                     {0xFFFF00u, 0x0000FFu}, {0x000000u, 0x000000u}};
        for (int mi = 0; mi < 4; ++mi) {
            ge::GeState s = base_state(fmt);
            s.mask_rgb = masks[mi][0] & 0xFFFFFFu;
            s.mask_alpha = masks[mi][1] & 0xFFu;
            s.color_write_mask = 0x0;
            s.blend_enable = true;
            s.blend_equation = 0;
            s.blend_src = 2;
            s.blend_dst = 5;
            char name[80];
            std::snprintf(name, sizeof(name), "mask_%u_m%d", unsigned(fmt), mi);
            run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
                ge::GeState bg = base_state(fmt);
                draw_bg(b, bg, kBg, 0.4f, false);
                draw_full_solid(b, s, kFg, 0.5f);
            });
        }
    }
    // 5. Alpha test / colour test functions and masks.
    for (int f = 0; f < 8; ++f) {
        for (int k = 0; k < 2; ++k) {
            ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
            s.alpha_test_enable = true;
            s.alpha_test_func = static_cast<uint8_t>(f);
            s.alpha_test_ref = k ? 0x80 : 0xD0;
            s.alpha_test_mask = k ? 0xF0 : 0xFF;
            char name[64];
            std::snprintf(name, sizeof(name), "alpha_test_f%d_v%d", f, k);
            run_both(h, name, ge::PixelFormat::Rgba8888, [&](ge::GeBackend &b, ge::TextureHandle) {
                ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
                draw_bg(b, bg, kBg, 0.4f, false);
                draw_full_solid(b, s, kFg, 0.5f);
            });
        }
    }
    for (int f = 0; f < 4; ++f) {
        ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
        s.color_test_enable = true;
        s.color_test_func = static_cast<uint8_t>(f);
        s.color_test_ref = 0x6080E0u;
        s.color_test_mask = (f & 1) ? 0x00FF00u : 0xFFFFFFu;
        char name[64];
        std::snprintf(name, sizeof(name), "color_test_f%d", f);
        run_both(h, name, ge::PixelFormat::Rgba8888, [&](ge::GeBackend &b, ge::TextureHandle) {
            ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
            draw_bg(b, bg, kBg, 0.4f, false);
            draw_full_solid(b, s, kFg, 0.5f);
        });
    }
    // 6. Dithering matrices (negative and positive entries) across formats.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        const int8_t mats[2][16] = {
            {-8, 0, 1, 2, 3, 4, 5, 6, 7, -1, -2, -3, -4, -5, -6, -7},
            {7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -5, -6, -7, -8}};
        for (int mi = 0; mi < 2; ++mi) {
            ge::GeState s = base_state(fmt);
            s.dither_enable = true;
            for (int k = 0; k < 16; ++k) s.dither_matrix[k] = mats[mi][k];
            char name[64];
            std::snprintf(name, sizeof(name), "dither_%u_m%d", unsigned(fmt), mi);
            run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
                ge::GeState bg = base_state(fmt);
                draw_bg(b, bg, kBg, 0.4f, false);
                draw_full_solid(b, s, kFg, 0.5f);
            });
        }
    }
    // 7. Framebuffer quantisation (all 16-bit formats) with blend/logic/dither
    //    combined, and alpha/stencil coupling in framebuffer alpha.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        ge::GeState s = base_state(fmt);
        s.blend_enable = true;
        s.blend_equation = 0;
        s.blend_src = 2;
        s.blend_dst = 7;
        s.dither_enable = true;
        s.logic_op_enable = true;
        s.logic_op = 6;
        for (int k = 0; k < 16; ++k) s.dither_matrix[k] = static_cast<int8_t>((k % 9) - 4);
        char name[64];
        std::snprintf(name, sizeof(name), "quant_combo_%u", unsigned(fmt));
        run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
            ge::GeState bg = base_state(fmt);
            draw_bg(b, bg, kBg, 0.4f, false);
            draw_full_solid(b, s, kFg, 0.5f);
        });
    }
    // 8. Stencil test/ops and coupling into 8-bit framebuffer alpha.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        for (int op = 0; op <= 5; ++op) {
            ge::GeState s = base_state(fmt);
            s.stencil_test_enable = true;
            s.stencil_func = 1;  // always
            s.stencil_ref = 0xA5;
            s.stencil_mask = 0xF0;
            s.stencil_write_mask = 0x3C;
            s.stencil_zpass_op = static_cast<uint8_t>(op);
            s.stencil_fail_op = 2;
            s.stencil_zfail_op = 4;
            char name[64];
            std::snprintf(name, sizeof(name), "stencil_%u_op%d", unsigned(fmt), op);
            run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
                ge::GeState bg = base_state(fmt);
                draw_bg(b, bg, 0x80FF4020u, 0.4f, false);
                draw_full_solid(b, s, kFg, 0.5f);
            });
        }
    }
    // Stencil fail / depth fail paths (fail vs zpass ops).
    for (int pass = 0; pass < 2; ++pass) {
        ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
        s.stencil_test_enable = true;
        s.stencil_func = 2;  // ==
        s.stencil_ref = 0x40;
        s.stencil_mask = 0xFF;
        s.stencil_write_mask = 0xFF;
        s.stencil_fail_op = 4;
        s.stencil_zfail_op = 5;
        s.stencil_zpass_op = 2;
        s.depth_test_enable = true;
        s.depth_write_enable = pass != 0;
        s.depth_func = pass == 0 ? 4 : 5;  // < (fails at equal) / <=
        char name[64];
        std::snprintf(name, sizeof(name), "stencil_depth_path_%d", pass);
        run_both(h, name, ge::PixelFormat::Rgba8888, [&](ge::GeBackend &b, ge::TextureHandle) {
            ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
            draw_bg(b, bg, 0x40808080u, 0.5f, true);
            draw_full_solid(b, s, kFg, 0.5f);
        });
    }
    // 9. Depth test funcs, depth write and depth range min/max (integer 16-bit).
    for (int f = 0; f < 8; ++f) {
        ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
        s.depth_test_enable = true;
        s.depth_write_enable = (f & 1) != 0;
        s.depth_func = static_cast<uint8_t>(f);
        char name[64];
        std::snprintf(name, sizeof(name), "depth_func_%d", f);
        run_both(h, name, ge::PixelFormat::Rgba8888, [&](ge::GeBackend &b, ge::TextureHandle) {
            ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
            draw_bg(b, bg, 0x80202020u, 0.4f, true);
            draw_full_solid(b, s, kFg, 0.5f);
        });
    }
    const float zvals[] = {0.25f, 0.5f, 0.75f};
    const float ranges[][2] = {{0.0f, 1.0f}, {0.6f, 0.9f}, {0.4f, 0.6f}, {0.5f, 0.5f}};
    for (float z : zvals) {
        for (int r = 0; r < 4; ++r) {
            ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
            s.depth_range_min = ranges[r][0];
            s.depth_range_max = ranges[r][1];
            char name[96];
            std::snprintf(name, sizeof(name), "depth_range_z%.2f_r%d", z, r);
            run_both(h, name, ge::PixelFormat::Rgba8888, [&](ge::GeBackend &b, ge::TextureHandle) {
                ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
                draw_bg(b, bg, kBg, 0.4f, false);
                draw_full_solid(b, s, kFg, z);
            });
        }
    }
    // Depth clamp: vertex z outside [0,1] is clamped when depth_clamp_enable.
    for (int clamp = 0; clamp < 2; ++clamp) {
        ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
        s.depth_clamp_enable = clamp != 0;
        s.depth_range_min = 0.0f;
        s.depth_range_max = 1.0f;
        char name[64];
        std::snprintf(name, sizeof(name), "depth_clamp_%d", clamp);
        run_both(h, name, ge::PixelFormat::Rgba8888, [&](ge::GeBackend &b, ge::TextureHandle) {
            ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
            draw_bg(b, bg, kBg, 0.4f, false);
            draw_full_solid(b, s, kFg, 1.5f);
        });
    }
    // 10. Texture functions (uniform UV at a texel centre, nearest) plus alpha
    //     test / double colour / env colour.
    for (int tf = 0; tf < 5; ++tf) {
        for (int ua = 0; ua < 2; ++ua) {
            ge::GeState s = base_state(ge::PixelFormat::Rgba8888);
            s.texture_enable = true;
            s.texture = 0;  // patched per backend by body
            s.tex_func = static_cast<uint8_t>(tf);
            s.tex_use_alpha = ua != 0;
            s.tex_double_color = (tf & 1) != 0;
            s.tex_env_color = 0xFF000000u | 0x4080C0u;
            s.tex_wrap_u = 0;
            s.tex_wrap_v = 0;
            char name[64];
            std::snprintf(name, sizeof(name), "tex_f%d_ua%d", tf, ua);
            run_both(h, name, ge::PixelFormat::Rgba8888,
                     [&](ge::GeBackend &b, ge::TextureHandle tex) {
                         ge::GeState bg = base_state(ge::PixelFormat::Rgba8888);
                         draw_bg(b, bg, kBg, 0.4f, false);
                         s.texture = tex;
                         // texel (16,32) centre in a 64x64 texture (u=16.5/64, v=32.5/64)
                         draw_full_solid(b, s, kFg, 0.5f, 16.5f / 64.0f, 32.5f / 64.0f);
                     });
        }
    }
    // 11. Clear (color/alpha/depth) and copy (with flip_y) paths.
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        char name[64];
        std::snprintf(name, sizeof(name), "clear_%d", fi);
        run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
            ge::GeState s = base_state(fmt);
            s.scissor_x0 = 0; s.scissor_y0 = 0; s.scissor_x1 = 200; s.scissor_y1 = 150;
            b.set_state(s);
            ge::ClearDesc cd{};
            cd.color = true;
            cd.alpha = true;
            cd.depth = true;
            cd.rgba = 0x80C04020u;
            cd.depth_value = 0.5f;
            b.clear(cd);
        });
        ge::GeState cs = base_state(fmt);
        cs.scissor_x0 = 0; cs.scissor_y0 = 0; cs.scissor_x1 = kW; cs.scissor_y1 = kH;
        char cname[64];
        std::snprintf(cname, sizeof(cname), "copy_%d", fi);
        run_both(h, cname, fmt, [&](ge::GeBackend &b, ge::TextureHandle tex) {
            b.set_state(cs);
            ge::CopyDesc cp{};
            cp.src = tex;
            cp.src_x = 2; cp.src_y = 3;
            cp.dst_x = 10; cp.dst_y = 12;
            cp.width = 31; cp.height = 21;
            cp.flip_y = true;
            b.copy(cp);
        });
    }
    // 12. Clear-mode draw path (no tests/texture/blend; raw masks; depth).
    for (int fi = 0; fi < 4; ++fi) {
        const ge::PixelFormat fmt = formats[fi];
        ge::GeState s = base_state(fmt);
        s.clear_mode = true;
        s.depth_write_enable = true;
        s.mask_rgb = 0x00FFFFu;
        s.mask_alpha = 0x0Fu;
        s.blend_enable = true;  // must be ignored in clear mode
        char name[64];
        std::snprintf(name, sizeof(name), "clear_mode_draw_%d", fi);
        run_both(h, name, fmt, [&](ge::GeBackend &b, ge::TextureHandle) {
            draw_full_solid(b, s, kFg, 0.25f);
        });
    }

    run_measurements(h);
    std::printf("platform_ge_equality_tests: %s path=%s cases=%d failures=%d\n",
                g_failures == 0 ? "PASS" : "FAIL", g_path, g_cases, g_failures);
    h.vk.shutdown();
    h.window.destroy();
    return g_failures == 0 ? 0 : 1;
}
