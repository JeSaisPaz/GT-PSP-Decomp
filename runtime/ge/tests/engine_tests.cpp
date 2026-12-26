// GE engine tests: list queue semantics, state round trip, draw emission (MIT).
#include <bit>
#include <cmath>
#include <random>
#include <tuple>

#include "engine_test_util.hpp"

using namespace gt::ge;
using gtest::op;
using gtest::f24;

namespace {

using Calls = std::vector<std::tuple<int, int, uint32_t, uint32_t>>;

void hook(GeEngine& e, Calls& calls) {
    e.on_callback = [&e, &calls](int cbid, int kind, uint32_t arg) {
        calls.emplace_back(cbid, kind, arg, e.callback_end_addr());
    };
}

void test_stall() {
    gtest::Guest g;
    GeEngine e(g.view);
    Calls calls;
    hook(e, calls);
    const uint32_t L = 0x08001000;
    const uint32_t end = g.list(L, {op(0xD6, 1), op(0xD6, 2), op(0xD6, 3), op(0x0F, 0x77), op(0x0C)});
    const int id = e.enqueue(L, L + 8, 2, 0, false);
    CHECK(id == static_cast<int>(0x35000000u));
    e.run();
    CHECK(e.list_sync(id, 1) == kGeStalling);
    CHECK(e.draw_sync(1) == kGeStalling);
    CHECK((e.context().cmd[0xD6] & 0xFFFF) == 2);   // word at the stall not executed
    CHECK(e.list_sync(id, 0) == kGeStalling);       // "wait" would block
    CHECK(e.update_stall(id, L + 12) == 0);
    e.run();
    CHECK((e.context().cmd[0xD6] & 0xFFFF) == 3);
    CHECK(calls.empty());
    CHECK(e.update_stall(id, 0) == 0);              // 0 removes the stall
    e.run();
    CHECK(e.list_sync(id, 1) == kGeCompleted);
    CHECK(calls.size() == 1);
    if (calls.size() == 1) {
        CHECK(calls[0] == std::make_tuple(2, int(kGeFinish), 0x77u, end));
    }
    CHECK(e.update_stall(id, 0) == kGeErrAlready);
    CHECK(e.draw_sync(0) == 0);
    CHECK(e.list_sync(id, 1) == kGeErrInvalidId);   // freed by drawsync
}

void test_call_ret_base_offset() {
    gtest::Guest g;
    GeEngine e(g.view);
    const uint32_t L = 0x08001000;
    // BASE supplies bits 27:24; CALL to 0x08002000, the sub returns.
    g.list(L, {op(0x10, 0x080000), op(0x0A, 0x002000), op(0xD7, 0x22), op(0x13, 0x000001),
               op(0x0A, 0x001F00), op(0x0F), op(0x0C)});
    g.list(0x08002000, {op(0xD6, 0x11), op(0x0B)});  // reached directly and via 0x1F00 + offset 0x100
    const int id = e.enqueue(L, 0, -1, 0, false);
    e.run();
    CHECK(e.list_sync(id, 1) == kGeCompleted);
    CHECK((e.context().cmd[0xD6] & 0xFFFF) == 0x11);
    CHECK((e.context().cmd[0xD7] & 0xFFFF) == 0x22);
    CHECK(e.context().offset_addr == 0x100);
    CHECK(e.stats().seen[0x0A] == 2 && e.stats().seen[0x0B] == 2);
    CHECK(e.stats().errors == 0);

    // RET with an empty stack is ignored.
    GeEngine e2(g.view);
    g.list(0x08003000, {op(0x0B), op(0xD6, 5), op(0x0F), op(0x0C)});
    const int id2 = e2.enqueue(0x08003000, 0, -1, 0, false);
    e2.run();
    CHECK(e2.stats().errors == 0);
    CHECK((e2.context().cmd[0xD6] & 0xFFFF) == 5);
    CHECK(e2.list_sync(id2, 1) == kGeCompleted);

    // Plain CALLs nest two deep; the third is skipped. RET keeps BASE.
    GeEngine e3(g.view);
    g.list(0x08004000, {op(0x10, 0x080000), op(0x0A, 0x004100), op(0xCA, 0xABCDEF), op(0x0F), op(0x0C)});
    g.list(0x08004100, {op(0x0A, 0x004200), op(0xD7, 1), op(0x0B)});
    g.list(0x08004200, {op(0x0A, 0x004300), op(0xD6, 2), op(0x10, 0x090000), op(0x0B)});
    g.list(0x08004300, {op(0xCF, 0x333333), op(0x0B)});
    const int id3 = e3.enqueue(0x08004000, 0, -1, 0, false);
    e3.run();
    CHECK(e3.list_sync(id3, 1) == kGeCompleted);
    CHECK((e3.context().cmd[0xCF] & 0xFFFFFF) == 0);   // third CALL skipped
    CHECK((e3.context().cmd[0xD6] & 0xFFFF) == 2 && (e3.context().cmd[0xD7] & 0xFFFF) == 1);
    CHECK((e3.context().cmd[0xCA] & 0xFFFFFF) == 0xABCDEF);
    CHECK((e3.context().cmd[0x10] & 0xFFFFFF) == 0x090000);  // BASE not restored by RET

    // SIGNAL CALL / SIGNAL RET restore BASE too.
    GeEngine e4(g.view);
    g.list(0x08005000, {op(0x10, 0x080000), op(0x0E, 0x110800), op(0x0C, 0x5100), op(0xCA, 0x111111),
                        op(0x0F), op(0x0C)});
    g.list(0x08005100, {op(0x10, 0x090000), op(0x0E, 0x120000), op(0x0C, 0)});
    const int id4 = e4.enqueue(0x08005000, 0, -1, 0, false);
    e4.run();
    CHECK(e4.list_sync(id4, 1) == kGeCompleted);
    CHECK((e4.context().cmd[0x10] & 0xFFFFFF) == 0x080000);
    CHECK((e4.context().cmd[0xCA] & 0xFFFFFF) == 0x111111);
}

void test_jump_origin() {
    gtest::Guest g;
    GeEngine e(g.view);
    const uint32_t L = 0x08001000;
    g.list(L, {op(0x10, 0x080000), op(0x08, 0x001100)});
    // ORIGIN at 0x08001104 latches the offset; CALL 0xFC lands on 0x08001200.
    g.list(0x08001100, {op(0x10, 0), op(0x14), op(0x0A, 0x0000FC), op(0x0F), op(0x0C)});
    g.list(0x08001200, {op(0xD6, 9), op(0x0B)});
    const int id = e.enqueue(L, 0, -1, 0, false);
    e.run();
    CHECK(e.list_sync(id, 1) == kGeCompleted);
    CHECK((e.context().cmd[0xD6] & 0xFFFF) == 9);
    CHECK(e.context().offset_addr == 0x08001104u);
    CHECK(e.stats().errors == 0);
}

void test_signals() {
    gtest::Guest g;
    GeEngine e(g.view);
    Calls calls;
    hook(e, calls);
    const uint32_t L = 0x08001000;
    // SUSPEND signal, SYNC swallowing the next FINISH, a JUMP signal, FINISH.
    g.list(L, {op(0x0E, 0x011234), op(0x0C, 0), op(0x0E, 0x080000), op(0x0C), op(0x0F, 1), op(0x0C),
               op(0x0E, 0x100800), op(0x0C, 0x1F00)});
    const uint32_t end = g.list(0x08001F00, {op(0x0F, 0x55), op(0x0C)});
    e.enqueue(L, 0, 5, 0, false);
    e.run();
    CHECK(calls.size() == 2);
    if (calls.size() == 2) {
        CHECK(calls[0] == std::make_tuple(5, int(kGeSignal), 0x1234u, L + 8));
        CHECK(calls[1] == std::make_tuple(5, int(kGeFinish), 0x55u, end));
    }
    CHECK(e.stats().signals == 3);
    CHECK(e.stats().finishes == 1);

    // HANDLER_PAUSE: list keeps running to FINISH, then the signal callback
    // fires with the pause value and the list stays paused until continue.
    gtest::Guest g2;
    GeEngine p(g2.view);
    Calls pc;
    hook(p, pc);
    g2.list(L, {op(0x0E, 0x030042), op(0x0C), op(0xD6, 7), op(0x0F, 3), op(0x0C), op(0xD6, 8), op(0x0F, 9),
                op(0x0C)});
    const int id = p.enqueue(L, 0, 1, 0, false);
    p.run();
    CHECK(pc.size() == 1 && std::get<1>(pc[0]) == kGeSignal && std::get<2>(pc[0]) == 0x42u);
    CHECK((p.context().cmd[0xD6] & 0xFFFF) == 7);
    CHECK(p.list_sync(id, 1) == kGePaused);
    CHECK(p.break_queue(0) == kGeErrBusy);
    CHECK(p.continue_queue() == 0);
    p.run();   // resumes after the END, completes at the next FINISH
    CHECK(p.list_sync(id, 1) == kGeCompleted);
    CHECK((p.context().cmd[0xD6] & 0xFFFF) == 8);
    CHECK(pc.size() == 2 && std::get<1>(pc[1]) == kGeFinish && std::get<2>(pc[1]) == 9u);
}

void test_bounding_box() {
    gtest::Guest g;
    GeEngine e(g.view);
    for (uint32_t w : {op(0x42, f24(240.0f)), op(0x43, f24(-136.0f)), op(0x45, f24(2048.0f)), op(0x46, f24(2048.0f)),
                       op(0x4C, (2048 - 240) << 4), op(0x4D, (2048 - 136) << 4), op(0x15, 0), op(0xD4, 0),
                       op(0x16, (271 << 10) | 479), op(0xD5, (271 << 10) | 479), op(0x12, 3u << 7)})
        e.execute(w);
    const uint32_t V = 0x08020000;
    auto put = [&](uint32_t i, float x, float y) { g.wf(V + i * 12, x); g.wf(V + i * 12 + 4, y); g.wf(V + i * 12 + 8, 0.0f); };
    put(0, -3.0f, 0.0f); put(1, -2.0f, 0.5f);   // both left of the screen
    put(2, -3.0f, 0.0f); put(3, 3.0f, 0.0f);    // left and right: visible by the rule
    put(4, 0.0f, 0.0f);
    const uint32_t L = 0x08001000;
    // bbox(2) -> BJUMP taken; bbox(2) -> not taken; bbox(0) -> taken.
    g.list(L, {op(0x10, 0x080000), op(0x01, V & 0xFFFFFF), op(0x07, 2), op(0x09, 0x001100), op(0xCA, 1),
               op(0x07, 2), op(0x09, 0x001200), op(0xCF, 1), op(0x07, 0), op(0x09, 0x001300), op(0xD9, 1),
               op(0x0F), op(0x0C)});
    g.list(0x08001100, {op(0xCA, 2), op(0x08, 0x001014)});
    g.list(0x08001200, {op(0xCF, 2), op(0x08, 0x001020)});
    g.list(0x08001300, {op(0xD9, 2), op(0x0F), op(0x0C)});
    const int id = e.enqueue(L, 0, -1, 0, false);
    e.run();
    CHECK(e.list_sync(id, 1) == kGeCompleted);
    CHECK((e.context().cmd[0xCA] & 0xFF) == 2);
    CHECK((e.context().cmd[0xCF] & 0xFF) == 1);
    CHECK((e.context().cmd[0xD9] & 0xFF) == 2);
    CHECK(e.context().vertex_addr == V + 4 * 12);   // advanced by both counted tests
    CHECK(e.stats().bbox_tests == 3 && e.stats().errors == 0);
}

void test_queue_and_errors() {
    gtest::Guest g;
    GeEngine e(g.view);
    const uint32_t A = 0x08001000, B = 0x08002000;
    g.list(A, {op(0xD6, 1), op(0x0F), op(0x0C)});
    g.list(B, {op(0xD6, 2), op(0x0F), op(0x0C)});
    CHECK(e.enqueue(A + 2, 0, -1, 0, false) == kGeErrInvalidPointer);
    CHECK(e.enqueue(0x00000100, 0, -1, 0, false) == kGeErrInvalidPointer);
    const int a = e.enqueue(A, A, -1, 0, false);   // stalled at its start
    const int b = e.enqueue(B, 0, -1, 0, false);
    CHECK(e.enqueue(A, 0, -1, 0, false) == kGeErrBusy);   // same list already queued
    CHECK(b == static_cast<int>(0x35000001u));
    CHECK(e.list_sync(b, 1) == kGeQueued);
    CHECK(e.list_sync(b, 2) == kGeErrInvalidMode);
    CHECK(e.draw_sync(3) == kGeErrInvalidMode);
    CHECK(e.enqueue(B + 0x100, 0, -1, 0, true) == kGeErrNotPaused);  // head needs a paused head
    e.run();
    CHECK(e.list_sync(a, 1) == kGeStalling);
    CHECK(e.list_sync(b, 1) == kGeQueued);          // behind the stalled list
    CHECK(e.dequeue(a) == kGeErrBusy);              // started
    CHECK(e.draw_sync(0) == kGeStalling);
    e.update_stall(a, 0);
    CHECK(e.draw_sync(0) == 0);
    CHECK((e.context().cmd[0xD6] & 0xFFFF) == 2);
    // Ids continue round-robin after the last allocated slot.
    const int c = e.enqueue(A, 0, -1, 0, false);
    CHECK(c == static_cast<int>(0x35000002u));
    CHECK(e.dequeue(c) == 0);
    CHECK(e.list_sync(c, 1) == kGeErrInvalidId);

    // Head enqueue: paused, not started, until continue.
    GeEngine h(g.view);
    const int x = h.enqueue(A, 0, -1, 0, true);
    h.run();
    CHECK(h.list_sync(x, 1) == kGePaused);
    CHECK(h.continue_queue() == 0);
    h.run();
    CHECK(h.list_sync(x, 1) == kGeCompleted);
}

void test_state_roundtrip() {
    gtest::Guest g;
    GeEngine e(g.view);
    const uint32_t words[] = {
        op(0x9C, 0x088000), op(0x9D, 0x040200), op(0x9E, 0x110000), op(0x9F, 0x000200), op(0xD2, 1),
        op(0xD4, (8 << 10) | 4), op(0xD5, (271 << 10) | 479),
        op(0x21, 1), op(0xDF, (1 << 8) | (3 << 4) | 2), op(0xE0, 0x102030), op(0xE1, 0x405060),
        op(0x22, 1), op(0xDB, (0x7F << 16) | (0x40 << 8) | 6),
        op(0x23, 1), op(0xDE, 7), op(0xE7, 0),
        op(0x24, 1), op(0xDC, (0x0F << 16) | (0x80 << 8) | 2), op(0xDD, (5 << 16) | (4 << 8) | 2),
        op(0x27, 1), op(0xD8, 3), op(0xD9, 0x010203), op(0xDA, 0xFFFF00),
        op(0x28, 1), op(0xE6, 6), op(0xE8, 0x0000FF), op(0xE9, 0xFF),
        op(0x1D, 1), op(0x9B, 1), op(0x1C, 1), op(0x20, 1),
        op(0x1E, 1), op(0xC9, 0x10102), op(0xCA, 0xABCDEF), op(0xC6, 0x101), op(0xC7, 0x100),
        op(0xC2, 0x30000), op(0xC8, 0xF00000),
        op(0x1F, 1), op(0xCF, 0x112233), op(0xCD, f24(100.0f)), op(0xCE, f24(0.5f)),
        op(0xD6, 0), op(0xD7, 0xFFFF), op(0xE3, 0x00F07A),
    };
    for (uint32_t w : words) e.execute(w);
    const GeState s = build_ge_state(e.context().cmd);
    CHECK(s.fb_addr == 0x04088000u && s.fb_stride == 512 && s.fb_format == PixelFormat::Rgba5551);
    CHECK(s.depth_addr == 0x04110000u && s.depth_stride == 512);
    CHECK(s.scissor_x0 == 4 && s.scissor_y0 == 8 && s.scissor_x1 == 480 && s.scissor_y1 == 272);
    CHECK(s.blend_enable && s.blend_src == 2 && s.blend_dst == 3 && s.blend_equation == 1);
    CHECK(s.blend_fix_src == 0xFF102030u && s.blend_fix_dst == 0xFF405060u);
    CHECK(s.alpha_test_enable && s.alpha_test_func == 6 && s.alpha_test_ref == 0x40 && s.alpha_test_mask == 0x7F);
    CHECK(s.depth_test_enable && s.depth_write_enable && s.depth_func == 7);
    CHECK(s.stencil_test_enable && s.stencil_func == 2 && s.stencil_ref == 0x80 && s.stencil_mask == 0x0F);
    CHECK(s.stencil_fail_op == 2 && s.stencil_zfail_op == 4 && s.stencil_zpass_op == 5);
    CHECK(s.stencil_write_mask == 0);
    CHECK(s.color_test_enable && s.color_test_func == 3 && s.color_test_ref == 0x010203 && s.color_test_mask == 0xFFFF00);
    CHECK(s.logic_op_enable && s.logic_op == 6);
    CHECK(s.color_write_mask == 0x6);  // R fully masked, alpha masked
    CHECK(s.mask_rgb == 0x0000FFu && s.mask_alpha == 0xFFu);
    // Partial masks keep the raw register bits (hardware mask cases).
    e.execute(op(0xE8, 0x0F0F0F));
    e.execute(op(0xE9, 0x80));
    const GeState pm = build_ge_state(e.context().cmd);
    CHECK(pm.mask_rgb == 0x0F0F0Fu && pm.mask_alpha == 0x80u);
    CHECK(pm.color_write_mask == 0xFu);  // partially masked channels count writable
    e.execute(op(0xD6, 0x8000));
    e.execute(op(0xD7, 0xA000));
    const GeState dr = build_ge_state(e.context().cmd);
    CHECK(std::fabs(dr.depth_range_min - 0x8000 / 65535.0f) < 1e-6f);
    CHECK(std::fabs(dr.depth_range_max - 0xA000 / 65535.0f) < 1e-6f);
    CHECK(s.cull_enable && s.cull_front_face && s.cull_front_ccw);
    CHECK(s.depth_clamp_enable && s.dither_enable);
    CHECK(s.texture_enable && s.tex_func == 2 && s.tex_use_alpha && s.tex_double_color);
    CHECK(s.tex_env_color == 0xFFABCDEFu && s.tex_min_filter == 1 && s.tex_mag_filter == 1);
    CHECK(s.tex_wrap_u == 0 && s.tex_wrap_v == 1 && s.tex_max_level == 3);
    CHECK(s.tex_lod_bias == -1.0f);
    CHECK(s.fog_enable && s.fog_color == 0xFF112233u && s.fog_end == 100.0f && s.fog_slope == 0.5f);
    CHECK(s.depth_range_min == 0.0f && s.depth_range_max == 1.0f);
    CHECK(s.dither_matrix[4] == -6 && s.dither_matrix[5] == 7 && s.dither_matrix[6] == 0 &&
          s.dither_matrix[7] == -1 && s.dither_matrix[0] == 0);
    CHECK((s.shader_features & (kShaderAlphaTest | kShaderFog | kShaderStencilTest | kShaderColorTest |
                                kShaderLogicOp | kShaderFramebufferQuantize | kShaderTextureEnabled)) ==
          (kShaderAlphaTest | kShaderFog | kShaderStencilTest | kShaderColorTest | kShaderLogicOp |
           kShaderFramebufferQuantize | kShaderTextureEnabled));
    // Depth writes need the depth test.
    e.execute(op(0x23, 0));
    CHECK(!build_ge_state(e.context().cmd).depth_write_enable);
    // Clear mode folds CLEARMODE bits into the write masks.
    e.execute(op(0xD3, 0x501));
    const GeState c = build_ge_state(e.context().cmd);
    CHECK(c.clear_mode && c.color_write_mask == 7 && c.depth_write_enable && !c.depth_test_enable);
    CHECK(!c.blend_enable && !c.texture_enable && !c.alpha_test_enable && !c.fog_enable);

    // Matrices with upload counters; save/restore context round trip.
    e.execute(op(0x3A, 0));
    for (int i = 0; i < 12; ++i) e.execute(op(0x3B, f24(static_cast<float>(i + 1))));
    e.execute(op(0x3E, 0));
    for (int i = 0; i < 16; ++i) e.execute(op(0x3F, f24(static_cast<float>(i) * 0.5f)));
    e.execute(op(0x2A, 12));
    for (int i = 0; i < 3; ++i) e.execute(op(0x2B, f24(2.0f)));
    e.execute(op(0x01, 0x001234));
    e.execute(op(0x13, 0x000002));
    CHECK(e.context().uploads.world == 12 && e.context().uploads.projection == 16 &&
          e.context().uploads.bone == 3);
    CHECK(e.context().transform.world[11] == 12.0f && e.context().transform.projection[15] == 7.5f);
    CHECK(e.context().transform.bones[1][2] == 2.0f && e.context().transform.bone_cursor == 15);
    CHECK(e.context().vertex_addr == 0x00001234u && e.context().offset_addr == 0x200);
    uint32_t ctx[512];
    e.save_context(ctx);
    CHECK(ctx[384] == 0x0C000000u && ctx[5] == 0x1234u && ctx[7] == 0x200u);
    GeEngine r(g.view);
    CHECK(r.restore_context(ctx));
    CHECK(r.context().transform.world == e.context().transform.world);
    CHECK(r.context().transform.projection == e.context().transform.projection);
    CHECK(r.context().transform.bones == e.context().transform.bones);
    CHECK(r.context().transform.bone_cursor == 15 && r.context().transform.world_cursor == 12);
    CHECK(build_ge_state(r.context().cmd) == build_ge_state(e.context().cmd));
    CHECK(r.context().vertex_addr == e.context().vertex_addr);
    uint32_t ctx2[512];
    r.save_context(ctx2);
    CHECK(std::memcmp(ctx, ctx2, sizeof(ctx)) == 0);
    uint32_t old_layout[512] = {};
    CHECK(!r.restore_context(old_layout));
}

void setup_target(GeEngine& e) {
    for (uint32_t w : {op(0x9C, 0), op(0x9D, 512), op(0xD2, 3), op(0xD4, 0), op(0xD5, (271 << 10) | 479)})
        e.execute(w);
}

void test_draw_emission() {
    gtest::Guest g;
    GeEngine e(g.view);
    gtest::Recorder rec;
    e.set_backend(&rec);
    setup_target(e);
    // Through-mode sprite: u16 tc, 8888 colour, s16 pos.
    const uint32_t V = 0x08010000;
    const uint32_t vtype = 2u | (7u << 2) | (2u << 7) | (1u << 23);
    auto put = [&](uint32_t a, uint16_t u, uint16_t v, uint32_t col, int16_t x, int16_t y, uint16_t z) {
        g.w16(a, u); g.w16(a + 2, v); g.w32(a + 4, col);
        g.w16(a + 8, static_cast<uint16_t>(x)); g.w16(a + 10, static_cast<uint16_t>(y)); g.w16(a + 12, z);
    };
    put(V, 0, 0, 0x11111111, 0, 0, 0);
    put(V + 16, 64, 32, 0x80FF00FF, 240, 136, 65535);
    e.execute(op(0xB8, (5 << 8) | 6));  // 64x32 texture
    e.execute(op(0x12, vtype));
    e.execute(op(0x10, 0));
    e.execute(op(0x01, V & 0xFFFFFF));
    e.execute(op(0x10, 0x080000));
    e.execute(op(0x01, V & 0xFFFFFF));
    CHECK(e.context().vertex_addr == V);
    e.execute(op(0x04, (6 << 16) | 2));
    CHECK(rec.begins == 1 && rec.fb == 0x04000000u);
    CHECK(rec.draws.size() == 1);
    if (rec.draws.size() == 1) {
        const auto& d = rec.draws[0];
        CHECK(d.prim == Primitive::Triangles && d.v.size() == 6);
        CHECK_NEAR(d.v[0].x, -1.0f); CHECK_NEAR(d.v[0].y, -1.0f);
        CHECK_NEAR(d.v[2].x, 0.0f); CHECK_NEAR(d.v[2].y, 0.0f);
        CHECK_NEAR(d.v[2].u, 1.0f); CHECK_NEAR(d.v[2].v, 1.0f);
        CHECK_NEAR(d.v[5].x, -1.0f); CHECK_NEAR(d.v[5].y, 0.0f);
        CHECK(d.v[0].rgba == 0x80FF00FFu);  // flat colour of the 2nd vertex
        CHECK_NEAR(d.v[0].z, 1.0f);
        CHECK(!d.state.cull_enable);
    }
    CHECK(e.context().vertex_addr == V + 32);  // address advanced past the draw

    // Clear-mode sprite -> clear() with the scissor narrowed to the rect.
    put(V + 32, 0, 0, 0, 10, 20, 0);
    put(V + 48, 0, 0, 0x44332211, 100, 120, 0);
    e.execute(op(0xD3, 0x301));
    e.execute(op(0x04, (6 << 16) | 2));
    CHECK(rec.clears.size() == 1);
    if (rec.clears.size() == 1) {
        const auto& [cd, st] = rec.clears[0];
        CHECK(cd.color && cd.alpha && !cd.depth && cd.rgba == 0x44332211u);
        CHECK(st.scissor_x0 == 10 && st.scissor_y0 == 20 && st.scissor_x1 == 100 && st.scissor_y1 == 120);
    }
    e.execute(op(0xD3, 0));

    // Transformed triangle strip, identity matrices, 480x272 viewport.
    const uint32_t T = 0x08020000;
    g.wf(T, 0.0f); g.wf(T + 4, 0.0f); g.wf(T + 8, 0.5f);
    g.wf(T + 12, 1.0f); g.wf(T + 16, 1.0f); g.wf(T + 20, 0.5f);
    g.wf(T + 24, -1.0f); g.wf(T + 28, 1.0f); g.wf(T + 32, 0.5f);
    g.wf(T + 36, -1.0f); g.wf(T + 40, -1.0f); g.wf(T + 44, 0.5f);
    for (uint32_t w : {op(0x42, f24(240.0f)), op(0x43, f24(-136.0f)), op(0x44, f24(-32768.0f)),
                       op(0x45, f24(2048.0f)), op(0x46, f24(2048.0f)), op(0x47, f24(32768.0f)),
                       op(0x4C, (2048 - 240) << 4), op(0x4D, (2048 - 136) << 4),
                       op(0x12, 3u << 7), op(0x01, T & 0xFFFFFF), op(0x04, (4 << 16) | 4)})
        e.execute(w);
    CHECK(rec.draws.size() == 2);
    if (rec.draws.size() == 2) {
        const auto& d = rec.draws[1];
        CHECK(d.prim == Primitive::TriangleStrip && d.v.size() == 4);
        CHECK_NEAR(d.v[0].x, 0.0f); CHECK_NEAR(d.v[0].y, 0.0f);
        CHECK_NEAR(d.v[1].x, 1.0f); CHECK_NEAR(d.v[1].y, -1.0f);   // +y up in GE space -> NDC y down
        CHECK_NEAR(d.v[0].z, (32768.0f - 0.5f * 32768.0f) / 65535.0f);
        CHECK_NEAR(d.v[0].w, 1.0f);
    }
    // Indexed u16 draw reads vertices through the index buffer.
    const uint32_t I = 0x08030000;
    g.w16(I, 3); g.w16(I + 2, 0); g.w16(I + 4, 1);
    e.execute(op(0x12, (3u << 7) | (2u << 11)));
    e.execute(op(0x01, T & 0xFFFFFF));
    e.execute(op(0x02, I & 0xFFFFFF));
    e.execute(op(0x04, (3 << 16) | 3));
    CHECK(rec.draws.size() == 3);
    if (rec.draws.size() == 3) {
        CHECK_NEAR(rec.draws[2].v[0].x, -1.0f); CHECK_NEAR(rec.draws[2].v[0].y, 1.0f);
        CHECK_NEAR(rec.draws[2].v[2].x, 1.0f);
    }
    CHECK(e.context().index_addr == I + 6 && e.context().vertex_addr == T);
    CHECK(e.stats().errors == 0);
    e.flush();
    CHECK(rec.ends == 1);
}

// Hardware truth (cases `cull`, `through_offset*`): culling and the viewport
// offset apply to through-mode triangles too; sprites are never culled and
// through-mode coordinates ignore OFFSETX/Y. CULL bit0 selects the culled
// winding: 0 = CW, 1 = CCW (screen y down).
void test_raw_cull_offset() {
    gtest::Guest g;
    GeEngine e(g.view);
    gtest::RawRecorder rec;
    e.set_backend(&rec);
    setup_target(e);
    const int32_t dx16 = 16 * 16, dy16 = 8 * 16;
    for (uint32_t w : {op(0x42, f24(240.0f)), op(0x43, f24(-136.0f)), op(0x44, f24(-16384.0f)),
                       op(0x45, f24(2048.0f)), op(0x46, f24(2048.0f)), op(0x47, f24(32768.0f)),
                       op(0x4C, ((2048 - 240) << 4) - dx16), op(0x4D, ((2048 - 136) << 4) - dy16),
                       op(0x1D, 1), op(0x9B, 0)})
        e.execute(w);
    GeState cs = build_ge_state(e.context().cmd);
    CHECK(cs.cull_enable && cs.cull_front_face && !cs.cull_front_ccw);  // 0 culls CW
    e.execute(op(0x9B, 1));
    CHECK(build_ge_state(e.context().cmd).cull_front_ccw);  // 1 culls CCW
    e.execute(op(0x9B, 0));

    // vtype: colour 8888 (7<<2), position s16 (2<<7), through mode.
    const uint32_t vt_thr = (7u << 2) | (2u << 7) | (1u << 23);
    auto put_thr = [&](uint32_t a, int16_t x, int16_t y, uint16_t z) {
        g.w32(a, 0xFFFFFFFF);
        g.w16(a + 4, static_cast<uint16_t>(x));
        g.w16(a + 6, static_cast<uint16_t>(y));
        g.w16(a + 8, z);
    };
    const uint32_t V = 0x08010000;
    put_thr(V, 20, 40, 0); put_thr(V + 12, 34, 40, 0); put_thr(V + 24, 20, 54, 0);
    e.execute(op(0x12, vt_thr));
    e.execute(op(0x10, 0x080000));
    e.execute(op(0x01, V & 0xFFFFFF));
    e.execute(op(0x04, (3 << 16) | 3));
    CHECK(rec.raw.size() == 1);
    if (rec.raw.size() == 1) {
        const auto& d = rec.raw[0];
        CHECK(d.prim == Primitive::Triangles && d.v.size() == 3);
        CHECK(d.state.cull_enable);  // through triangles are culled
        CHECK(d.v[0].x16 == 20 * 16 && d.v[0].y16 == 40 * 16);  // OFFSET not applied
        CHECK(d.v[1].x16 == 34 * 16 && d.v[1].y16 == 40 * 16);
    }
    // Through sprite: never culled, offset ignored.
    put_thr(V + 36, 20, 20, 0); put_thr(V + 48, 34, 30, 0);
    e.execute(op(0x01, (V + 36) & 0xFFFFFF));
    e.execute(op(0x04, (6 << 16) | 2));
    CHECK(rec.raw.size() == 2);
    if (rec.raw.size() == 2) {
        const auto& d = rec.raw[1];
        CHECK(d.prim == Primitive::Sprites && d.v.size() == 2);
        CHECK(!d.state.cull_enable);
        CHECK(d.v[0].x16 == 20 * 16 && d.v[0].y16 == 20 * 16);
        CHECK(d.v[1].x16 == 34 * 16 && d.v[1].y16 == 30 * 16);
    }
    // 3D sprite at clip (-0.5,0.5) and (-0.25,0.25) = screen (120,68)/(180,102);
    // OFFSET shifted -16/-8 px moves it to (136,76)/(196,110).
    const uint32_t T = 0x08020000;
    g.wf(T, -0.5f); g.wf(T + 4, 0.5f); g.wf(T + 8, 0.25f);
    g.wf(T + 12, -0.25f); g.wf(T + 16, 0.25f); g.wf(T + 20, 0.75f);
    e.execute(op(0x1F, 1));
    e.execute(op(0xCD, f24(0.0f)));
    e.execute(op(0xCE, f24(1.0f)));
    e.execute(op(0x12, 3u << 7));
    e.execute(op(0x01, T & 0xFFFFFF));
    e.execute(op(0x04, (6 << 16) | 2));
    CHECK(rec.raw.size() == 3);
    if (rec.raw.size() == 3) {
        const auto& d = rec.raw[2];
        CHECK(!d.state.cull_enable);
        CHECK(d.v[0].x16 == 136 * 16 && d.v[0].y16 == 76 * 16);
        CHECK(d.v[1].x16 == 196 * 16 && d.v[1].y16 == 110 * 16);
        CHECK(d.v[0].fog8 == 64 && d.v[1].fog8 == 192);  // floor(256*f), not round(255*f)
    }
    CHECK(e.stats().errors == 0);
}

// Hardware truth (case `signal_jumps`): SIGNAL JUMP (0x10 absolute),
// RJUMP (0x13 relative to the SIGNAL) and OJUMP (0x15 relative to OFFSETADDR).
void test_signal_jumps() {
    gtest::Guest g;
    GeEngine e(g.view);
    const uint32_t L = 0x08001000, J1 = 0x08002000, J2 = 0x08003000, J3 = 0x08004000;
    const uint32_t O = 0x08003800;
    // Main list: S1 at L+0x14 (JUMP J1), S2 at L+0x1C (RJUMP J2), S3 at L+0x28 (OJUMP J3).
    g.list(L, {op(0x10, 0x080000), op(0x13, 0), op(0xCA, 0), op(0xCF, 0), op(0xD9, 0),
               op(0x0E, 0x100000 | ((J1 >> 16) & 0xFFFF)), op(0x0C, J1 & 0xFFFF),
               op(0x0E, 0x130000 | (((J2 - (L + 0x1C)) >> 16) & 0xFFFF)), op(0x0C, (J2 - (L + 0x1C)) & 0xFFFF),
               op(0x13, O >> 8), op(0x0E, 0x150000 | (((J3 - O) >> 16) & 0xFFFF)), op(0x0C, (J3 - O) & 0xFFFF),
               op(0x0F), op(0x0C)});
    g.list(J1, {op(0xCA, 1), op(0x08, (L + 0x1C) & 0xFFFFFF)});
    g.list(J2, {op(0xCF, 1), op(0x08, (L + 0x24) & 0xFFFFFF)});
    g.list(J3, {op(0x13, 0), op(0xD9, 1), op(0x08, (L + 0x30) & 0xFFFFFF)});
    const int id = e.enqueue(L, 0, -1, 0, false);
    e.run();
    CHECK(e.list_sync(id, 1) == kGeCompleted);
    CHECK((e.context().cmd[0xCA] & 0xFFFFFF) == 1);
    CHECK((e.context().cmd[0xCF] & 0xFFFFFF) == 1);
    CHECK((e.context().cmd[0xD9] & 0xFFFFFF) == 1);
    CHECK(e.stats().errors == 0);
}

// GT's captured lists reach no BEZIER/SPLINE and only a zero-count VAP
// (first-boot init list): the commands are counted and never drawn.
void test_unimplemented_counted() {
    gtest::Guest g;
    GeEngine e(g.view);
    gtest::RawRecorder rec;
    e.set_backend(&rec);
    e.execute(op(0x05, 0));
    e.execute(op(0x06, 0));
    e.execute(op(0xF7, 0));
    CHECK(e.stats().patches == 2 && e.stats().immediate == 1);
    CHECK(rec.draws.empty() && rec.raw.empty());
    CHECK(e.stats().errors == 0);
}

void test_transfer() {
    gtest::Guest g;
    GeEngine e(g.view);
    const uint32_t S = 0x08040000, D = 0x08050000;
    for (uint32_t i = 0; i < 64; ++i) g.w32(S + i * 4, i);
    // 4x2 block of 32-bit pixels from (1,1) of a 8-wide source to (2,0) of a 16-wide dest.
    for (uint32_t w : {op(0xB2, S & 0xFFFFFF), op(0xB3, 0x080000 | 8), op(0xB4, D & 0xFFFFFF),
                       op(0xB5, 0x080000 | 16), op(0xEB, (1 << 10) | 1), op(0xEC, 2), op(0xEE, (1 << 10) | 3),
                       op(0xEA, 1)})
        e.execute(w);
    uint32_t v = 0;
    std::memcpy(&v, g.view.ptr(D + 2 * 4, 4), 4);
    CHECK(v == 9);
    std::memcpy(&v, g.view.ptr(D + (16 + 5) * 4, 4), 4);
    CHECK(v == 8 * 2 + 1 + 3);
    CHECK(e.stats().transfers == 1 && e.stats().errors == 0);
}

// Draws reuse what registers fed the last one: a stream of random register writes and draws must give
// exactly what an engine that rebuilds everything for each draw gives.
void test_draws_match_a_fresh_context() {
    gtest::Guest g;
    std::mt19937 rng(1);
    constexpr uint32_t V = 0x08001000, T = 0x08100000;
    for (uint32_t i = 0; i < 4096; i += 4) g.wf(V + i, static_cast<float>(static_cast<int>(rng() % 400) - 100) / 8.0f);
    for (uint32_t i = 0; i < 0x40000; i += 4) g.w32(T + i, rng());
    GeEngine cached(g.view), fresh(g.view);
    gtest::RawRecorder a, b;
    cached.set_backend(&a);
    fresh.set_backend(&b);

    // Two values per register, so writes are changes about half the time.
    const auto value = [&](uint32_t op) -> uint32_t {
        const auto small = [&] { return f24(static_cast<float>(static_cast<int>(rng() % 33) - 16) / 8.0f); };
        if ((op >= 0x17 && op <= 0x28) || op == 0x51) return rng() & 1u;      // enables, normal reversal
        if (op >= 0x2A && op <= 0x41) return (op & 1) == 0 && op != 0x2C && op != 0x2E && op != 0x30 && op != 0x32 ? rng() % 12 : small();
        if (op >= 0x42 && op <= 0x47) return f24(static_cast<float>(100 + rng() % 200));  // viewport
        if (op >= 0x48 && op <= 0x4B) return small();
        if (op >= 0x63 && op <= 0x8E) return small();                         // lights
        if (op == 0xCD || op == 0xCE) return small();                         // fog
        if (op == 0x9C || op == 0x9E) return (rng() % 3) * 0x44000;           // targets
        if (op >= 0xA0 && op <= 0xA7) return 0x100000 + (rng() % 8) * 0x1000;  // textures
        if (op >= 0xA8 && op <= 0xAF) return 0x080000 | 64;
        if (op == 0xB0) return 0x100000 + (rng() % 8) * 0x400;
        if (op == 0xB1) return 0x080000;
        if (op >= 0xB8 && op <= 0xBF) return 0x000404 + (rng() % 2);
        if (op == 0xC2) return (rng() % 3) << 16 | (rng() % 2);
        if (op == 0xC3) return 3 + rng() % 3;
        if (op == 0xC4) return 16;
        if (op == 0xD3) return 0;
        return rng() & 0xFFFFFFu;
    };
    uint32_t values[256][2];
    for (uint32_t op = 0; op < 256; ++op) {
        values[op][0] = value(op);
        values[op][1] = value(op);
        for (int i = 0; i < 16 && values[op][1] == values[op][0]; ++i) values[op][1] = value(op);
    }
    const uint32_t vertex_types[] = {0x180 | 3, 0x800000 | 0x180 | 3 | 0x1C, 0x180 | 0x60 | 3, 0x180 | 0x1C | 0x60 | 3};
    const auto both = [&](uint32_t word) {
        cached.execute(word);
        fresh.execute(word);
    };
    for (uint32_t op = 0x15; op < 0xF0; ++op)
        if (op != 0xC4 && op != 0xEA) both(gtest::op(op, values[op][0]));
    for (int draw = 0; draw < 30000; ++draw) {
        for (uint32_t n = rng() % 4; n > 0; --n) {
            const uint32_t op = 0x15 + rng() % (0xEA - 0x15);
            both(gtest::op(op, values[op][rng() & 1]));
        }
        if (draw % 97 == 0) cached.next_frame(), fresh.next_frame();
        both(gtest::op(0x10, 0x080000));
        both(gtest::op(0x13, 0));
        both(gtest::op(0x12, vertex_types[rng() % 4]));
        both(gtest::op(0x01, 0x1000 + (rng() % 8) * 64));
        uint32_t context[512];
        fresh.save_context(context);
        CHECK(fresh.restore_context(context));
        const size_t before = b.raw.size();
        both(gtest::op(0x04, (rng() % 7) << 16 | 6));
        CHECK(b.raw.size() == before + 1 && a.raw.size() == b.raw.size());
        const auto &x = a.raw.back(), &y = b.raw.back();
        CHECK(x.state == y.state && x.prim == y.prim && x.v.size() == y.v.size());
        for (size_t i = 0; i < x.v.size() && i < y.v.size(); ++i) {
            const auto &p = x.v[i], &q = y.v[i];
            const auto bits = [](float f) { return std::bit_cast<uint32_t>(f); };
            CHECK(p.rgba == q.rgba && p.x16 == q.x16 && p.y16 == q.y16 && p.z == q.z && p.fog8 == q.fog8 &&
                  bits(p.w) == bits(q.w) && bits(p.s_raw) == bits(q.s_raw) && bits(p.t_raw) == bits(q.t_raw) &&
                  bits(p.clip_z) == bits(q.clip_z));
        }
        if (g_failures) return;
    }
    CHECK(a.uploads == b.uploads);
    CHECK(a.states < b.states);  // it did reuse something
}

} // namespace

int main() {
    test_draws_match_a_fresh_context();
    test_stall();
    test_call_ret_base_offset();
    test_jump_origin();
    test_signals();
    test_queue_and_errors();
    test_bounding_box();
    test_state_roundtrip();
    test_draw_emission();
    test_raw_cull_offset();
    test_signal_jumps();
    test_unimplemented_counted();
    test_transfer();
    if (g_failures) {
        std::fprintf(stderr, "%d failure(s)\n", g_failures);
        return 1;
    }
    std::puts("ge_engine_tests: all passed");
    return 0;
}
