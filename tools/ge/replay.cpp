// ge_replay: replays a PPSSPP GE frame dump (.ppdmp, version 5/6) through our
// GeEngine with a recording backend. MIT licensed, own code; the file format
// is the one GeEngine records.
//
// usage: ge_replay <dump.ppdmp> [--strict] [--log] [--coverage]
//        ge_replay --list <ram.bin> <load_addr> <list_addr> [flags]
//          runs a captured display list from a RAM image as a real GE list
//   --strict    exit 1 on unknown GE commands, engine errors or unknown dump
//               record types
//   --log       print every backend call
//   --coverage  print per-command execution counts
//   --softraster <out.png>  render through the Exact-mode software renderer
//               (runtime/ge/softraster) and write the last DISPLAY framebuffer
//   --threads N with --softraster: raster threads (default: all)
//   --bench N   with --softraster: replay the frame N more times (warm caches)
//               and print per-frame times, with and without the renderer
#include <zstd.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "ge/engine.hpp"
#include "softraster.hpp"

using namespace gt::ge;

namespace {

constexpr uint32_t kRamBase = 0x08000000u;
constexpr uint32_t kRamSize = 64u << 20;       // 0x08000000..0x0BFFFFFF
constexpr uint32_t kScratch = 0x0A000000u;     // above PSP user RAM: dump data
constexpr uint32_t kListArea = 0x0B800000u;    // replay display lists
constexpr uint32_t kListSize = 8u << 20;

std::vector<uint8_t> read_file(const char* path) {
    std::ifstream f(path, std::ios::binary);
    return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

uint32_t rd32(const uint8_t* p) {
    uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}

bool unzstd(const uint8_t* src, size_t n, size_t expect, std::vector<uint8_t>& out) {
    out.resize(expect);
    const size_t got = ZSTD_decompress(out.data(), expect, src, n);
    return !ZSTD_isError(got) && got == expect;
}

const char* prim_name(Primitive p) {
    static const char* names[] = {"points", "lines", "line_strip", "triangles", "tri_strip", "tri_fan", "sprites"};
    const auto i = static_cast<unsigned>(p);
    return i < 7 ? names[i] : "?";
}

// Counts and optionally logs every backend call; forwards to `inner`.
struct RecordingBackend : GeBackend {
    GeBackend* inner = nullptr;
    bool log = false;
    uint64_t begins = 0, ends = 0, states = 0, uploads = 0, releases = 0, clears = 0, copies = 0;
    uint64_t draw_calls = 0, draw_vertices = 0, textured_draws = 0;
    std::array<uint64_t, 8> by_prim{};
    std::map<uint32_t, uint64_t> targets;
    GeState state;
    TextureHandle next = 1;

    void begin_frame(uint32_t a, uint32_t s, PixelFormat f) override {
        ++begins;
        ++targets[a];
        if (log) std::printf("begin_frame fb=%08x stride=%u fmt=%u\n", a, s, static_cast<unsigned>(f));
        if (inner) inner->begin_frame(a, s, f);
    }
    void end_frame() override {
        ++ends;
        if (log) std::puts("end_frame");
        if (inner) inner->end_frame();
    }
    void set_state(const GeState& s) override {
        ++states;
        texture_enable = s.texture_enable;
        if (log) state = s;
        if (inner) inner->set_state(s);
    }
    void set_texture_level(const GeState& s) override {
        ++states;
        if (log) state = s;
        if (inner) inner->set_texture_level(s);
    }
    bool texture_enable = false;
    TextureHandle upload_texture(const TextureUpload& t) override {
        ++uploads;
        if (log)
            std::printf("upload_texture psp=%08x fmt=%u %ux%u levels=%u\n", t.psp_address, t.psp_format,
                        t.level_count ? t.levels[0].width : 0, t.level_count ? t.levels[0].height : 0,
                        t.level_count);
        return inner ? inner->upload_texture(t) : next++;
    }
    void release_texture(TextureHandle h) override {
        ++releases;
        if (inner) inner->release_texture(h);
    }
    void draw(Primitive p, const Vertex* v, uint32_t n) override {
        ++draw_calls;
        draw_vertices += n;
        ++by_prim[static_cast<unsigned>(p) & 7u];
        if (texture_enable) ++textured_draws;
        if (log)
            std::printf("draw %s n=%u tex=%u v0=(%.3f %.3f %.3f %.3f) rgba=%08x uv=(%.3f %.3f)\n", prim_name(p), n,
                        state.texture, v[0].x, v[0].y, v[0].z, v[0].w, v[0].rgba, v[0].u, v[0].v);
        if (inner) inner->draw(p, v, n);
    }
    bool wants_ge_vertices() const override {
        return force_ge_vertices || (inner && inner->wants_ge_vertices());
    }
    bool force_ge_vertices = false;
    void draw_ge(Primitive p, const GeVertex* v, uint32_t n) override {
        ++draw_calls;
        draw_vertices += n;
        ++by_prim[static_cast<unsigned>(p) & 7u];
        if (texture_enable) ++textured_draws;
        if (log) {
                std::printf("draw_ge %s n=%u tex=%u v0=(%d %d z%d w%.3f) rgba=%08x st=(%.4f %.4f) "
                            "f=%x fn=%x be=%d bl=%u/%u/%u at=%d ua=%d fog=%d ct=%d st=%d clr=%d mask=%x/%x dt=%d dw=%d dth=%d fgf=%x atf=%x atr=%x atm=%x\n",
                            prim_name(p), n, state.texture, v[0].x16,
                            v[0].y16, v[0].z, v[0].w, v[0].rgba, v[0].s_raw, v[0].t_raw, state.tex_filter_word,
                            state.tex_func, state.blend_enable, state.blend_equation, state.blend_src, state.blend_dst,
                            state.alpha_test_enable, state.tex_use_alpha, state.fog_enable, state.color_test_enable,
                            state.stencil_test_enable, state.clear_mode, state.mask_rgb, state.mask_alpha,
                            state.depth_test_enable, state.depth_write_enable, state.dither_enable,
                            state.tex_func, state.alpha_test_func, state.alpha_test_ref, state.alpha_test_mask);
            if (n == 2)
                std::printf("  v1=(%d %d z%d w%.3f) rgba=%08x st=(%.4f %.4f)\n", v[1].x16, v[1].y16, v[1].z,
                            v[1].w, v[1].rgba, v[1].s_raw, v[1].t_raw);
        }
        if (inner) inner->draw_ge(p, v, n);
    }
    void draw_ge_source(Primitive p, const GeVertexSource* source, uint32_t n) override {
        if (log || !inner) return GeBackend::draw_ge_source(p, source, n);
        ++draw_calls;
        draw_vertices += n;
        ++by_prim[static_cast<unsigned>(p) & 7u];
        if (texture_enable) ++textured_draws;
        inner->draw_ge_source(p, source, n);
    }
    void clear(const ClearDesc& c) override {
        ++clears;
        if (log)
            std::printf("clear c=%d a=%d z=%d rgba=%08x z=%.4f scissor=(%d,%d)-(%d,%d)\n", c.color, c.alpha, c.depth,
                        c.rgba, c.depth_value, state.scissor_x0, state.scissor_y0, state.scissor_x1,
                        state.scissor_y1);
        if (inner) inner->clear(c);
    }
    void copy(const CopyDesc& c) override {
        ++copies;
        if (inner) inner->copy(c);
    }
};

struct Replay {
    std::vector<uint8_t> ram = std::vector<uint8_t>(kRamSize);
    std::vector<uint8_t> vram = std::vector<uint8_t>(2u << 20);
    gt::GuestView guest{ram.data(), kRamSize, vram.data(), static_cast<uint32_t>(vram.size())};
    GeEngine engine{guest};
    std::vector<uint8_t> push;
    std::map<uint64_t, uint32_t> mapped;  // (pushbuf ptr, size) -> guest address
    uint32_t bump = kScratch;
    std::vector<uint32_t> pending;
    uint32_t last_base = 0xFFFFFFFFu;
    uint32_t tex_high[8]{}, tex_bufw[8]{};
    uint32_t srcw = 0;
    uint32_t saved_clut_lo = 0, saved_clut_hi = 0;
    uint32_t cmd_shadow[0x100]{};
    uint64_t target_lo = UINT64_MAX, target_hi = 0;
    int64_t clut_target = -1;
    bool after_init = false;
    uint64_t lists = 0, list_failures = 0, finishes = 0, data_errors = 0;
    std::array<uint64_t, 32> record_types{};
    uint64_t unknown_records = 0;
    struct Display { uint32_t addr, stride, format; };
    std::vector<Display> displays;

    uint32_t map(uint32_t ptr, uint32_t sz) {
        const uint64_t key = (static_cast<uint64_t>(ptr) << 32) | sz;
        if (auto it = mapped.find(key); it != mapped.end()) return it->second;
        const uint32_t addr = bump;
        bump = (bump + sz + 15u) & ~15u;
        if (uint8_t* p = guest.ptr(addr, sz)) std::memcpy(p, push.data() + ptr, sz);
        else ++data_errors;
        mapped.emplace(key, addr);
        return addr;
    }
    void q(uint32_t cmd, uint32_t data) { pending.push_back((cmd << 24) | (data & 0x00FFFFFFu)); }

    // Runs the queued words as a real GE list (FINISH+END, enqueue, run).
    void flush() {
        if (pending.empty()) return;
        pending.push_back(0x0F000000u);
        pending.push_back(0x0C000000u);
        if (pending.size() * 4 > kListSize) {
            ++list_failures;
            pending.clear();
            return;
        }
        std::memcpy(guest.ptr(kListArea, static_cast<uint32_t>(pending.size() * 4)), pending.data(), pending.size() * 4);
        pending.clear();
        const uint64_t before = finishes;
        const int id = engine.enqueue(kListArea, 0, 0, 0, false);
        ++lists;
        if (id < 0 || engine.draw_sync(0) != 0 || finishes != before + 1) ++list_failures;
    }

    void write_guest(uint32_t addr, const uint8_t* src, uint32_t n) {
        if (uint8_t* p = guest.ptr(addr, n)) std::memcpy(p, src, n);
        else ++data_errors;
    }

    void registers(const uint8_t* p, uint32_t sz) {
        for (uint32_t i = 0; i + 4 <= sz; i += 4) {
            const uint32_t w = rd32(p + i);
            note_target_word(w);
            const uint32_t c = w >> 24;
            if (c >= 0xA0 && c <= 0xA7) continue;  // TEXADDRn: re-pointed by TEXTUREn
            if (c >= 0xA8 && c <= 0xAF) {
                const uint32_t n = c - 0xA8;
                tex_bufw[n] = w & 0xFFFFu;
                q(c, tex_high[n] | tex_bufw[n]);
                continue;
            }
            if (c == 0xB3) srcw = w & 0x00FFFFFFu;
            pending.push_back(w);
        }
    }

    void add_target(uint32_t addr, uint32_t stride, uint32_t bytes) {
        uint32_t lo = addr & 0x1FFFFFFFu;
        if (lo < 0x04000000u) lo |= 0x04000000u;
        const uint64_t hi = static_cast<uint64_t>(lo) + static_cast<uint64_t>(stride) * 272u * bytes;
        if (target_lo == UINT64_MAX) {
            target_lo = lo;
            target_hi = hi;
        } else {
            target_lo = std::min<uint64_t>(target_lo, lo);
            target_hi = std::max<uint64_t>(target_hi, hi);
        }
    }

    void refresh_targets() {
        uint32_t stride = cmd_shadow[0x9D] & 0x7FCu;
        if (!stride) stride = 512u;
        const uint32_t bytes = (cmd_shadow[0xD2] & 3u) == 3u ? 4u : 2u;
        add_target(0x04000000u | (cmd_shadow[0x9C] & 0x001FFFF0u), stride, bytes);
        uint32_t zstride = cmd_shadow[0x9F] & 0x7FCu;
        if (!zstride) zstride = stride;
        add_target(0x04000000u | (cmd_shadow[0x9E] & 0x001FFFF0u), zstride, 2u);
    }

    void note_target_word(uint32_t w) {
        const uint32_t op = w >> 24;
        if (op == 0x9C || op == 0x9D || op == 0x9E || op == 0x9F || op == 0xD2) {
            cmd_shadow[op] = w;
            refresh_targets();
        }
    }

    void init(const uint8_t* p, uint32_t sz) {
        if (sz < 512 * 4) { ++data_errors; return; }
        uint32_t ctx[512];
        std::memcpy(ctx, p, sizeof(ctx));
        if (!engine.restore_context(ctx)) ++data_errors;
        const CommandWords& cmd = engine.context().cmd;
        for (uint32_t op : {0x9Cu, 0x9Du, 0x9Eu, 0x9Fu, 0xD2u}) cmd_shadow[op] = cmd[op];
        refresh_targets();
        for (uint32_t n = 0; n < 8; ++n) {
            tex_high[n] = cmd[0xA8 + n] & 0x000F0000u;
            tex_bufw[n] = cmd[0xA8 + n] & 0xFFFFu;
        }
        srcw = cmd[0xB3] & 0x00FFFFFFu;
        saved_clut_lo = cmd[0xB0] & 0x00FFFFFFu;
        saved_clut_hi = cmd[0xB1] & 0x00FFFFFFu;
        last_base = cmd[0x10] & 0x00FFFFFFu;
        after_init = true;
    }

    void record(uint8_t type, uint32_t ptr, uint32_t sz) {
        const uint8_t* p = push.data() + ptr;
        ++record_types[type < 32 ? type : 31];
        const bool was_after_init = after_init;
        after_init = false;
        switch (type) {
        case 0: init(p, sz); break;
        case 1: registers(p, sz); break;
        case 2: case 3: {
            const uint32_t a = map(ptr, sz);
            const uint32_t base = (a >> 8) & 0x000F0000u;
            if (base != last_base) {
                q(0x10, base);
                last_base = base;
            }
            q(type == 2 ? 0x01 : 0x02, a);
            break;
        }
        case 4:  // CLUT
            if (clut_target >= 0) {
                flush();
                write_guest(static_cast<uint32_t>(clut_target), p, sz);
                clut_target = -1;
            } else {
                const uint32_t a = map(ptr, sz);
                q(0xB1, (a >> 8) & 0x000F0000u);
                q(0xB0, a);
                if (was_after_init) {
                    q(0xC4, (sz / 32) & 0x3Fu);
                    q(0xB1, saved_clut_hi);
                    q(0xB0, saved_clut_lo);
                }
            }
            break;
        case 5: {  // TRANSFERSRC
            const uint32_t a = map(ptr, sz);
            srcw = (srcw & 0xFF00FFFFu) | ((a >> 8) & 0x00FF0000u);
            q(0xB3, srcw);
            q(0xB2, a);
            break;
        }
        case 6: {  // MEMSET {dest, value, size}
            if (sz < 12) { ++data_errors; break; }
            flush();
            const uint32_t dst = rd32(p), n = rd32(p + 8);
            if (uint8_t* d = guest.ptr(dst, n)) std::memset(d, static_cast<int>(rd32(p + 4) & 0xFF), n);
            else ++data_errors;
            break;
        }
        case 7: memcpy_dest = sz >= 4 ? rd32(p) : 0; break;
        case 8: flush(); write_guest(memcpy_dest, p, sz); break;
        case 9:  // DISPLAY
            flush();
            engine.flush();
            if (sz >= 12) displays.push_back({rd32(p), rd32(p + 4), rd32(p + 8)});
            break;
        case 10: clut_target = sz >= 4 ? rd32(p) : -1; break;   // CLUTADDR {addr, flags}
        case 11: break;                                          // EDRAMTRANS: no translation modelled
        default:
            if (type >= 0x10 && type <= 0x17) {  // TEXTUREn
                const uint32_t n = type - 0x10, a = map(ptr, sz);
                tex_high[n] = (a >> 8) & 0x000F0000u;
                q(0xA8 + n, tex_high[n] | tex_bufw[n]);
                q(0xA0 + n, a);
            } else if (type >= 0x18 && type <= 0x1F) {  // FRAMEBUFn {addr, bufw, flags, pad} + bytes
                if (sz < 16) { ++data_errors; break; }
                const uint32_t n = type - 0x18, addr = rd32(p), flags = rd32(p + 8);
                if (!(flags & 2u)) {
                    const uint32_t nbytes = sz - 16;
                    uint32_t alo = addr & 0x1FFFFFFFu;
                    if (alo < 0x04000000u) alo |= 0x04000000u;
                    const uint64_t ahi = static_cast<uint64_t>(alo) + nbytes;
                    const bool overlaps_target = target_lo != UINT64_MAX && ahi > target_lo && alo < target_hi;
                    const uint8_t* cur = nbytes ? guest.ptr(addr, nbytes) : nullptr;
                    if (nbytes == 0 || (!overlaps_target && cur != nullptr &&
                                        std::memcmp(cur, p + 16, nbytes) == 0)) {
                        // Byte-identical snapshot outside every render/depth target:
                        // draws cannot modify it, so no ordering point is needed.
                    } else {
                        flush();
                        write_guest(addr, p + 16, nbytes);
                    }
                }
                tex_high[n] = (addr >> 8) & 0x000F0000u;
                tex_bufw[n] = rd32(p + 4) & 0xFFFFu;
                q(0xA8 + n, tex_high[n] | tex_bufw[n]);
                q(0xA0 + n, addr);
            } else {
                ++unknown_records;
            }
            break;
        }
    }
    uint32_t memcpy_dest = 0;
};

} // namespace

int run_list(int argc, char** argv, bool strict, bool log, bool coverage);
int report(Replay& r, RecordingBackend& rec, bool strict, bool coverage);

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: ge_replay <dump.ppdmp> [--strict] [--log] [--coverage]\n"
                             "       ge_replay --list <ram.bin> <load_addr> <list_addr> [flags]\n");
        return 2;
    }
    bool strict = false, log = false, coverage = false;
    std::string soft_out;
    int bench = 0, threads = 0;
    for (int i = 2; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--softraster" && i + 1 < argc) soft_out = argv[++i];
        else if (a == "--bench" && i + 1 < argc) bench = std::atoi(argv[++i]);
        else if (a == "--threads" && i + 1 < argc) threads = std::atoi(argv[++i]);
        else if (a == "--strict") strict = true;
        else if (a == "--log") log = true;
        else if (a == "--coverage") coverage = true;
    }
    if (std::string(argv[1]) == "--list") return run_list(argc, argv, strict, log, coverage);
    const std::vector<uint8_t> file = read_file(argv[1]);
    if (file.size() < 36 || std::memcmp(file.data(), "PPSSPPGE", 8) != 0) {
        std::fprintf(stderr, "ge_replay: %s is not a PPSSPP GE dump\n", argv[1]);
        return 2;
    }
    const uint32_t version = rd32(&file[8]);
    if (version < 5) {
        std::fprintf(stderr, "ge_replay: dump version %u uses snappy; only zstd (5+) is supported\n", version);
        return 2;
    }
    char game[10] = {};
    std::memcpy(game, &file[12], 9);
    size_t off = 24;
    const uint32_t count = rd32(&file[off]), push_size = rd32(&file[off + 4]);
    off += 8;
    std::vector<uint8_t> cmds;
    auto replay = std::make_unique<Replay>();
    const uint32_t c1 = rd32(&file[off]);
    off += 4;
    if (off + c1 + 4 > file.size() || !unzstd(&file[off], c1, static_cast<size_t>(count) * 9, cmds)) {
        std::fprintf(stderr, "ge_replay: bad command blob\n");
        return 2;
    }
    off += c1;
    const uint32_t c2 = rd32(&file[off]);
    off += 4;
    if (off + c2 > file.size() || !unzstd(&file[off], c2, push_size, replay->push)) {
        std::fprintf(stderr, "ge_replay: bad pushbuf blob\n");
        return 2;
    }

    Replay& r = *replay;
    RecordingBackend rec;
    rec.log = log;
    std::unique_ptr<SoftRaster> soft;
    if (!soft_out.empty()) {
        soft = std::make_unique<SoftRaster>(r.guest);
        soft->set_max_threads(static_cast<uint32_t>(threads));
        rec.inner = soft.get();
    }
    r.engine.set_backend(&rec);
    r.engine.on_callback = [&r](int, int kind, uint32_t) {
        if (kind == kGeFinish) ++r.finishes;
    };
    auto run_frame = [&] {
        for (uint32_t i = 0; i < count; ++i) {
            const uint8_t* c = &cmds[static_cast<size_t>(i) * 9];
            const uint32_t sz = rd32(c + 1), ptr = rd32(c + 5);
            if (static_cast<uint64_t>(ptr) + sz > r.push.size()) {
                ++r.data_errors;
                continue;
            }
            r.record(c[0], ptr, sz);
        }
        r.flush();
        r.engine.flush();
    };
    run_frame();
    if (soft && bench > 0) {
        struct Bench { double min, median, max; int over; };
        auto time_frames = [&](GeBackend* inner) {
            rec.inner = inner;
            rec.force_ge_vertices = inner == nullptr;
            std::vector<double> ms;
            for (int k = 0; k < bench; ++k) {
                const auto t0 = std::chrono::steady_clock::now();
                run_frame();
                ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
            }
            int over = 0;
            for (double v : ms) over += v > 16.6;
            std::sort(ms.begin(), ms.end());
            rec.force_ge_vertices = false;
            return Bench{ms.front(), ms[ms.size() / 2], ms.back(), over};
        };
        const Bench with = time_frames(soft.get());
        const Bench without = time_frames(nullptr);
        rec.inner = soft.get();
        std::printf("bench: %d frames: engine+softraster min %.3f ms median %.3f ms max %.3f ms (%d >16.6 ms); "
                    "engine only min %.3f ms median %.3f ms max %.3f ms\n",
                    bench, with.min, with.median, with.max, with.over, without.min, without.median, without.max);
    }
    if (soft) {
        if (r.displays.empty()) {
            std::fprintf(stderr, "ge_replay: no DISPLAY record, nothing to write\n");
            return 1;
        }
        const auto& d = r.displays.back();
        const auto img = soft->read_framebuffer(d.addr, d.stride, static_cast<PixelFormat>(d.format & 3u));
        if (!write_png_rgb(soft_out, img.data(), 480, 272)) {
            std::fprintf(stderr, "ge_replay: cannot write %s\n", soft_out.c_str());
            return 1;
        }
        const auto& s = soft->stats();
        std::printf("softraster: %s from fb %08x/%u/fmt%u: draws %llu triangles %llu pixels %llu clears %llu\n",
                    soft_out.c_str(), d.addr, d.stride, d.format, (unsigned long long)s.draws,
                    (unsigned long long)s.triangles, (unsigned long long)s.pixels_written, (unsigned long long)s.clears);
    }

    std::printf("dump %s: version %u game %s records %u pushbuf %u\n", argv[1], version, game, count, push_size);
    return report(r, rec, strict, coverage);
}

int run_list(int argc, char** argv, bool strict, bool log, bool coverage) {
    if (argc < 5) return 2;
    const std::vector<uint8_t> image = read_file(argv[2]);
    const uint32_t load = static_cast<uint32_t>(std::stoul(argv[3], nullptr, 0));
    const uint32_t list = static_cast<uint32_t>(std::stoul(argv[4], nullptr, 0));
    auto replay = std::make_unique<Replay>();
    Replay& r = *replay;
    r.write_guest(load, image.data(), static_cast<uint32_t>(image.size()));
    RecordingBackend rec;
    rec.log = log;
    r.engine.set_backend(&rec);
    r.engine.on_callback = [&r](int, int kind, uint32_t) {
        if (kind == kGeFinish) ++r.finishes;
    };
    const int id = r.engine.enqueue(list, 0, 0, 0, false);
    ++r.lists;
    if (id < 0 || r.engine.draw_sync(0) != 0 || r.finishes != 1) ++r.list_failures;
    r.engine.flush();
    std::printf("list %08x from %s (%zu bytes at %08x)\n", list, argv[2], image.size(), load);
    return report(r, rec, strict, coverage);
}

int report(Replay& r, RecordingBackend& rec, bool strict, bool coverage) {
    const GeStats& s = r.engine.stats();
    std::printf("records:");
    for (uint32_t t = 0; t < 32; ++t)
        if (r.record_types[t]) std::printf(" %u:%llu", t, static_cast<unsigned long long>(r.record_types[t]));
    std::printf("\nlists %llu (failed %llu) finishes %llu\n", static_cast<unsigned long long>(r.lists),
                static_cast<unsigned long long>(r.list_failures), static_cast<unsigned long long>(r.finishes));
    std::printf("engine: commands %llu prims %llu vertices %llu draws %llu clears %llu transfers %llu clut_loads %llu "
                "bbox %llu immediate %llu patches %llu errors %llu\n",
                (unsigned long long)s.commands, (unsigned long long)s.prims, (unsigned long long)s.vertices,
                (unsigned long long)s.draws, (unsigned long long)s.clears, (unsigned long long)s.transfers,
                (unsigned long long)s.clut_loads, (unsigned long long)s.bbox_tests, (unsigned long long)s.immediate,
                (unsigned long long)s.patches, (unsigned long long)s.errors);
    if (s.errors) std::printf("last error: %s\n", s.last_error.c_str());
    std::printf("backend: begin %llu end %llu set_state %llu uploads %llu releases %llu draws %llu (textured %llu) "
                "vertices %llu clears %llu copies %llu\n",
                (unsigned long long)rec.begins, (unsigned long long)rec.ends, (unsigned long long)rec.states,
                (unsigned long long)rec.uploads, (unsigned long long)rec.releases,
                (unsigned long long)rec.draw_calls, (unsigned long long)rec.textured_draws,
                (unsigned long long)rec.draw_vertices, (unsigned long long)rec.clears,
                (unsigned long long)rec.copies);
    std::printf("draws by primitive:");
    for (unsigned p = 0; p < 7; ++p)
        if (rec.by_prim[p]) std::printf(" %s:%llu", prim_name(static_cast<Primitive>(p)), (unsigned long long)rec.by_prim[p]);
    std::printf("\nrender targets:");
    for (const auto& [a, n] : rec.targets) std::printf(" %08x:%llu", a, (unsigned long long)n);
    std::printf("\ndisplay:");
    for (const auto& d : r.displays) std::printf(" %08x/%u/fmt%u", d.addr, d.stride, d.format);
    uint32_t unknown = 0;
    std::printf("\nunknown GE commands:");
    for (uint32_t c = 0; c < 256; ++c)
        if (s.unknown[c]) std::printf(" %02X:%u", c, s.unknown[c]), ++unknown;
    std::printf(unknown ? "\n" : " none\n");
    if (r.unknown_records || r.data_errors)
        std::printf("unknown dump records %llu, data errors %llu\n", (unsigned long long)r.unknown_records,
                    (unsigned long long)r.data_errors);
    if (coverage) {
        std::printf("coverage:");
        for (uint32_t c = 0; c < 256; ++c)
            if (s.seen[c]) std::printf(" %02X:%u", c, s.seen[c]);
        std::printf("\n");
    }
    const bool bad = unknown || s.errors || r.unknown_records || r.data_errors || r.list_failures;
    return strict && bad ? 1 : 0;
}
