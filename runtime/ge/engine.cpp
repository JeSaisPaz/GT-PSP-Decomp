// GT native runtime: PSP GE display-list processor (MIT; see THIRD_PARTY.md).
// List/queue semantics follow the sceGe behaviour notes in note 12 (Library
// answer 20261216T123500Z); no third-party code.
#include "ge/engine.hpp"
#include "ge/gemath.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <iterator>
#include <vector>

#ifdef GT_GE_HAVE_TEXTURE
#include "ge/texture.hpp"
#endif

namespace gt::ge {
namespace {

constexpr int kMaxLists = 64;
constexpr int kStackDepth = 32;
constexpr uint32_t kIdXor = 0x35000000u;
// shortcut: a runaway list (no stall, no END) is cut after this many words per
// run() and completed with an error; raise if a real list ever hits it.
constexpr uint64_t kRunBudget = 64ull << 20;

enum class LState { None, Queued, Running, Paused, Completed };
enum class Stop { Stalled, Finished, Paused, Error };

// base_word != 0 marks a SIGNAL CALL entry (BASE register | 0x10 << 24).
struct StackEntry { uint32_t pc, offset, base_word; };

struct List {
    LState state = LState::None;
    uint32_t start = 0, pc = 0, stall = 0, arg = 0;
    int cbid = -1;
    bool started = false;
    StackEntry stack[kStackDepth]{};
    int sp = 0;
    bool finish_pending = false;
    uint32_t finish_data = 0;
    bool signal_pending = false;
    uint32_t signal_data = 0, signal_addr = 0;
    bool pause_pending = false;   // HANDLER_PAUSE seen, waiting for FINISH
    uint32_t pause_signal = 0;
    bool pause_window = false;    // paused by HANDLER_PAUSE until continue
    bool swallow_finish = false;  // SIGNAL SYNC
};

inline uint32_t ld32(const uint8_t* p) {
    uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
inline uint8_t x4(uint32_t v) { v &= 15u; return static_cast<uint8_t>((v << 4) | v); }
inline uint8_t x5(uint32_t v) { v &= 31u; return static_cast<uint8_t>((v << 3) | (v >> 2)); }
inline uint8_t x6(uint32_t v) { v &= 63u; return static_cast<uint8_t>((v << 2) | (v >> 4)); }

uint32_t rgba_from16(uint16_t p, PixelFormat f) {
    uint32_t r, g, b, a;
    switch (f) {
    case PixelFormat::Rgb565: r = x5(p); g = x6(p >> 5); b = x5(p >> 11); a = 255; break;
    case PixelFormat::Rgba5551: r = x5(p); g = x5(p >> 5); b = x5(p >> 10); a = (p & 0x8000u) ? 255 : 0; break;
    default: r = x4(p); g = x4(p >> 4); b = x4(p >> 8); a = x4(p >> 12); break;
    }
    return r | (g << 8) | (b << 16) | (a << 24);
}

// Commands with no GE meaning (Library command table "unknown").
bool is_unknown_command(uint32_t c) {
    switch (c) {
    case 0x03: case 0x0D: case 0x11: case 0x29: case 0x34: case 0x35: case 0x39:
    case 0x4E: case 0x4F: case 0x52: case 0x59: case 0x5A: case 0xB6: case 0xB7:
    case 0xD1: case 0xED: case 0xEF: case 0xFA: case 0xFB: case 0xFC: case 0xFD: case 0xFE:
        return true;
    default:
        return false;
    }
}

// GE screen-space values for bit-exact backends (see GeVertex).
void raw_vertices(const CommandWords& c, const ProcessedVertex* pv, uint32_t count, GeVertex* gv) {
    auto floor_i32 = [](float x) -> int32_t {
        if (x >= -2147483648.0f && x < 2147483648.0f) {
            const int32_t t = static_cast<int32_t>(x);
            return (x >= 0.0f || static_cast<float>(t) == x) ? t : t - 1;
        }
        return static_cast<int32_t>(std::floor(x));
    };
    auto fog8 = [](float f) -> uint8_t {
        const float v = f * 256.0f;
        if (v <= 0.0f) return 0;
        if (v >= 255.0f) return 255;
        return static_cast<uint8_t>(static_cast<int>(v));
    };
    const float sx = decode_float24(c[0x42] & 0xFFFFFFu), cx = decode_float24(c[0x45] & 0xFFFFFFu);
    const float sy = decode_float24(c[0x43] & 0xFFFFFFu), cy = decode_float24(c[0x46] & 0xFFFFFFu);
    const float sz = decode_float24(c[0x44] & 0xFFFFFFu), cz = decode_float24(c[0x47] & 0xFFFFFFu);
    const int32_t ox = static_cast<int32_t>(c[0x4C] & 0xFFFFu), oy = static_cast<int32_t>(c[0x4D] & 0xFFFFu);
    for (uint32_t i = 0; i < count; ++i) {
        const ProcessedVertex& p = pv[i];
        GeVertex& g = gv[i];
        g.rgba = p.rgba;
        g.clip_x = p.x;
        g.clip_y = p.y;
        g.clip_z = p.z;
        g.through = p.through;
        g.s_raw = p.u;
        g.t_raw = p.v;
        // GE fog factor: min(floor(256*f), 255) (hardware tex_fog z0.25/z0.75).
        g.fog8 = fog8(p.fog);
        if (p.through) {
            g.x16 = static_cast<int32_t>(p.x * 16.0f);
            g.y16 = static_cast<int32_t>(p.y * 16.0f);
            g.z = static_cast<int32_t>(p.z);
            g.w = 1.0f;
        } else {
            // GE viewport: ndc = f24(clip_c) * GERecip(f24(w)), product f24,
            // scaled = GEAdd(f24(ndc * scale), centre), then floor(*16) - OFFSET.
            const float rw = ge_recip(f24(p.w));
            auto scaled = [&](float clip, float scale, float centre) {
                const float ndc = product_to_f24(static_cast<double>(f24(clip)) * rw);
                return ge_add(product_to_f24(static_cast<double>(ndc) * scale), centre);
            };
            g.x16 = floor_i32(scaled(p.x, sx, cx) * 16.0f) - ox;
            g.y16 = floor_i32(scaled(p.y, sy, cy) * 16.0f) - oy;
            g.z = floor_i32(scaled(p.z, sz, cz));
            g.w = p.w;
        }
    }
}

// Vertex indices of a draw: `isz` bytes each at `ip`, or 0, 1, 2... without an index buffer.
inline uint32_t vertex_index(const uint8_t* ip, uint32_t isz, uint32_t i) {
    if (isz == 0) return i;
    ip += static_cast<size_t>(i) * isz;
    return isz == 1 ? ip[0] : static_cast<uint32_t>(ip[0] | (ip[1] << 8));
}

// GE state of vertex processing, shared by the draws it did not change between.
struct VertexState {
    CommandWords cmd;
    TransformState transform;
};

struct DrawVertices final : GeVertexSource {
    GuestView guest;
    const VertexState* state = nullptr;
    VertexLayout layout;
    uint32_t vertex_addr = 0, count = 0;
    const uint8_t* indices = nullptr;

    GeRawVertices raw() const override {
        return {guest.ptr(vertex_addr, layout.stride), indices, count, &layout, state->cmd.data(), &state->transform};
    }
    void decode(GeVertex* out) const override {
        ProcessedVertex pv[64];
        for (uint32_t at = 0; at < count; at += 64) {
            const uint32_t n = std::min<uint32_t>(64, count - at);
            for (uint32_t i = 0; i < n; ++i)
                process_vertex(guest, vertex_addr + vertex_index(indices, layout.index_size(), at + i) * layout.stride,
                               layout, state->cmd, state->transform, pv[i]);
            raw_vertices(state->cmd, pv, n, out + at);
        }
    }
};

} // namespace

struct GeEngine::Impl {
    GuestView guest;
    GeBackend* backend = nullptr;
    bool drawing = true;
    GeContext ctx;
    GeStats stats;
    List lists[kMaxLists];
    std::deque<int> queue;
    int last_slot = -1;
    uint32_t cb_end_addr = 0;
    bool bbox_pass = true;
    uint32_t last_prim = 0;

    // Backend frame tracking.
    bool frame_active = false;
    uint32_t frame_fb = 0, frame_stride = 0;
    PixelFormat frame_format = PixelFormat::Rgba8888;
    bool state_valid = false;
    GeState last_state;  // what the backend has
    GeState state;       // from the registers, before per-draw changes
    const CarMark* car = nullptr;  // whose part of the list this is
    bool car_drawn = false;        // by the backend: the game's own is left out
    uint32_t tint = 0;  // blue, green, red of tinted_prim(); 0: none
    uint8_t stale = 0xFF;  // WordUse bits of registers written since what they feed was rebuilt
    uint64_t texture_epoch = 0;

    // Alive until the backend's end_frame().
    std::deque<VertexState> vertex_states;
    std::deque<DrawVertices> deferred;

    std::vector<ProcessedVertex> pv;
    std::vector<Vertex> verts;
    std::vector<Vertex> out;
    std::vector<GeVertex> gv;

#ifdef GT_GE_HAVE_TEXTURE
    TextureCache tex;
    explicit Impl(const GuestView& g) : guest(g), tex(g) { load_default_recip_tables(); }
#else
    explicit Impl(const GuestView& g) : guest(g) { load_default_recip_tables(); }
#endif

    void error(std::string msg) {
        ++stats.errors;
        stats.last_error = std::move(msg);
    }

    static int id_of(int slot) { return static_cast<int>(kIdXor ^ static_cast<uint32_t>(slot)); }
    static int slot_of(int id) {
        const uint32_t s = static_cast<uint32_t>(id) ^ kIdXor;
        return s < static_cast<uint32_t>(kMaxLists) ? static_cast<int>(s) : -1;
    }

    int status_of(const List& l) const {
        switch (l.state) {
        case LState::Completed: return kGeCompleted;
        case LState::Queued: return l.started ? kGePaused : kGeQueued;
        case LState::Paused: return kGePaused;
        case LState::Running:
            if (l.pause_pending) return kGePaused;
            return (l.stall != 0 && l.pc == l.stall) ? kGeStalling : kGeDrawing;
        default: return kGeErrInvalidId;
        }
    }

    void fire(int cbid, int kind, uint32_t arg, uint32_t end_addr) {
        if (cbid < 0 || !on_callback_ptr || !*on_callback_ptr) return;
        cb_end_addr = end_addr;
        (*on_callback_ptr)(cbid, kind, arg);
    }
    std::function<void(int, int, uint32_t)>* on_callback_ptr = nullptr;
    const std::function<const CarMark*(uint32_t)>* car_mark_ptr = nullptr;

    // ---- list execution -------------------------------------------------
    Stop execute_list(List& l, uint32_t& end_addr) {
        for (uint64_t n = 0; n < kRunBudget; ++n) {
            if (l.stall != 0 && l.pc == l.stall) return Stop::Stalled;
            const uint8_t* p = guest.ptr(l.pc, 4);
            if (p == nullptr) {
                error("GE pc outside guest memory");
                return Stop::Error;
            }
            const uint32_t word = ld32(p);
            const uint32_t op = word >> 24, data = word & 0x00FFFFFFu;
            const uint32_t here = l.pc;
            l.pc = (l.pc + 4) & 0x0FFFFFFFu;
            switch (op) {
            case 0x08:  // JUMP
                ++stats.commands; ++stats.seen[op];
                l.pc = ge_address(ctx, data & 0x00FFFFFCu);
                break;
            case 0x09:  // BJUMP: BASE bits 23:16 -> 31:24, no offset
                ++stats.commands; ++stats.seen[op];
                if (!bbox_pass)
                    l.pc = (((ctx.cmd[0x10] & 0x00FF0000u) << 8) | (data & 0x00FFFFFCu)) & 0x0FFFFFFFu;
                break;
            case 0x0A: {  // CALL: plain CALLs nest only two deep, a third is skipped
                ++stats.commands; ++stats.seen[op];
                int depth = 0;
                for (int i = l.sp - 1; i >= 0 && l.stack[i].base_word == 0; --i) ++depth;
                if (depth >= 2) break;
                if (l.sp >= kStackDepth) {
                    error("GE call stack overflow");
                    return Stop::Error;
                }
                l.stack[l.sp++] = {l.pc, ctx.offset_addr, 0};
                l.pc = ge_address(ctx, data & 0x00FFFFFCu);
                break;
            }
            case 0x0B:  // RET: pc + offset (BASE untouched); empty stack: ignored
                ++stats.commands; ++stats.seen[op];
                if (l.sp <= 0) break;
                --l.sp;
                l.pc = l.stack[l.sp].pc;
                ctx.offset_addr = l.stack[l.sp].offset;
                break;
            case 0x0C: {  // END
                ++stats.commands; ++stats.seen[op];
                if (l.finish_pending) {
                    l.finish_pending = false;
                    l.signal_pending = false;  // FINISH wins over a pending SIGNAL
                    if (l.swallow_finish) {
                        l.swallow_finish = false;
                        break;
                    }
                    end_addr = l.pc;
                    return Stop::Finished;
                }
                if (l.signal_pending) {
                    l.signal_pending = false;
                    Stop s;
                    if (handle_signal(l, data & 0xFFFFu, s)) return s;
                }
                break;
            }
            case 0x0E:  // SIGNAL (acts at the following END)
                ++stats.commands; ++stats.seen[op];
                l.signal_pending = true;
                l.signal_data = data;
                l.signal_addr = here;
                break;
            case 0x0F:  // FINISH (acts at the following END)
                ++stats.commands; ++stats.seen[op];
                l.finish_pending = true;
                l.finish_data = data & 0xFFFFu;
                break;
            case 0x14:  // ORIGIN: offset = address of this command
                ++stats.commands; ++stats.seen[op];
                ctx.cmd[op] = word;
                ctx.offset_addr = here;
                break;
            default:
                exec(word);
                break;
            }
        }
        error("GE run budget exhausted (runaway list)");
        return Stop::Error;
    }

    // Returns true if the list must stop with `stop`.
    bool handle_signal(List& l, uint32_t enddata, Stop& stop) {
        ++stats.signals;
        const uint32_t behaviour = (l.signal_data >> 16) & 0xFFu;
        const uint32_t sig = l.signal_data & 0xFFFFu;
        const uint32_t target = (sig << 16) | enddata;
        switch (behaviour) {
        case 0x01:  // HANDLER_SUSPEND
        case 0x02:  // HANDLER_CONTINUE (run like SUSPEND: synchronous GE)
            fire(l.cbid, kGeSignal, sig, l.pc);
            return false;
        case 0x03:  // HANDLER_PAUSE: callback at the next FINISH
            l.pause_pending = true;
            l.pause_signal = sig;
            return false;
        case 0x08:  // SYNC: swallow the next FINISH
            l.swallow_finish = true;
            return false;
        case 0x10: l.pc = target & 0x0FFFFFFCu; return false;
        case 0x13: l.pc = (l.signal_addr + target) & 0x0FFFFFFCu; return false;
        case 0x15: l.pc = (ctx.offset_addr + target) & 0x0FFFFFFCu; return false;
        case 0x11: case 0x14: case 0x16: {
            if (l.sp >= kStackDepth) {
                error("GE signal call stack overflow");
                stop = Stop::Error;
                return true;
            }
            l.stack[l.sp++] = {l.pc, ctx.offset_addr, (ctx.cmd[0x10] & 0x00FFFFFFu) | (0x10u << 24)};
            const uint32_t base = behaviour == 0x11 ? 0 : (behaviour == 0x14 ? l.signal_addr : ctx.offset_addr);
            l.pc = (base + target) & 0x0FFFFFFCu;
            return false;
        }
        case 0x12:  // SIGNAL RET: pc, offset and BASE; empty stack: ignored
            if (l.sp <= 0) return false;
            --l.sp;
            l.pc = l.stack[l.sp].pc;
            ctx.offset_addr = l.stack[l.sp].offset;
            if (l.stack[l.sp].base_word != 0) ctx.cmd[0x10] = (0x10u << 24) | (l.stack[l.sp].base_word & 0x00FFFFFFu);
            return false;
        default:
            error("GE unsupported SIGNAL behaviour " + std::to_string(behaviour));
            return false;
        }
    }

    void run() {
        while (!queue.empty()) {
            List& l = lists[queue.front()];
            if (l.state == LState::Paused) break;
            if (l.state == LState::Queued) l.state = LState::Running;
            l.started = true;
            uint32_t end_addr = 0;
            const Stop s = execute_list(l, end_addr);
            if (s == Stop::Stalled || s == Stop::Paused) break;
            const int slot = queue.front();
            if (s == Stop::Finished && l.pause_pending) {
                // HANDLER_PAUSE: the signal callback replaces the finish one and
                // the list waits, paused, for sceGeContinue.
                l.pause_pending = false;
                l.pause_window = true;
                l.state = LState::Paused;
                ++stats.signals;
                fire(l.cbid, kGeSignal, l.pause_signal, end_addr);
                break;
            }
            end_target();  // the guest may reuse the list's vertices and read its output from here on
            l.state = LState::Completed;
            if (s == Stop::Finished) {
                ++stats.finishes;
                fire(l.cbid, kGeFinish, l.finish_data, end_addr);
            }
            if (!queue.empty() && queue.front() == slot) queue.pop_front();
        }
    }

    // ---- commands ------------------------------------------------------
    void exec(uint32_t word) {
        const uint32_t op = word >> 24, data = word & 0x00FFFFFFu;
        ++stats.commands;
        ++stats.seen[op];
        switch (op) {
        case 0x04: ctx.cmd[op] = word; tinted_prim(data); return;
        case 0x0D: tint = data; return;
        case 0x11:
            car = data != 0 && car_mark_ptr && *car_mark_ptr ? (*car_mark_ptr)(data) : nullptr;
            car_drawn = false;
            if (data == 0 && backend != nullptr) backend->end_car();
            return;
        case 0x05: case 0x06: ctx.cmd[op] = word; ++stats.patches; return;
        case 0x07: ctx.cmd[op] = word; bounding_box(data & 0xFFFFu); return;
        case 0x08: case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0E: case 0x0F: case 0x14:
            return;  // list control outside a list
        case 0xC4:
            ctx.cmd[op] = word;
            ++stats.clut_loads;
#ifdef GT_GE_HAVE_TEXTURE
            tex.load_clut(ctx.cmd);
#endif
            stale |= kUseTexture;
            return;
        case 0xEA: ctx.cmd[op] = word; transfer(data); return;
        case 0xF7: ctx.cmd[op] = word; ++stats.immediate; return;
        default: break;
        }
        if (is_unknown_command(op)) ++stats.unknown[op];
        state_word(word);
    }

    void state_word(uint32_t word) {
        const uint32_t op = word >> 24;
        // Matrix words advance a cursor: the same word again is a change.
        if (ctx.cmd[op] != word || (op >= 0x2A && op <= 0x41)) stale |= word_use(op);
        apply_state_word(ctx, word);
    }

    void begin_target(const GeState& st) {
        if (frame_active && st.fb_addr == frame_fb && st.fb_stride == frame_stride &&
            st.fb_format == frame_format)
            return;
        end_target();
        frame_active = true;
        frame_fb = st.fb_addr;
        frame_stride = st.fb_stride;
        frame_format = st.fb_format;
        state_valid = false;
        backend->begin_frame(frame_fb, frame_stride, frame_format);
    }

    void end_target() {
        if (!frame_active) return;
        frame_active = false;
        if (backend) backend->end_frame();
        deferred.clear();
        vertex_states.clear();
#ifdef GT_GE_HAVE_TEXTURE
        const uint32_t bpp = frame_format == PixelFormat::Rgba8888 ? 4u : 2u;
        tex.invalidate(frame_fb, frame_stride * 272u * bpp);
#endif
    }

    void push_state(const GeState& st) {
        if (state_valid && st == last_state) return;
        last_state = st;
        state_valid = true;
        backend->set_state(st);
    }

#ifdef GT_GE_HAVE_TEXTURE
    // The bound texture may be a picture the GE drew.
    void texture_access() {
        const uint32_t base = ctx.cmd[0xA8], format = ctx.cmd[0xC3] & 15u;
        const uint32_t address = (ctx.cmd[0xA0] & 0xFFFFF0u) | (base & 0xF0000u) << 8;
        if ((address & 0x1C000000u) != 0x04000000u) return;
        const uint32_t rows = 1u << (ctx.cmd[0xB8] >> 8 & 15u);
        const uint32_t bytes = ((base & 0x7FFu) * rows * tex_bits(format)) / 8;
        if (backend->guest_access(address, bytes, false)) tex.invalidate(address, bytes);
    }
    static uint32_t tex_bits(uint32_t format) {
        constexpr uint8_t bits[16] = {16, 16, 16, 32, 4, 8, 16, 32, 4, 8, 8, 8, 8, 8, 8, 8};
        return bits[format];
    }
#endif

    // `state` with the changes this draw makes to it, bound to its target. Returns false when the backend
    // already has it but for the texture level, which is then brought up to date.
    bool draw_state(Primitive p, bool through, GeState& st) {
        const uint8_t changed = stale;
        stale &= kUseVertex;
        if (changed & (kUseRaster | kUseLevel)) {
            if (changed & kUseRaster) {
                const TextureHandle bound = state.texture;
                state = build_ge_state(ctx.cmd);
                state.texture = bound;
            }
            set_texture_level(state, ctx.cmd);
        }
#ifdef GT_GE_HAVE_TEXTURE
        if (state.texture_enable && ((changed & (kUseTexture | kUseRaster)) || texture_epoch != tex.epoch())) {
            texture_access();
            state.texture = tex.bind(ctx.cmd, *backend);
            texture_epoch = tex.epoch();
        }
#endif
        if (!state.texture_enable) state.texture = kNoTexture;
        const bool sprites = p == Primitive::Sprites;
        if (state_valid && frame_active && !(changed & (kUseRaster | kUseTexture)) && state.texture == last_state.texture &&
            sprites == last_sprites && through == last_through) {
            if (changed & kUseLevel) {
                set_texture_level(last_state, ctx.cmd);
                backend->set_texture_level(last_state);
            }
            return false;
        }
        last_sprites = sprites;
        last_through = through;
        st = state;
        if (sprites) st.cull_enable = false;  // rectangles are never culled
        if (through) {
            st.fog_enable = false;
            st.shader_features &= ~kShaderFog;
        }
        begin_target(st);
        return true;
    }
    bool last_sprites = false, last_through = false;

    bool decode(uint32_t count, const VertexLayout& ly) {
        pv.resize(count);
        verts.resize(count);
        const uint32_t isz = ly.index_size();
        std::string err;
        for (uint32_t i = 0; i < count; ++i) {
            const uint8_t* ip = nullptr;
            if (isz != 0 && (ip = guest.ptr(ctx.index_addr + i * isz, isz)) == nullptr) {
                error("GE index out of range");
                return false;
            }
            const uint32_t idx = isz != 0 ? vertex_index(ip, isz, 0) : i;
            if (!process_vertex(guest, ctx.vertex_addr + idx * ly.stride, ly, ctx.cmd, ctx.transform, pv[i], &err)) {
                error("GE vertex: " + err);
                return false;
            }
            apply_viewport(pv[i], ctx.cmd, verts[i]);
        }
        return true;
    }

    // A draw whose vertices all lie in guest memory, to be transformed by the backend; null for draws
    // decode() must report on.
    const GeVertexSource* deferred_vertices(uint32_t count, const VertexLayout& ly) {
        if (!backend->wants_ge_vertices()) return nullptr;
        const uint32_t isz = ly.index_size();
        const uint8_t* ip = nullptr;
        uint32_t last = count - 1;
        if (isz != 0) {
            ip = guest.ptr(ctx.index_addr, count * isz);
            if (ip == nullptr) return nullptr;
            last = 0;
            for (uint32_t i = 0; i < count; ++i) last = std::max(last, vertex_index(ip, isz, i));
        }
        if (guest.ptr(ctx.vertex_addr, (last + 1) * ly.stride) == nullptr) return nullptr;
        if ((stale & kUseVertex) || vertex_states.empty()) {
            vertex_states.push_back({ctx.cmd, ctx.transform});
            stale &= static_cast<uint8_t>(~kUseVertex);
        }
        DrawVertices& v = deferred.emplace_back();
        v.guest = guest;
        v.state = &vertex_states.back();
        v.layout = ly;
        v.vertex_addr = ctx.vertex_addr;
        v.count = count;
        v.indices = ip;
        return &v;
    }

    // The colour a mod gives the sky (runtime/native/race_hooks.c), as command 0x0D, which the PSP does not have and the
    // game does not write. What is drawn without light gets it as the light of a scene without lamps, which multiplies.
    void tinted_prim(uint32_t data) {
        if (tint == 0 || (ctx.cmd[0x17] & 1u)) return prim(data);
        const uint32_t words[] = {0x17000001u, 0x18000000u, 0x19000000u, 0x1A000000u, 0x1B000000u,
                                  0x53000001u, 0x54000000u, 0x5C000000u | tint, 0x5D0000FFu};
        uint32_t own[std::size(words)];
        for (size_t i = 0; i < std::size(words); ++i) {
            own[i] = ctx.cmd[words[i] >> 24];
            state_word(words[i]);
        }
        prim(data);
        for (size_t i = 0; i < std::size(words); ++i) state_word((words[i] & 0xFF000000u) | (own[i] & 0x00FFFFFFu));
    }

    void prim(uint32_t data) {
        ++stats.prims;
        const uint32_t count = data & 0xFFFFu;
        uint32_t type = (data >> 16) & 7u;
        if (type == 7) type = last_prim;
        last_prim = type;
        VertexLayout ly;
        std::string err;
        if (!build_vertex_layout(ctx.cmd[0x12] & 0x00FFFFFFu, ly, &err)) {
            error("GE vertex type: " + err);
            return;
        }
        if (count == 0) return;
        stats.vertices += count;
        const Primitive p = static_cast<Primitive>(type);
        const bool draw = backend != nullptr && drawing && !car_drawn;
        GeState st;
        const bool new_state = draw && draw_state(p, ly.through, st);
        // Clear-mode through sprites are GE clear rectangles: emit clear() on every backend, including
        // raw-vertex ones (bit 8/9/10, not MASK).
        const bool clear_draw = draw && state.clear_mode && p == Primitive::Sprites && ly.through;
        const GeVertexSource* source = draw && !clear_draw ? deferred_vertices(count, ly) : nullptr;
        const bool ok = !draw || source != nullptr || decode(count, ly);
        // The GE advances the address it read from after every draw.
        if (ly.index_size() != 0) ctx.index_addr += count * ly.index_size();
        else ctx.vertex_addr += count * ly.stride;
        if (!draw) return;
        if (!ok) {
            state_valid = state_valid && !new_state;  // the backend never saw it
            return;
        }
        if (clear_draw) {
            clear_sprites(new_state ? st : last_state, count);
            stale |= kUseRaster;  // it left its rectangles' scissor in the backend
            return;
        }
        if (new_state) push_state(st);
        if (car != nullptr && source != nullptr && !ly.through) {
            car_drawn = backend->draw_car(*car, *source);
            car = nullptr;
            if (car_drawn) return;
        }
        if (backend->wants_ge_vertices()) {
            if (source != nullptr) {
                backend->draw_ge_source(p, source, count);
            } else {
                gv.resize(count);
                raw_vertices(ctx.cmd, pv.data(), count, gv.data());
                backend->draw_ge(p, gv.data(), count);
            }
            ++stats.draws;
            return;
        }
        if (p == Primitive::Sprites) {
            expand_sprites(count);
            if (!out.empty()) {
                backend->draw(Primitive::Triangles, out.data(), static_cast<uint32_t>(out.size()));
                ++stats.draws;
            }
            return;
        }
        backend->draw(p, verts.data(), count);
        ++stats.draws;
    }

    void expand_sprites(uint32_t count) {
        out.clear();
        for (uint32_t i = 0; i + 1 < count; i += 2) {
            const Vertex& a = verts[i];
            const Vertex& b = verts[i + 1];
            const float iwa = a.w != 0.0f ? 1.0f / a.w : 1.0f;
            const float iwb = b.w != 0.0f ? 1.0f / b.w : 1.0f;
            const float ax = a.x * iwa, ay = a.y * iwa, bx = b.x * iwb, by = b.y * iwb;
            const float ua = a.u / a.q, va = a.v / a.q, ub = b.u / b.q, vb = b.v / b.q;
            Vertex c = b;  // colour, fog, depth from the second vertex
            c.z = b.z * iwb;
            c.w = 1.0f;
            c.q = 1.0f;
            auto corner = [&](float x, float y, float u, float v) {
                c.x = x; c.y = y; c.u = u; c.v = v;
                out.push_back(c);
            };
            corner(ax, ay, ua, va); corner(bx, ay, ub, va); corner(bx, by, ub, vb);
            corner(ax, ay, ua, va); corner(bx, by, ub, vb); corner(ax, by, ua, vb);
        }
    }

    void clear_sprites(GeState st, uint32_t count) {
        const uint32_t cm = ctx.cmd[0xD3];
        for (uint32_t i = 0; i + 1 < count; i += 2) {
            const ProcessedVertex& a = pv[i];
            const ProcessedVertex& b = pv[i + 1];
            GeState s = st;
            s.scissor_x0 = std::max(s.scissor_x0, static_cast<int32_t>(std::floor(std::min(a.x, b.x))));
            s.scissor_y0 = std::max(s.scissor_y0, static_cast<int32_t>(std::floor(std::min(a.y, b.y))));
            s.scissor_x1 = std::min(s.scissor_x1, static_cast<int32_t>(std::floor(std::max(a.x, b.x))));
            s.scissor_y1 = std::min(s.scissor_y1, static_cast<int32_t>(std::floor(std::max(a.y, b.y))));
            if (s.scissor_x1 <= s.scissor_x0 || s.scissor_y1 <= s.scissor_y0) continue;
            push_state(s);
            ClearDesc cd;
            cd.color = (cm & 0x100u) != 0;
            cd.alpha = (cm & 0x200u) != 0;
            cd.depth = (cm & 0x400u) != 0;
            cd.rgba = b.rgba;
            cd.depth_value = b.z / 65535.0f;
            backend->clear(cd);
            ++stats.clears;
        }
    }

    // BOUNDINGBOX: reads `count` vertices like a PRIM (and advances VADDR /
    // IADDR); the box is "not visible" only when, for one of the four screen
    // bounds (or the two depth planes with depth clip on), no vertex is inside.
    // Count 0 just clears the result.
    void bounding_box(uint32_t count) {
        ++stats.bbox_tests;
        bbox_pass = false;
        VertexLayout ly;
        if (count == 0 || !build_vertex_layout(ctx.cmd[0x12] & 0x00FFFFFFu, ly)) return;
        const CommandWords& c = ctx.cmd;
        const float ox = static_cast<float>(c[0x4C] & 0xFFFFu) / 16.0f;
        const float oy = static_cast<float>(c[0x4D] & 0xFFFFu) / 16.0f;
        const float left = ox + static_cast<float>(std::max(c[0x15] & 0x3FFu, c[0xD4] & 0x3FFu)) - 1.0f;
        const float top = oy + static_cast<float>(std::max((c[0x15] >> 10) & 0x3FFu, (c[0xD4] >> 10) & 0x3FFu)) - 1.0f;
        const float right = ox + static_cast<float>(std::min(c[0x16] & 0x3FFu, c[0xD5] & 0x3FFu)) + 1.0f;
        const float bottom = oy + static_cast<float>(std::min((c[0x16] >> 10) & 0x3FFu, (c[0xD5] >> 10) & 0x3FFu)) + 1.0f;
        const bool depth_clip = (c[0x1C] & 1u) != 0;
        const float sx = decode_float24(c[0x42] & 0xFFFFFFu), cx = decode_float24(c[0x45] & 0xFFFFFFu);
        const float sy = decode_float24(c[0x43] & 0xFFFFFFu), cy = decode_float24(c[0x46] & 0xFFFFFFu);
        const uint32_t isz = ly.index_size();
        bool inside[6] = {false, false, false, false, !depth_clip, !depth_clip};
        ProcessedVertex v;
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t idx = i;
            if (isz != 0) {
                const uint8_t* ip = guest.ptr(ctx.index_addr + i * isz, isz);
                if (ip == nullptr) break;
                idx = isz == 1 ? ip[0] : static_cast<uint32_t>(ip[0] | (ip[1] << 8));
            }
            if (!process_vertex(guest, ctx.vertex_addr + idx * ly.stride, ly, ctx.cmd, ctx.transform, v)) break;
            const float px = ly.through ? v.x : v.x / v.w * sx + cx;
            const float py = ly.through ? v.y : v.y / v.w * sy + cy;
            inside[0] |= px >= left;
            inside[1] |= px <= right;
            inside[2] |= py >= top;
            inside[3] |= py <= bottom;
            inside[4] |= v.z >= -v.w;
            inside[5] |= v.z <= v.w;
        }
        bbox_pass = inside[0] && inside[1] && inside[2] && inside[3] && inside[4] && inside[5];
        if (isz != 0) ctx.index_addr += count * isz;
        else ctx.vertex_addr += count * ly.stride;
    }

    void transfer(uint32_t data) {
        ++stats.transfers;
        end_target();  // draws before the transfer come first
        const CommandWords& c = ctx.cmd;
        const uint32_t bpp = (data & 1u) ? 4u : 2u;
        const uint32_t src = (c[0xB2] & 0x00FFFFF0u) | ((c[0xB3] & 0x00FF0000u) << 8);
        const uint32_t dst = (c[0xB4] & 0x00FFFFF0u) | ((c[0xB5] & 0x00FF0000u) << 8);
        const uint32_t sw = c[0xB3] & 0x7F8u, dw = c[0xB5] & 0x7F8u;
        const uint32_t sx = c[0xEB] & 0x3FFu, sy = (c[0xEB] >> 10) & 0x3FFu;
        const uint32_t dx = c[0xEC] & 0x3FFu, dy = (c[0xEC] >> 10) & 0x3FFu;
        const uint32_t w = (c[0xEE] & 0x3FFu) + 1, h = ((c[0xEE] >> 10) & 0x3FFu) + 1;
        const uint32_t row = w * bpp;
        if (backend != nullptr) {
            backend->guest_access(src + sy * sw * bpp, h * sw * bpp, false);
            backend->guest_access(dst + dy * dw * bpp, h * dw * bpp, true);
        }
        for (uint32_t y = 0; y < h; ++y) {
            const uint8_t* s = guest.ptr(src + ((sy + y) * sw + sx) * bpp, row);
            uint8_t* d = guest.ptr(dst + ((dy + y) * dw + dx) * bpp, row);
            if (s == nullptr || d == nullptr) {
                error("GE block transfer outside guest memory");
                return;
            }
            std::memmove(d, s, row);
        }
#ifdef GT_GE_HAVE_TEXTURE
        tex.invalidate(dst + dy * dw * bpp, h * dw * bpp);
#endif
        if (backend == nullptr || !frame_active || dw == 0) return;
        // Transfers into the bound render target also reach the GPU copy.
        const uint32_t fbpp = frame_format == PixelFormat::Rgba8888 ? 4u : 2u;
        const uint32_t fb_bytes = frame_stride * 272u * fbpp;
        const uint32_t first = (dst + (dy * dw + dx) * bpp) & 0x1FFFFFFFu;
        const uint32_t fb = frame_fb & 0x1FFFFFFFu;
        if (bpp != fbpp || first < fb || first >= fb + fb_bytes || frame_stride == 0) return;
        std::vector<uint8_t> rgba(static_cast<size_t>(w) * h * 4);
        for (uint32_t y = 0; y < h; ++y) {
            const uint8_t* s = guest.ptr(src + ((sy + y) * sw + sx) * bpp, row);
            uint32_t* o = reinterpret_cast<uint32_t*>(rgba.data()) + static_cast<size_t>(y) * w;
            for (uint32_t x = 0; x < w; ++x) {
                if (bpp == 4) std::memcpy(&o[x], s + x * 4, 4);
                else o[x] = rgba_from16(static_cast<uint16_t>(s[x * 2] | (s[x * 2 + 1] << 8)), frame_format);
            }
        }
        TextureLevel lvl{rgba.data(), w, h};
        TextureUpload up{&lvl, 1, 0, src};
        const TextureHandle hnd = backend->upload_texture(up);
        if (hnd == kNoTexture) return;
        const uint32_t pix = (first - fb) / fbpp;
        CopyDesc cd;
        cd.src = hnd;
        cd.width = w;
        cd.height = h;
        cd.dst_x = static_cast<int32_t>(pix % frame_stride);
        cd.dst_y = static_cast<int32_t>(pix / frame_stride);
        backend->copy(cd);
        backend->release_texture(hnd);
    }
};

GeEngine::GeEngine(const GuestView& guest) : d_(std::make_unique<Impl>(guest)) {
    d_->on_callback_ptr = &on_callback;
    d_->car_mark_ptr = &car_mark;
}
GeEngine::~GeEngine() = default;

void GeEngine::set_backend(GeBackend* backend) {
    d_->end_target();
    d_->backend = backend;
    d_->state_valid = false;
    d_->stale = 0xFF;
}

void GeEngine::set_hd_textures(HdTextures* hd) {
#ifdef GT_GE_HAVE_TEXTURE
    d_->tex.set_hd(hd);
#else
    (void)hd;
#endif
}

void GeEngine::forget_textures() {
#ifdef GT_GE_HAVE_TEXTURE
    if (d_->backend != nullptr) d_->tex.clear(*d_->backend);
    d_->state_valid = false;
    d_->stale = 0xFF;
#endif
}

void GeEngine::no_dump() {
#ifdef GT_GE_HAVE_TEXTURE
    d_->tex.no_dump();
#endif
}

void GeEngine::set_drawing(bool on) {
    d_->end_target();
    d_->drawing = on;
}

int GeEngine::enqueue(uint32_t list, uint32_t stall, int cbid, uint32_t arg, bool head) {
    Impl& d = *d_;
    list &= 0x0FFFFFFFu;
    stall &= 0x0FFFFFFFu;
    if (((list | stall) & 3u) != 0 || d.guest.ptr(list, 4) == nullptr) return kGeErrInvalidPointer;
    for (int s : d.queue)
        if (d.lists[s].start == list) return kGeErrBusy;
    int slot = -1;
    for (int i = 1; i <= kMaxLists; ++i) {
        const int s = (d.last_slot + i) % kMaxLists;
        if (d.lists[s].state == LState::None || d.lists[s].state == LState::Completed) {
            slot = s;
            break;
        }
    }
    if (slot < 0) return kGeErrOutOfMemory;
    if (head && !d.queue.empty()) {
        List& h = d.lists[d.queue.front()];
        if (h.state != LState::Paused) return kGeErrNotPaused;
        h.state = LState::Queued;
    }
    d.last_slot = slot;
    List& l = d.lists[slot];
    l = List{};
    l.start = l.pc = list;
    l.stall = stall;
    l.cbid = cbid;
    l.arg = arg;
    if (head) {
        l.state = LState::Paused;
        d.queue.push_front(slot);
    } else {
        l.state = d.queue.empty() ? LState::Running : LState::Queued;
        d.queue.push_back(slot);
    }
    return Impl::id_of(slot);
}

int GeEngine::update_stall(int id, uint32_t stall) {
    const int s = Impl::slot_of(id);
    if (s < 0 || d_->lists[s].state == LState::None) return kGeErrInvalidId;
    List& l = d_->lists[s];
    if (l.state == LState::Completed) return kGeErrAlready;
    if (l.pause_window || l.pause_pending) return 0;
    l.stall = stall & 0x0FFFFFFCu;
    return 0;
}

int GeEngine::list_sync(int id, int mode) {
    if (mode != 0 && mode != 1) return kGeErrInvalidMode;
    const int s = Impl::slot_of(id);
    if (s < 0) return kGeErrInvalidId;
    if (mode == 1) return d_->status_of(d_->lists[s]);
    d_->run();
    const LState st = d_->lists[s].state;
    if (st == LState::None || st == LState::Completed) return 0;
    return d_->status_of(d_->lists[s]);
}

int GeEngine::draw_sync(int mode) {
    Impl& d = *d_;
    if (mode != 0 && mode != 1) return kGeErrInvalidMode;
    if (mode == 0) {
        d.run();
        if (!d.queue.empty()) return d.status_of(d.lists[d.queue.front()]);
        for (List& l : d.lists)
            if (l.state == LState::Completed) l.state = LState::None;
        return 0;
    }
    if (d.queue.empty()) return 0;
    const List& h = d.lists[d.queue.front()];
    return (h.state == LState::Running && h.stall != 0 && h.pc == h.stall) ? kGeStalling : kGeDrawing;
}

int GeEngine::dequeue(int id) {
    Impl& d = *d_;
    const int s = Impl::slot_of(id);
    if (s < 0 || d.lists[s].state == LState::None) return kGeErrInvalidId;
    if (d.lists[s].started || d.lists[s].state == LState::Completed) return kGeErrBusy;
    d.queue.erase(std::remove(d.queue.begin(), d.queue.end(), s), d.queue.end());
    d.lists[s].state = LState::None;
    return 0;
}

int GeEngine::break_queue(int mode) {
    Impl& d = *d_;
    if (mode == 1) {
        for (List& l : d.lists) l.state = LState::None;
        d.queue.clear();
        return 0;
    }
    if (mode != 0) return kGeErrInvalidMode;
    if (d.queue.empty()) return kGeErrAlready;
    const int s = d.queue.front();
    List& h = d.lists[s];
    if (h.pause_window) return kGeErrBusy;
    if (h.state == LState::Paused) return kGeErrAlready;
    h.state = LState::Paused;
    return Impl::id_of(s);
}

int GeEngine::continue_queue() {
    Impl& d = *d_;
    if (d.queue.empty()) return 0;
    List& h = d.lists[d.queue.front()];
    if (h.pause_window) {
        // The paused list resumes after the FINISH/END that delivered the
        // pause signal; it completes at its next FINISH.
        h.pause_window = false;
        h.state = LState::Running;
        return 0;
    }
    if (h.state == LState::Paused) {
        h.state = LState::Running;
        return 0;
    }
    if (h.state == LState::Running) return kGeErrAlready;
    return kGeErrInvalidValue;
}

void GeEngine::run() { d_->run(); }
uint32_t GeEngine::callback_end_addr() const { return d_->cb_end_addr; }
uint32_t GeEngine::list_arg(int id) const {
    const int s = Impl::slot_of(id);
    return s < 0 ? 0 : d_->lists[s].arg;
}
void GeEngine::execute(uint32_t word) { d_->exec(word); }
void GeEngine::flush() { d_->end_target(); }
void GeEngine::next_frame() {
#ifdef GT_GE_HAVE_TEXTURE
    d_->tex.next_frame();
#endif
}
void GeEngine::save_context(uint32_t out[512]) const { gt::ge::save_context(d_->ctx, out); }
bool GeEngine::restore_context(const uint32_t in[512]) {
    d_->state_valid = false;
    d_->stale = 0xFF;
    return gt::ge::restore_context(d_->ctx, in);
}
const GeContext& GeEngine::context() const { return d_->ctx; }
const GeStats& GeEngine::stats() const { return d_->stats; }

} // namespace gt::ge
