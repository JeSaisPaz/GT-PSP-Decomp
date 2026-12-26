// Software reference rasterizer tests (tools/ge/softraster.*). MIT licensed.
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <vector>

#include "../../../tools/ge/softraster.hpp"
#include "ge/gemath.hpp"
#include "ge/texture.hpp"

using namespace gt::ge;

static int g_failures = 0;
#define CHECK_EQ(a, b)                                                                     \
    do {                                                                                   \
        const auto va = (a);                                                               \
        const auto vb = (b);                                                               \
        if (!(va == vb)) {                                                                 \
            std::fprintf(stderr, "FAIL %s:%d: %s == %s (0x%llx vs 0x%llx)\n", __FILE__,     \
                         __LINE__, #a, #b, (unsigned long long)va, (unsigned long long)vb); \
            ++g_failures;                                                                  \
        }                                                                                  \
    } while (0)

namespace {

constexpr uint32_t kFb = 0x04000000u, kZ = 0x04100000u;

struct Rig {
    std::vector<uint8_t> ram = std::vector<uint8_t>(1 << 20), vram = std::vector<uint8_t>(2 << 20);
    gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    SoftRaster sr{guest};
    GeState st;
    Rig(PixelFormat fmt) {
        sr.begin_frame(kFb, 512, fmt);
        st.fb_addr = kFb;
        st.fb_stride = 512;
        st.fb_format = fmt;
        st.depth_addr = kZ;
        st.depth_stride = 512;
        sr.set_state(st);
    }
    uint32_t px(int x, int y) { return sr.read_framebuffer(kFb, 512, st.fb_format, 480, 272)[y * 480 + x]; }
    uint16_t z(int x, int y) {
        const uint32_t off = 0x100000 + (detail::swizzle_depth_y(static_cast<uint32_t>(y)) * 512u +
                                         detail::swizzle_depth_x(static_cast<uint32_t>(x))) * 2u;
        return static_cast<uint16_t>(vram[off] | (vram[off + 1] << 8));
    }
};

// Through-mode style vertex at screen pixel (sx, sy).
Vertex sv(float sx, float sy, uint32_t rgba, float u = 0, float v = 0, float z = 0) {
    Vertex o;
    o.x = sx / 240.0f - 1.0f;
    o.y = sy / 136.0f - 1.0f;
    o.z = z;
    o.rgba = rgba;
    o.u = u;
    o.v = v;
    return o;
}

void quad(SoftRaster& sr, float x0, float y0, float x1, float y1, uint32_t c, float z = 0) {
    const Vertex v[6] = {sv(x0, y0, c, 0, 0, z), sv(x1, y0, c, 1, 0, z), sv(x1, y1, c, 1, 1, z),
                         sv(x0, y0, c, 0, 0, z), sv(x1, y1, c, 1, 1, z), sv(x0, y1, c, 0, 1, z)};
    sr.draw(Primitive::Triangles, v, 6);
}

void test_fill_and_coverage() {
    Rig r(PixelFormat::Rgba8888);
    quad(r.sr, 10, 10, 20, 15, 0xFF0000FFu);
    CHECK_EQ(r.px(10, 10), 0xFF0000FFu);
    CHECK_EQ(r.px(19, 14), 0xFF0000FFu);
    CHECK_EQ(r.px(20, 14), 0xFF000000u);  // right edge exclusive
    CHECK_EQ(r.px(19, 15), 0xFF000000u);  // bottom edge exclusive
    CHECK_EQ(r.px(9, 10), 0xFF000000u);
    CHECK_EQ(r.sr.stats().pixels_written, 50u);  // shared diagonal not drawn twice

    // Scissor clips.
    r.st.scissor_x0 = 30; r.st.scissor_x1 = 32;
    r.sr.set_state(r.st);
    quad(r.sr, 0, 0, 100, 2, 0xFF00FF00u);
    CHECK_EQ(r.px(29, 0), 0xFF000000u);
    CHECK_EQ(r.px(30, 0), 0xFF00FF00u);
    CHECK_EQ(r.px(32, 0), 0xFF000000u);
}

void test_textured_clut_5551() {
    Rig r(PixelFormat::Rgba5551);
    // 2x2 CLUT8 texture decoded through the texture module, then sampled nearest.
    std::vector<uint8_t> clut(1024);
    const uint32_t colors[4] = {0xFF0000FFu, 0xFF00FF00u, 0xFFFF0000u, 0x00FFFFFFu};
    std::memcpy(clut.data(), colors, 16);
    const ClutDesc cd = ClutDesc::from_word(3u | (0xFFu << 8), clut.data(), 1024);
    const uint8_t idx[4] = {0, 1, 2, 3};
    uint32_t texels[4];
    decode_texture_level(TexFormat::Clut8, false, idx, 2, 2, 2, &cd, texels);
    TextureLevel lv{reinterpret_cast<const uint8_t*>(texels), 2, 2};
    TextureUpload up;
    up.levels = &lv;
    up.level_count = 1;
    r.st.texture_enable = true;
    r.st.texture = r.sr.upload_texture(up);
    r.st.tex_func = 3;  // replace
    r.st.tex_use_alpha = true;
    r.st.alpha_test_enable = true;
    r.st.alpha_test_func = 6;  // > 0
    r.sr.set_state(r.st);
    quad(r.sr, 0, 0, 4, 4, 0xFFFFFFFFu);
    CHECK_EQ(r.px(0, 0), 0xFF0000FFu);
    CHECK_EQ(r.px(3, 0), 0xFF00FF00u);
    CHECK_EQ(r.px(1, 3), 0xFFFF0000u);
    CHECK_EQ(r.px(3, 3), 0xFF000000u);  // alpha 0 texel discarded by alpha test
    // 5551 truncation: 0x84 -> 0x10 (5 bits) -> 0x84 on expand; 0x83 -> 0x10 too.
    r.st.texture_enable = false;
    r.st.alpha_test_enable = false;
    r.sr.set_state(r.st);
    quad(r.sr, 10, 0, 11, 1, 0xFF838383u);
    CHECK_EQ(r.px(10, 0), 0xFF848484u);
}

void test_auto_lod_filter() {
    Rig r(PixelFormat::Rgba8888);
    uint32_t texels[2] = {0xFF0000FFu, 0xFF00FF00u};  // red, green (R low)
    TextureLevel lv{reinterpret_cast<const uint8_t*>(texels), 2, 1};
    TextureUpload up;
    up.levels = &lv;
    up.level_count = 1;
    r.st.texture_enable = true;
    r.st.texture = r.sr.upload_texture(up);
    r.st.tex_func = 3;  // replace
    r.st.tex_filter_word = 0x001;  // min linear, mag nearest
    r.st.tex_level_word = 0;       // auto LOD, bias 0
    r.sr.set_state(r.st);
    // One pixel wide, texture 2x1 -> 2 texels/pixel -> auto detail +16 -> min filter.
    const Vertex v[6] = {sv(0, 0, 0xFFFFFFFFu, 0, 0), sv(1, 0, 0xFFFFFFFFu, 1, 0),
                         sv(1, 1, 0xFFFFFFFFu, 1, 1), sv(0, 0, 0xFFFFFFFFu, 0, 0),
                         sv(1, 1, 0xFFFFFFFFu, 1, 1), sv(0, 1, 0xFFFFFFFFu, 0, 1)};
    r.sr.draw(Primitive::Triangles, v, 6);
    CHECK_EQ(r.px(0, 0) & 0xFFFFFFu, 0x00007F7Fu);  // linear half red/green
    // Bias -16 (one full level) drops detail to 0 -> mag nearest = green.
    r.st.tex_level_word = 0xF00000;  // mode auto, bias signed byte -16
    r.sr.set_state(r.st);
    r.sr.draw(Primitive::Triangles, v, 6);
    CHECK_EQ(r.px(0, 0) & 0xFFFFFFu, 0x0000FF00u);
}

void test_modulate_blend_depth() {
    Rig r(PixelFormat::Rgba8888);
    quad(r.sr, 0, 0, 2, 2, 0xFF404040u);
    // Alpha blend 50%: src alpha / 1-src alpha.
    r.st.blend_enable = true;
    r.st.blend_src = 2;
    r.st.blend_dst = 3;
    r.sr.set_state(r.st);
    quad(r.sr, 0, 0, 2, 2, 0x80C0C0C0u);
    // c*a: ((2*192+1)*(2*128+1))>>10 = 96; d*(255-128): ((2*64+1)*(2*127+1))>>10 = 32
    CHECK_EQ(r.px(0, 0) & 0xFFFFFFu, 0x808080u);

    // Depth test GEQUAL with writes: nearer (larger z) wins.
    Rig d(PixelFormat::Rgba8888);
    d.st.depth_test_enable = true;
    d.st.depth_write_enable = true;
    d.st.depth_func = 7;
    d.sr.set_state(d.st);
    quad(d.sr, 0, 0, 2, 2, 0xFF0000FFu, 0.5f);
    quad(d.sr, 0, 0, 2, 2, 0xFF00FF00u, 0.25f);  // fails
    CHECK_EQ(d.px(0, 0), 0xFF0000FFu);
    CHECK_EQ(d.z(0, 0), 32768u);
    quad(d.sr, 0, 0, 2, 2, 0xFFFF0000u, 0.75f);
    CHECK_EQ(d.px(1, 1), 0xFFFF0000u);

    // Clear inside the scissor only.
    d.st.scissor_x0 = 1;
    d.sr.set_state(d.st);
    ClearDesc c;
    c.color = c.alpha = c.depth = true;
    c.rgba = 0xFF123456u;
    d.sr.clear(c);
    CHECK_EQ(d.px(0, 0), 0xFFFF0000u);
    CHECK_EQ(d.px(1, 0), 0xFF123456u);
    CHECK_EQ(d.z(1, 0), 0u);
}

void test_png() {
    const uint32_t img[4] = {0xFF0000FFu, 0xFF00FF00u, 0xFFFF0000u, 0xFFFFFFFFu};
    CHECK_EQ(write_png_rgb("/tmp/texture_softraster_test.png", img, 2, 2), true);
    FILE* f = std::fopen("/tmp/texture_softraster_test.png", "rb");
    unsigned char sig[8] = {};
    if (f) {
        CHECK_EQ(std::fread(sig, 1, 8, f), 8u);
        std::fclose(f);
    }
    CHECK_EQ(sig[1], 'P');
}

void test_gemath() {
    CHECK_EQ(f24(1.0f + 1.0f / 65536.0f), 1.0f);  // bits below 2^-15 dropped
    CHECK_EQ(f24(1.0f + 3.0f / 32768.0f), 1.0f + 3.0f / 32768.0f);
    CHECK_EQ(product_to_f24((1.0 + 1.0 / 32768) * (1.0 + 1.0 / 32768)), 1.0f + 2.0f / 32768.0f);  // 2^-30 term truncated
    CHECK_EQ(uv_product(1.0 + 1.0 / (1 << 24)), 1.0f);
    CHECK_EQ(ge_add(256.0f, 1.0f / 256.0f), 256.0f);            // below 256's float24 LSB (2^-7): dropped
    CHECK_EQ(ge_add(256.0f, 1.0f / 64.0f), 256.0f + 1.0f / 64.0f);
    CHECK_EQ(ge_add(-1.0f, 0.5f), -0.5f);
    // Table formula: seg 0 with b = 131072, m = -254 gives exactly 1 for w = 1 and 2^-k scaling.
    std::FILE* f = std::fopen("/tmp/texture_softraster_recip.txt", "w");
    if (f) {
        for (int i = 0; i < 128; ++i) std::fprintf(f, "recip %d %d %d\n", i, 131072 - 1000 * i, -254);
        for (int i = 0; i < 256; ++i) std::fprintf(f, "setup %d %d %d\n", i, 8388608 - 16000 * i, -100);
        std::fclose(f);
    }
    CHECK_EQ(load_recip_tables("/tmp/texture_softraster_recip.txt"), true);
    CHECK_EQ(ge_recip(1.0f), 1.0f);
    CHECK_EQ(ge_recip(-4.0f), -0.25f);
    // mantissa 0x0105 (seg 1, low byte 5): q = (64*130072 + 63 - 254*5) >> 7
    const float w = std::ldexp(1.0f + 0x0105 / 32768.0f, 3);
    CHECK_EQ(ge_recip(w), std::ldexp(static_cast<float>((64 * 130072 + 63 - 254 * 5) >> 7), -19));
    int e = 0;
    CHECK_EQ(ge_setup_recip(uint64_t{1} << 20, e), int64_t{65536});
    CHECK_EQ(e, 20);
    // idx = ((det << 16) >> e) - 65536 = 0x0203 -> seg 2, low 3: (2*(8388608-32000) - 100*3) >> 8
    CHECK_EQ(ge_setup_recip((uint64_t{65536} + 0x0203) << 4, e), int64_t{(2 * (8388608 - 32000) - 300) >> 8});
    CHECK_EQ(load_recip_tables("/nonexistent"), false);
    CHECK_EQ(recip_tables_loaded(), true);  // failed load keeps the previous tables
}

uint64_t fb_hash(SoftRaster& sr, PixelFormat fmt) {
    const std::vector<uint32_t> img = sr.read_framebuffer(kFb, 512, fmt, 480, 272);
    uint64_t h = 1469598103934665603ull;
    for (uint32_t p : img)
        for (int b = 0; b < 4; ++b) {
            h ^= (p >> (8 * b)) & 255u;
            h *= 1099511628211ull;
        }
    return h;
}

// Golden-image checksum over a deterministic scene exercising textured blits,
// linear/wrap sampling, texfunc+alpha, dither, depth, blend, fog, partial
// colour masks and both immediate draw() and deferred tiled draw_ge() paths.
// The expected value is the pre-optimisation renderer's output.
void test_golden_scene() {
    Rig r(PixelFormat::Rgba5551);
    std::vector<uint32_t> tex(16 * 16);
    for (int y = 0; y < 16; ++y)
        for (int x = 0; x < 16; ++x) {
            const uint32_t rr = static_cast<uint32_t>((x * 37 + y * 11) & 255);
            const uint32_t gg = static_cast<uint32_t>((x * 13 + y * 53 + 64) & 255);
            const uint32_t bb = static_cast<uint32_t>((x * 7 + y * 29 + 128) & 255);
            const uint32_t aa = static_cast<uint32_t>((x + y) & 1 ? 255 : 96);
            tex[static_cast<size_t>(y) * 16 + x] = rr | (gg << 8) | (bb << 16) | (aa << 24);
        }
    TextureLevel lv{reinterpret_cast<const uint8_t*>(tex.data()), 16, 16};
    TextureUpload up{&lv, 1, 0, 0};
    r.st.texture = r.sr.upload_texture(up);
    r.st.texture_enable = true;
    r.st.tex_func = 0;
    r.st.tex_use_alpha = true;
    r.st.tex_env_color = 0xFF6080A0u;
    r.st.tex_wrap_u = 0;
    r.st.tex_wrap_v = 1;
    r.st.tex_filter_word = 1u << 8;  // magnify linear
    r.st.depth_test_enable = true;
    r.st.depth_write_enable = true;
    r.st.depth_func = 7;
    r.st.dither_enable = true;
    for (int i = 0; i < 16; ++i) r.st.dither_matrix[i] = static_cast<int8_t>((i * 7) % 9 - 4);
    r.st.blend_enable = true;
    r.st.blend_src = 2;
    r.st.blend_dst = 3;
    r.st.alpha_test_enable = true;
    r.st.alpha_test_func = 6;
    r.st.alpha_test_ref = 0x10;
    r.st.alpha_test_mask = 0xF0;
    r.st.fog_enable = true;
    r.st.fog_color = 0xFF102030u;
    r.st.flat_shading = false;
    r.sr.set_state(r.st);

    quad(r.sr, 5.5f, 7.25f, 300.3f, 100.6f, 0x8080FF80u, 0.25f);
    for (int i = 0; i < 4; ++i)
        quad(r.sr, 10.0f + i * 70.3f, 110.0f + i * 3.1f, 75.0f + i * 70.0f, 185.0f + i * 5.0f,
             static_cast<uint32_t>(0x40C060FFu + i * 0x01030507u), 0.125f + i * 0.125f);

    GeVertex a{}, b{};
    a.rgba = 0xFFFFFFFFu;
    b.rgba = 0x80FFFFFFu;
    a.x16 = 16 * 51 + 3;
    a.y16 = 16 * 201 + 5;
    b.x16 = 16 * 143 + 9;
    b.y16 = 16 * 255 + 11;
    a.s_raw = 0.0f; a.t_raw = 0.0f;
    b.s_raw = 1.0f; b.t_raw = 1.0f;
    a.fog8 = 255; b.fog8 = 128;
    a.through = true; b.through = true;
    a.w = 1.0f; b.w = 1.0f;
    r.sr.draw_ge(Primitive::Sprites, &a, 1);  // single vertex -> no sprite
    const GeVertex pair[2] = {a, b};
    r.sr.draw_ge(Primitive::Sprites, pair, 2);

    CHECK_EQ(fb_hash(r.sr, PixelFormat::Rgba5551), 0xbc28a3c6b5567b04ull);
}

void test_hw_fixes() {
    // Partial MASKRGB protects individual destination bits (R bits0-7, G 8-15, B 16-23).
    Rig r(PixelFormat::Rgba8888);
    quad(r.sr, 0, 0, 2, 2, 0x11223344u);
    r.st.mask_rgb = 0x0F | (0xF0u << 8) | (0xAAu << 16);
    r.st.mask_alpha = 0x0Fu;
    r.sr.set_state(r.st);
    quad(r.sr, 0, 0, 2, 2, 0xFFEEDDCCu);
    CHECK_EQ(r.px(0, 0) & 0xFFFFFFu, 0x663DC4u);

    // Through-mode sprites ignore MINZ/MAXZ and store raw depth.
    Rig d(PixelFormat::Rgba8888);
    d.st.depth_test_enable = true;
    d.st.depth_write_enable = true;
    d.st.depth_func = 1;
    d.st.depth_range_min = float(0x8000) / 65535.0f;
    d.st.depth_range_max = float(0xA000) / 65535.0f;
    d.sr.set_state(d.st);
    GeVertex a{}, b{};
    a.x16 = 0; a.y16 = 0; a.z = 0x3fff; a.w = 1.0f; a.fog8 = 255; a.through = true; a.rgba = 0xFFFFFFFFu;
    b = a; b.x16 = 32; b.y16 = 32;
    const GeVertex pair[2] = {a, b};
    d.sr.draw_ge(Primitive::Sprites, pair, 2);
    CHECK_EQ(d.px(0, 0) & 0xFFFFFFu, 0xFFFFFFu);
    CHECK_EQ(d.z(0, 0), 0x3fffu);

    // Sprite first column is (left+6)>>4, end is (right+7)>>4.
    Rig s(PixelFormat::Rgba8888);
    GeVertex e0{}, e1{};
    e0.x16 = 16 * 10 + 9; e0.y16 = 16 * 10;
    e1.x16 = e0.x16 + 16; e1.y16 = e0.y16 + 16;
    e0.z = e1.z = 0; e0.w = e1.w = 1.0f; e0.fog8 = e1.fog8 = 255;
    e0.through = e1.through = true; e0.rgba = e1.rgba = 0xFFFFFFFFu;
    const GeVertex spair[2] = {e0, e1};
    s.sr.draw_ge(Primitive::Sprites, spair, 2);
    CHECK_EQ(s.px(10, 10) & 0xFFFFFFu, 0xFFFFFFu);
    CHECK_EQ(s.px(11, 10) & 0xFFFFFFu, 0xFFFFFFu);
    CHECK_EQ(s.px(12, 10) & 0xFFFFFFu, 0u);
    CHECK_EQ(s.px(9, 10) & 0xFFFFFFu, 0u);

    // Present buffer hand-off for the platform layer.
    {
        Rig p(PixelFormat::Rgba5551);
        quad(p.sr, 10, 10, 20, 15, 0xFF00FF00u);
        p.sr.present(kFb, 512, PixelFormat::Rgba5551);
        uint32_t pw = 0, ph = 0;
        const uint32_t* px = p.sr.present_pixels(&pw, &ph);
        CHECK_EQ(pw, 480u);
        CHECK_EQ(ph, 272u);
        CHECK_EQ(px != nullptr, true);
        if (px) {
            CHECK_EQ(px[10 * 480 + 10], 0xFF00FF00u);
            CHECK_EQ(px[20 * 480 + 10], 0xFF000000u);
        }
    }

    // Stencil REPLACE writes the raw reference (masked only on store).
    Rig st(PixelFormat::Rgba8888);
    st.st.stencil_test_enable = true;
    st.st.stencil_func = 1;
    st.st.stencil_ref = 0x80;
    st.st.stencil_mask = 0xFF;
    st.st.stencil_write_mask = 0xFF;
    st.st.stencil_zpass_op = 2;
    st.sr.set_state(st.st);
    quad(st.sr, 0, 0, 2, 2, 0xFFFFFFFFu);
    CHECK_EQ(st.vram[3], 0x80u);
}

} // namespace

int main() {
    test_fill_and_coverage();
    test_textured_clut_5551();
    test_auto_lod_filter();
    test_modulate_blend_depth();
    test_png();
    test_gemath();  // installs synthetic reciprocal tables; keep before the golden scene
    test_hw_fixes();
    test_golden_scene();
    if (g_failures == 0) std::printf("texture_softraster_tests: all passed\n");
    return g_failures == 0 ? 0 : 1;
}
