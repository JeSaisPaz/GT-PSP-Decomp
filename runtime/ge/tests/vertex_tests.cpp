// GE vertex decode tests: layouts, formats, morph, skinning, through mode (MIT).
#include <cmath>

#include "engine_test_util.hpp"
#include "ge/vertex.hpp"

using namespace gt::ge;
using gtest::f24;

namespace {

constexpr uint32_t TC(uint32_t t) { return t; }
constexpr uint32_t COL(uint32_t c) { return c << 2; }
constexpr uint32_t NRM(uint32_t n) { return n << 5; }
constexpr uint32_t POS(uint32_t p) { return p << 7; }
constexpr uint32_t WT(uint32_t w) { return w << 9; }
constexpr uint32_t IDX(uint32_t i) { return i << 11; }
constexpr uint32_t WCOUNT(uint32_t n) { return (n - 1) << 14; }
constexpr uint32_t MCOUNT(uint32_t n) { return (n - 1) << 18; }
constexpr uint32_t THROUGH = 1u << 23;

void test_layouts() {
    VertexLayout ly;
    CHECK(build_vertex_layout(TC(3) | COL(7) | POS(3), ly));
    CHECK(ly.tc_offset == 0 && ly.color_offset == 8 && ly.position_offset == 12 && ly.stride == 24);
    CHECK(build_vertex_layout(TC(1) | COL(4) | POS(1), ly));
    CHECK(ly.color_offset == 2 && ly.position_offset == 4 && ly.stride == 8);
    CHECK(build_vertex_layout(WT(1) | WCOUNT(4) | POS(2), ly));
    CHECK(ly.weight_offset == 0 && ly.position_offset == 4 && ly.stride == 10 && ly.weight_count == 4);
    CHECK(build_vertex_layout(WT(3) | WCOUNT(2) | TC(2) | NRM(1) | POS(2) | MCOUNT(2), ly));
    CHECK(ly.tc_offset == 8 && ly.normal_offset == 12 && ly.position_offset == 16);
    CHECK(ly.one_size == 24 && ly.stride == 48 && ly.morph_count == 2);
    CHECK(build_vertex_layout(COL(5) | NRM(3) | POS(3) | IDX(1), ly));
    CHECK(ly.normal_offset == 4 && ly.position_offset == 16 && ly.stride == 28 && ly.index_size() == 1);
    CHECK(build_vertex_layout(POS(2) | IDX(2), ly) && ly.index_size() == 2 && ly.stride == 6);
    CHECK(build_vertex_layout(POS(2) | IDX(3), ly) && ly.index_size() == 4);
    CHECK(!build_vertex_layout(TC(1), ly));  // no position
}

struct Fixture {
    gtest::Guest g;
    CommandWords cmd{};
    TransformState tf{};
    Fixture() { reset_transform_state(tf); }
    ProcessedVertex run(uint32_t addr, uint32_t vtype) {
        VertexLayout ly;
        CHECK(build_vertex_layout(vtype, ly));
        ProcessedVertex v;
        CHECK(process_vertex(g.view, addr, ly, cmd, tf, v));
        return v;
    }
};

void test_colors_and_through() {
    Fixture f;
    const uint32_t A = 0x08001000;
    // 565: r=31 g=0 b=31 -> ff00ff, alpha 255.
    f.g.w16(A, 0xF81F);
    f.g.w16(A + 2, 10); f.g.w16(A + 4, 0xFFF6); f.g.w16(A + 6, 500);  // s16 through pos
    ProcessedVertex v = f.run(A, COL(4) | POS(2) | THROUGH);
    CHECK(v.rgba == 0xFFFF00FFu && v.through && v.x == 10.0f && v.y == -10.0f && v.z == 500.0f);
    f.g.w16(A, 0x801F);  // 5551: r=31, alpha bit
    CHECK(f.run(A, COL(5) | POS(2) | THROUGH).rgba == 0xFF0000FFu);
    f.g.w16(A, 0x7A51);  // 4444: r=1 g=5 b=a a=7
    CHECK(f.run(A, COL(6) | POS(2) | THROUGH).rgba == 0x77AA5511u);
    // f32 through position, z clamped, u8 texcoords normalized by TEXSIZE0.
    f.cmd[0xB8] = (0xB8u << 24) | (3u << 8) | 4u;  // 16x8
    f.g.w8(A + 0x40, 8); f.g.w8(A + 0x41, 2);
    f.g.wf(A + 0x44, 1.5f); f.g.wf(A + 0x48, 2.5f); f.g.wf(A + 0x4C, 70000.0f);
    v = f.run(A + 0x40, TC(1) | POS(3) | THROUGH);
    CHECK(v.x == 1.5f && v.y == 2.5f && v.z == 65535.0f);
    CHECK_NEAR(v.u, 0.5f); CHECK_NEAR(v.v, 0.25f);
    // No vertex colour: material ambient (0x55 rgb + 0x58 alpha).
    f.cmd[0x55] = (0x55u << 24) | 0x332211u;
    f.cmd[0x58] = (0x58u << 24) | 0x44u;
    CHECK(f.run(A + 0x44, POS(3) | THROUGH).rgba == 0x44332211u);
}

void test_transform_formats() {
    Fixture f;
    const uint32_t A = 0x08002000;
    // s8 / s16 positions normalized by 128 / 32768 with identity matrices.
    f.g.w8(A, 64); f.g.w8(A + 1, 0xC0); f.g.w8(A + 2, 32);
    ProcessedVertex v = f.run(A, POS(1));
    CHECK_NEAR(v.x, 0.5f); CHECK_NEAR(v.y, -0.5f); CHECK_NEAR(v.z, 0.25f); CHECK_NEAR(v.w, 1.0f);
    f.g.w16(A, 16384); f.g.w16(A + 2, 0x8000); f.g.w16(A + 4, 0);
    v = f.run(A, POS(2));
    CHECK_NEAR(v.x, 0.5f); CHECK_NEAR(v.y, -1.0f);
    // World translation and projection w.
    f.tf.world[9] = 2.0f;
    f.tf.projection[11] = 1.0f;  // w = z
    f.tf.projection[15] = 0.0f;
    f.g.wf(A, 1.0f); f.g.wf(A + 4, 0.0f); f.g.wf(A + 8, 4.0f);
    v = f.run(A, POS(3));
    CHECK_NEAR(v.x, 3.0f); CHECK_NEAR(v.w, 4.0f);
    // u16 texcoords with scale/offset (non-through: /32768).
    f.cmd[0x48] = (0x48u << 24) | f24(2.0f);
    f.cmd[0x49] = (0x49u << 24) | f24(1.0f);
    f.cmd[0x4A] = (0x4Au << 24) | f24(0.25f);
    f.cmd[0x4B] = (0x4Bu << 24) | 0;
    f.g.w16(A + 0x20, 8192); f.g.w16(A + 0x22, 16384);
    f.g.wf(A + 0x24, 0.0f); f.g.wf(A + 0x28, 0.0f); f.g.wf(A + 0x2C, 1.0f);
    v = f.run(A + 0x20, TC(2) | POS(3));
    CHECK_NEAR(v.u, 0.75f); CHECK_NEAR(v.v, 0.5f);
    // Fog factor from view z.
    f.cmd[0x1F] = (0x1Fu << 24) | 1u;
    f.cmd[0xCD] = (0xCDu << 24) | f24(1.0f);
    f.cmd[0xCE] = (0xCEu << 24) | f24(0.25f);
    v = f.run(A + 0x20, TC(2) | POS(3));
    CHECK_NEAR(v.fog, 0.5f);  // (1 + 1) * 0.25
}

void test_morph_and_skin() {
    Fixture f;
    const uint32_t A = 0x08003000;
    // Two morph targets of f32 position, weights 0.25 / 0.75.
    f.tf.morph_weights[0] = 0.25f;
    f.tf.morph_weights[1] = 0.75f;
    f.g.wf(A, 4.0f); f.g.wf(A + 4, 0.0f); f.g.wf(A + 8, 0.0f);
    f.g.wf(A + 12, 8.0f); f.g.wf(A + 16, 4.0f); f.g.wf(A + 20, 0.0f);
    ProcessedVertex v = f.run(A, POS(3) | MCOUNT(2));
    CHECK_NEAR(v.x, 7.0f); CHECK_NEAR(v.y, 3.0f);
    // Morphed 8888 colour.
    f.g.w32(A + 0x40, 0x00000000); f.g.wf(A + 0x44, 0); f.g.wf(A + 0x48, 0); f.g.wf(A + 0x4C, 0);
    f.g.w32(A + 0x50, 0xFF0000C8); f.g.wf(A + 0x54, 0); f.g.wf(A + 0x58, 0); f.g.wf(A + 0x5C, 0);
    v = f.run(A + 0x40, COL(7) | POS(3) | MCOUNT(2));
    CHECK(v.rgba == 0xBF000096u);
    // Skinning: two u8 weights (0.5 each), bone0 translates x by 2, bone1 by 4.
    f.tf.morph_weights[0] = 1.0f;
    f.tf.bones[0][9] = 2.0f;
    f.tf.bones[1][9] = 4.0f;
    f.g.w8(A + 0x80, 64); f.g.w8(A + 0x81, 64);
    f.g.wf(A + 0x84, 1.0f); f.g.wf(A + 0x88, 0.0f); f.g.wf(A + 0x8C, 0.0f);
    v = f.run(A + 0x80, WT(1) | WCOUNT(2) | POS(3));
    CHECK_NEAR(v.x, 4.0f);  // 0.5*(1+2) + 0.5*(1+4)
    // u16 weights, 1.0 = 0x8000.
    f.g.w16(A + 0xC0, 0x8000); f.g.w16(A + 0xC2, 0);
    f.g.wf(A + 0xC4, 1.0f); f.g.wf(A + 0xC8, 0.0f); f.g.wf(A + 0xCC, 0.0f);
    v = f.run(A + 0xC0, WT(2) | WCOUNT(2) | POS(3));
    CHECK_NEAR(v.x, 3.0f);
}

void test_lighting_texgen() {
    Fixture f;
    const uint32_t A = 0x08004000;
    // One directional light from +z, white diffuse, black ambient; normal +z.
    auto set = [&](uint32_t c, uint32_t d) { f.cmd[c] = (c << 24) | (d & 0xFFFFFFu); };
    set(0x17, 1); set(0x18, 1); set(0x5F, 0);
    set(0x63, f24(0.0f)); set(0x64, f24(0.0f)); set(0x65, f24(1.0f));
    set(0x90, 0xFFFFFF); set(0x56, 0x808080); set(0x58, 0xFF);
    f.g.wf(A, 0.0f); f.g.wf(A + 4, 0.0f); f.g.wf(A + 8, 1.0f);    // normal
    f.g.wf(A + 12, 0.0f); f.g.wf(A + 16, 0.0f); f.g.wf(A + 20, 0.0f);
    ProcessedVertex v = f.run(A, NRM(3) | POS(3));
    CHECK((v.rgba & 0xFFFFFFu) == 0x808080u);
    // Texgen matrix from position (uvgen 1, source 0).
    set(0x17, 0);
    set(0xC0, 1);
    f.tf.texture[0] = 0.5f;  // s = 0.5 * x
    f.tf.texture[11] = 1.0f; // q = 1
    f.g.wf(A + 12, 0.5f);
    v = f.run(A, NRM(3) | POS(3));
    CHECK_NEAR(v.u, 0.25f); CHECK_NEAR(v.q, 1.0f);
}

void test_viewport() {
    CommandWords cmd{};
    auto set = [&](uint32_t c, uint32_t d) { cmd[c] = (c << 24) | (d & 0xFFFFFFu); };
    set(0x42, f24(240.0f)); set(0x43, f24(-136.0f)); set(0x44, f24(-32768.0f));
    set(0x45, f24(2048.0f)); set(0x46, f24(2048.0f)); set(0x47, f24(32768.0f));
    set(0x4C, (2048 - 240) << 4); set(0x4D, (2048 - 136) << 4);
    ProcessedVertex p;
    p.x = 1.0f; p.y = 1.0f; p.z = 0.0f; p.w = 2.0f;  // NDC (0.5, 0.5)
    Vertex o;
    apply_viewport(p, cmd, o);
    CHECK_NEAR(o.x / o.w, 0.5f); CHECK_NEAR(o.y / o.w, -0.5f); CHECK_NEAR(o.z / o.w, 32768.0f / 65535.0f);
    CHECK_NEAR(o.w, 2.0f);
    ProcessedVertex t;
    t.through = true; t.x = 480.0f; t.y = 272.0f; t.z = 65535.0f;
    apply_viewport(t, cmd, o);
    CHECK_NEAR(o.x, 1.0f); CHECK_NEAR(o.y, 1.0f); CHECK_NEAR(o.z, 1.0f); CHECK_NEAR(o.w, 1.0f);
}

void test_indexed_u8_draw() {
    gtest::Guest g;
    GeEngine e(g.view);
    gtest::Recorder rec;
    e.set_backend(&rec);
    using gtest::op;
    const uint32_t V = 0x08010000, I = 0x08011000;
    for (int i = 0; i < 4; ++i) {
        g.w16(V + i * 6, static_cast<uint16_t>(i * 10));
        g.w16(V + i * 6 + 2, 0);
        g.w16(V + i * 6 + 4, 0);
    }
    g.w8(I, 3); g.w8(I + 1, 1); g.w8(I + 2, 2);
    for (uint32_t w : {op(0x10, 0x080000), op(0x12, POS(2) | IDX(1) | THROUGH), op(0x01, V & 0xFFFFFF),
                       op(0x02, I & 0xFFFFFF), op(0x04, (3 << 16) | 3)})
        e.execute(w);
    CHECK(rec.draws.size() == 1);
    if (!rec.draws.empty()) {
        CHECK_NEAR(rec.draws[0].v[0].x, 30.0f / 240.0f - 1.0f);
        CHECK_NEAR(rec.draws[0].v[1].x, 10.0f / 240.0f - 1.0f);
    }
    CHECK(e.context().index_addr == I + 3);
}

} // namespace

int main() {
    test_layouts();
    test_colors_and_through();
    test_transform_formats();
    test_morph_and_skin();
    test_lighting_texgen();
    test_viewport();
    test_indexed_u8_draw();
    if (g_failures) {
        std::fprintf(stderr, "%d failure(s)\n", g_failures);
        return 1;
    }
    std::puts("ge_vertex_tests: all passed");
    return 0;
}
