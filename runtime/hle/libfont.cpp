// sceLibFont HLE (MIT, clean-room): PgfFont parser + PSP font callback protocol.
// Behavioural reference: PPSSPP sceFont HLE (behaviour documentation only).
#include "hle/hle.hpp"
#include "hle/font/font.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace gt::hle {
namespace {
using namespace gt::core;

// libfont keeps everything in memory from the game's allocator, so sizes, order and lifetime of its callbacks
// shape the game's heap. They follow LIBFONT.PRX; work/font-ref/alloc.log has the same sizes from a real PSP.
constexpr std::uint32_t kLibSize = 76, kSlotSize = 76, kFontDataSize = 560, kListEntrySize = 168;
constexpr std::uint32_t kMaxSlots = 9;

// One opened file, shared by every handle to the same font and mode.
struct FontData {
    std::uint32_t refs = 0;
    int internal = 0;
    std::uint32_t mode = 0;
    std::vector<std::uint32_t> tables; // in allocation order
};

struct FontSlot {
    bool open = false;
    int data = 0;
    std::uint32_t glyph_buf[2]{}; // compressed data and bitmap of the last glyph
};

struct FontLibState {
    std::uint32_t slots_ptr = 0, data_ptr = 0, list_ptr = 0;
    std::uint32_t user_data = 0;
    std::uint32_t alloc_func = 0;
    std::uint32_t free_func = 0;
    std::uint32_t alt_code = 0x5Fu;
    std::vector<FontSlot> slots;
    std::vector<FontData> data;
};

std::unordered_map<std::uint32_t, FontLibState> g_libs;
std::unordered_map<std::uint32_t, std::pair<std::uint32_t, int>> g_fonts;
std::unique_ptr<gt::hle::font::Library> g_library;
bool g_library_tried = false;
std::filesystem::path g_font_dir; // --font-dir

} // namespace

std::filesystem::path program_dir() {
#ifdef _WIN32
    std::wstring program(32768, L'\0');
    program.resize(GetModuleFileNameW(nullptr, program.data(), static_cast<DWORD>(program.size())));
    return std::filesystem::path(program).parent_path();
#else
    std::error_code error;
    return std::filesystem::read_symlink("/proc/self/exe", error).parent_path();
#endif
}

namespace {

// --font-dir or GT_FONT_DIR; else fonts/ beside the program (a release); else the owner's dump of the PSP's
// fonts (local only, what the recorded frame checks were made with); else ours, in the repository.
std::filesystem::path font_dir() {
    if (!g_font_dir.empty()) return g_font_dir;
    if (const char *env = std::getenv("GT_FONT_DIR"); env && *env) return env;
    for (const std::filesystem::path &dir : {program_dir() / "fonts", std::filesystem::path("work/psp-fonts")})
        if (std::filesystem::exists(dir)) return dir;
    return "runtime/fonts";
}

gt::hle::font::Library *library() {
    if (!g_library_tried) {
        g_library_tried = true;
        const std::filesystem::path dir = font_dir();
        std::string err;
        g_library = gt::hle::font::Library::load(dir, &err);
        if (!g_library) log_line("[font] library load failed dir=" + dir.string() + " err=" + err);
        else log_line("[font] library loaded dir=" + dir.string() + " count=" + std::to_string(g_library->count()));
    }
    return g_library.get();
}

bool valid_ptr(Runtime &rt, std::uint32_t p, std::uint32_t size) {
    return p != 0u && rt.memory().contains(p, size);
}
bool valid_code(Runtime &rt, std::uint32_t p, std::uint32_t size = 4u) {
    return p >= 0x08000000u && p < 0x0A000000u && rt.memory().contains(p, size);
}
void write_error(Runtime &rt, std::uint32_t errp, std::uint32_t code) {
    if (valid_ptr(rt, errp, 4u)) rt.memory().store32(errp, code);
}

HleDeferredOp make_op(std::uint32_t func, std::uint32_t a0, std::uint32_t a1) {
    HleDeferredOp op{};
    op.func = func;
    op.nargs = 2;
    op.args[0] = a0;
    op.args[1] = a1;
    return op;
}

void push_free(std::vector<HleDeferredOp> &ops, const FontLibState &st, std::uint32_t ptr) {
    if (ptr != 0u) ops.push_back(make_op(st.free_func, st.user_data, ptr));
}

// Closes one slot and queues its frees: the font's tables with the last handle, then the glyph buffers.
void close_slot(FontLibState &st, FontSlot &slot, std::vector<HleDeferredOp> &ops) {
    FontData &d = st.data[static_cast<std::size_t>(slot.data)];
    if (--d.refs == 0u) {
        if (d.tables.size() == 1u) push_free(ops, st, d.tables[0]);
        else for (const int i : {8, 7, 5, 6, 4, 0, 1, 2, 3}) push_free(ops, st, d.tables[static_cast<std::size_t>(i)]);
        d.tables.clear();
    }
    for (const std::uint32_t p : slot.glyph_buf) push_free(ops, st, p);
    slot = FontSlot{};
}

// Loads glyphs one after the other: each frees the slot's two buffers and allocates its own. Returns the
// queued calls; the last two are the allocations the slot keeps. Without a glyph (a character the font lacks,
// or sceFontFlush) only the frees remain.
std::vector<HleDeferredOp> glyph_ops(const FontLibState &st, const FontSlot &slot,
                                     const std::vector<std::pair<std::uint32_t, std::uint32_t>> &sizes) {
    std::vector<HleDeferredOp> ops;
    if (sizes.empty())
        for (const std::uint32_t p : slot.glyph_buf) push_free(ops, st, p);
    for (std::size_t i = 0; i < sizes.size(); ++i) {
        const auto last = static_cast<std::int32_t>(ops.size());
        for (std::int32_t b = 0; b < 2; ++b) {
            if (i == 0) { push_free(ops, st, slot.glyph_buf[b]); continue; }
            ops.push_back(make_op(st.free_func, st.user_data, 0u));
            ops.back().arg1_from = last - 2 + b;
        }
        ops.push_back(make_op(st.alloc_func, st.user_data, sizes[i].first));
        ops.push_back(make_op(st.alloc_func, st.user_data, sizes[i].second));
    }
    return ops;
}

// Remembers the buffers a glyph load left in the slot; false when the game had no memory for them.
bool keep_glyph_buffers(std::uint32_t libh, int slot, bool loaded, const std::vector<HleDeferredOp> &ops) {
    const auto it = g_libs.find(libh);
    if (it == g_libs.end()) return false;
    auto &buf = it->second.slots[static_cast<std::size_t>(slot)].glyph_buf;
    if (!loaded) { buf[0] = buf[1] = 0u; return true; }
    buf[0] = ops[ops.size() - 2].result;
    buf[1] = ops[ops.size() - 1].result;
    return buf[0] != 0u && buf[1] != 0u;
}

int resolve_index(int count, std::uint32_t index) {
    // sceFontOpen takes the 0-based internal font list index directly (as returned by FindOptimum).
    if (count <= 0 || index >= static_cast<std::uint32_t>(count)) return -1;
    return static_cast<int>(index);
}

void register_one(psprecomp::Runtime &rt, std::uint32_t nid, const char *lib, const char *name,
                  std::function<void(Runtime &, AllegrexContext &)> fn) {
    (void)name;
    gt::core::hle_register(rt, lib, nid, std::move(fn));
}

} // namespace

std::function<void(const LetterWritten &, const std::uint8_t *)> g_letter_written;

void set_font_dir(const char *dir) { g_font_dir = dir; }
const font::Library *host_fonts() { return library(); }

std::string fonts_missing_from() {
    if (library()) return {};
    const std::u8string dir = font_dir().u8string();
    return std::string(dir.begin(), dir.end());
}

void register_libfont(psprecomp::Runtime &rt) {
    using namespace gt::core;

    // sceFontNewLib(params, error)
    gt::core::hle_register(rt, "sceLibFont", 0x67F17ED7u,
        [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t params = ctx.gpr[4];
            const std::uint32_t errp = ctx.gpr[5];
            if (!valid_ptr(rt, params, 0x2Cu)) {
                write_error(rt, errp, 0x80460003u);
                ctx.set_gpr(2, 0u);
                return;
            }
            const std::uint32_t user_data = rt.memory().load32(params + 0x00u);
            const std::uint32_t max_fonts = rt.memory().load32(params + 0x04u);
            const std::uint32_t alloc_func = gt::core::load_code_address(rt, params + 0x0Cu);
            const std::uint32_t free_func = gt::core::load_code_address(rt, params + 0x10u);
            if (!valid_code(rt, alloc_func) || !valid_code(rt, free_func)) {
                write_error(rt, errp, 0x80460003u);
                ctx.set_gpr(2, 0u);
                return;
            }
            const std::uint32_t slots = std::min(max_fonts, kMaxSlots);
            const auto *lib = library();
            const std::uint32_t nfiles = lib ? static_cast<std::uint32_t>(lib->count()) : 0u;
            std::vector<HleDeferredOp> ops;
            for (const std::uint32_t size : {kLibSize, slots * kSlotSize, slots * kFontDataSize, nfiles * kListEntrySize})
                ops.push_back(make_op(alloc_func, user_data, size));
            ctx.set_gpr(2, 0u);
            schedule_hle_deferred(rt, ctx, 30000000ull, 0u, std::move(ops),
                [user_data, slots, alloc_func, free_func, errp](
                    Runtime &rt, AllegrexContext &res, std::vector<HleDeferredOp> &ops) {
                    // shortcut: no frees after a partial failure, the game does not survive it anyway
                    if (std::any_of(ops.begin(), ops.end(), [](const auto &op) { return op.result == 0u; })) {
                        write_error(rt, errp, 0x80460001u);
                        res.set_gpr(2, 0u);
                        return;
                    }
                    FontLibState st{};
                    st.slots_ptr = ops[1].result;
                    st.data_ptr = ops[2].result;
                    st.list_ptr = ops[3].result;
                    st.user_data = user_data;
                    st.alloc_func = alloc_func;
                    st.free_func = free_func;
                    st.slots.resize(slots);
                    st.data.resize(slots);
                    g_libs[ops[0].result] = std::move(st);
                    write_error(rt, errp, 0u);
                    res.set_gpr(2, ops[0].result);
                });
        });

    // sceFontDoneLib(lib)
    gt::core::hle_register(rt, "sceLibFont", 0x574B6FBCu,
        [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t lib = ctx.gpr[4];
            auto it = g_libs.find(lib);
            if (it == g_libs.end()) { ctx.set_gpr(2, 0x80460002u); return; }
            FontLibState &st = it->second;
            std::vector<HleDeferredOp> ops;
            for (std::size_t i = 0; i < st.slots.size(); ++i) {
                if (!st.slots[i].open) continue;
                g_fonts.erase(st.slots_ptr + static_cast<std::uint32_t>(i) * kSlotSize);
                close_slot(st, st.slots[i], ops);
            }
            for (const std::uint32_t p : {st.list_ptr, st.slots_ptr, st.data_ptr, lib}) push_free(ops, st, p);
            g_libs.erase(it);
            ctx.set_gpr(2, 0u);
            schedule_hle_deferred(rt, ctx, 0ull, 0u, std::move(ops),
                [](Runtime &, AllegrexContext &, std::vector<HleDeferredOp> &) {});
        });

    // sceFontOpen(lib, index, mode, error)
    gt::core::hle_register(rt, "sceLibFont", 0xA834319Du,
        [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t libh = ctx.gpr[4];
            const std::uint32_t index = ctx.gpr[5];
            const std::uint32_t mode = ctx.gpr[6];
            const std::uint32_t errp = ctx.gpr[7];
            auto it = g_libs.find(libh);
            if (it == g_libs.end()) { write_error(rt, errp, 0x80460002u); ctx.set_gpr(2, 0u); return; }
            FontLibState &st = it->second;
            int slot = -1;
            for (int i = 0; i < static_cast<int>(st.slots.size()); ++i)
                if (!st.slots[i].open) { slot = i; break; }
            if (slot < 0) { write_error(rt, errp, 0x80460009u); ctx.set_gpr(2, 0u); return; }
            auto *lib = library();
            const int internal = resolve_index(lib ? lib->count() : 0, index);
            if (internal < 0 || lib == nullptr) {
                write_error(rt, errp, 0x80460003u);
                ctx.set_gpr(2, 0u);
                return;
            }
            const std::uint32_t fh = st.slots_ptr + static_cast<std::uint32_t>(slot) * kSlotSize;
            int data = -1, unused = -1;
            for (int i = 0; i < static_cast<int>(st.data.size()); ++i) {
                const FontData &d = st.data[i];
                if (d.refs == 0u) { if (unused < 0) unused = i; }
                else if (d.internal == internal && d.mode == mode) { data = i; break; }
            }
            if (data >= 0) { // already open: shares the tables
                ++st.data[data].refs;
                st.slots[slot].open = true;
                st.slots[slot].data = data;
                g_fonts[fh] = {libh, slot};
                write_error(rt, errp, 0u);
                ctx.set_gpr(2, fh);
                return;
            }
            const std::vector<std::uint32_t> sizes =
                mode == 0u ? lib->font(internal).open_table_sizes()
                           : std::vector<std::uint32_t>{12u + lib->entry(internal).file_size};
            std::vector<HleDeferredOp> ops;
            for (const std::uint32_t size : sizes) ops.push_back(make_op(st.alloc_func, st.user_data, size));
            schedule_hle_deferred(rt, ctx, 10000000ull, 0u, std::move(ops),
                [libh, slot, internal, mode, errp, fh, unused](
                    Runtime &rt, AllegrexContext &res, std::vector<HleDeferredOp> &ops) {
                    auto lit = g_libs.find(libh);
                    if (lit == g_libs.end()) { res.set_gpr(2, 0u); return; }
                    // shortcut: no frees after a partial failure, the game does not survive it anyway
                    if (std::any_of(ops.begin(), ops.end(), [](const auto &op) { return op.result == 0u; })) {
                        write_error(rt, errp, 0x80460001u);
                        res.set_gpr(2, 0u);
                        return;
                    }
                    FontData &d = lit->second.data[unused];
                    d = FontData{1u, internal, mode, {}};
                    for (const HleDeferredOp &op : ops) d.tables.push_back(op.result);
                    lit->second.slots[slot].open = true;
                    lit->second.slots[slot].data = unused;
                    g_fonts[fh] = {libh, slot};
                    write_error(rt, errp, 0u);
                    res.set_gpr(2, fh);
                });
        });

    // sceFontClose(font)
    gt::core::hle_register(rt, "sceLibFont", 0x3AEA8CB6u,
        [](Runtime &rt, AllegrexContext &ctx) {
            const auto fit = g_fonts.find(ctx.gpr[4]);
            if (fit == g_fonts.end()) { ctx.set_gpr(2, 0x80460005u); return; }
            const auto [libh, slot] = fit->second;
            g_fonts.erase(fit);
            FontLibState &st = g_libs.at(libh);
            std::vector<HleDeferredOp> ops;
            close_slot(st, st.slots[slot], ops);
            schedule_hle_deferred(rt, ctx, 0ull, 0u, std::move(ops),
                [](Runtime &, AllegrexContext &, std::vector<HleDeferredOp> &) {});
        });

    // sceFontFlush(font): forgets the loaded glyph
    gt::core::hle_register(rt, "sceLibFont", 0x02D7F94Bu,
        [](Runtime &rt, AllegrexContext &ctx) {
            const auto fit = g_fonts.find(ctx.gpr[4]);
            if (fit == g_fonts.end()) { ctx.set_gpr(2, 0x80460003u); return; }
            const auto [libh, slot] = fit->second;
            const FontLibState &st = g_libs.at(libh);
            schedule_hle_deferred(rt, ctx, 0ull, 0u, glyph_ops(st, st.slots[slot], {}),
                [libh, slot](Runtime &, AllegrexContext &, std::vector<HleDeferredOp> &ops) {
                    (void)keep_glyph_buffers(libh, slot, false, ops);
                });
        });

    // sceFontFindOptimumFont(lib, style, error)
    gt::core::hle_register(rt, "sceLibFont", 0x099EF33Cu,
        [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t libh = ctx.gpr[4];
            const std::uint32_t stylep = ctx.gpr[5];
            const std::uint32_t errp = ctx.gpr[6];
            auto it = g_libs.find(libh);
            auto *lib = library();
            if (it == g_libs.end() || !lib) { write_error(rt, errp, 0x80460002u); ctx.set_gpr(2, 0u); return; }
            gt::hle::font::Style style{};
            if (valid_ptr(rt, stylep, sizeof(style)))
                rt.memory().copy_out(stylep, std::span(reinterpret_cast<std::uint8_t *>(&style), sizeof(style)));
            const int idx = lib->find_optimum(style);
            log_line("[font] FindOptimum -> " + std::to_string(idx));
            write_error(rt, errp, 0u);
            ctx.set_gpr(2, static_cast<std::uint32_t>(idx));
        });

    // sceFontGetFontInfo(font, info)
    gt::core::hle_register(rt, "sceLibFont", 0x0DA7535Eu,
        [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t fh = ctx.gpr[4];
            const std::uint32_t outp = ctx.gpr[5];
            auto fit = g_fonts.find(fh);
            auto *lib = library();
            if (fit == g_fonts.end() || !lib) { ctx.set_gpr(2, 0x80460005u); return; }
            auto lit = g_libs.find(fit->second.first);
            if (lit == g_libs.end()) { ctx.set_gpr(2, 0x80460002u); return; }
            const int internal = lit->second.data[lit->second.slots[fit->second.second].data].internal;
            if (internal < 0 || internal >= lib->count()) { ctx.set_gpr(2, 0x80460003u); return; }
            if (!valid_ptr(rt, outp, sizeof(gt::hle::font::FontInfo))) { ctx.set_gpr(2, 0x80460003u); return; }
            const gt::hle::font::FontInfo info = lib->font_info(internal);
            rt.memory().copy_in(outp, std::span(reinterpret_cast<const std::uint8_t *>(&info), sizeof(info)));
            ctx.set_gpr(2, 0u);
        });

    // sceFontGetCharInfo(font, code, out)
    gt::core::hle_register(rt, "sceLibFont", 0xDCC80C2Fu,
        [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t fh = ctx.gpr[4];
            const std::uint16_t code = static_cast<std::uint16_t>(ctx.gpr[5]);
            const std::uint32_t outp = ctx.gpr[6];
            auto fit = g_fonts.find(fh);
            auto *lib = library();
            if (fit == g_fonts.end() || !lib) { ctx.set_gpr(2, 0x80460005u); return; }
            auto lit = g_libs.find(fit->second.first);
            if (lit == g_libs.end()) { ctx.set_gpr(2, 0x80460002u); return; }
            const int internal = lit->second.data[lit->second.slots[fit->second.second].data].internal;
            if (internal < 0 || internal >= lib->count()) { ctx.set_gpr(2, 0x80460003u); return; }
            if (!valid_ptr(rt, outp, sizeof(gt::hle::font::CharInfo))) { ctx.set_gpr(2, 0x80460003u); return; }
            gt::hle::font::CharInfo ci{};
            const std::uint16_t alt = static_cast<std::uint16_t>(lit->second.alt_code);
            if (!lib->font(internal).get_char_info(code, alt, ci)) {
                std::memset(&ci, 0, sizeof(ci));
            }
            const auto [libh, slot] = fit->second;
            const auto sizes = lib->font(internal).glyph_buffer_sizes(code, alt, false);
            schedule_hle_deferred(rt, ctx, 0ull, 0u, glyph_ops(lit->second, lit->second.slots[slot], sizes),
                [libh, slot, outp, ci, loaded = !sizes.empty()](
                    Runtime &rt, AllegrexContext &res, std::vector<HleDeferredOp> &ops) {
                    if (!keep_glyph_buffers(libh, slot, loaded, ops)) { res.set_gpr(2, 0x80460001u); return; }
                    rt.memory().copy_in(outp, std::span(reinterpret_cast<const std::uint8_t *>(&ci), sizeof(ci)));
                    res.set_gpr(2, 0u);
                });
        });

    // sceFontSetAltCharacterCode(lib, code)
    gt::core::hle_register(rt, "sceLibFont", 0xEE232411u,
        [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_libs.find(ctx.gpr[4]);
            if (it == g_libs.end()) { ctx.set_gpr(2, 0x80460002u); return; }
            it->second.alt_code = ctx.gpr[5] & 0xFFFFu;
            ctx.set_gpr(2, 0u);
        });

    // sceFontGetCharGlyphImage_Clip(font, code, image, clipX, clipY, clipW, clipH)
    // and non-clip variant share the rendering path.
    auto glyph_fn = [](Runtime &rt, AllegrexContext &ctx, bool clipped) {
        const std::uint32_t fh = ctx.gpr[4];
        const std::uint16_t code = static_cast<std::uint16_t>(ctx.gpr[5]);
        const std::uint32_t imagep = ctx.gpr[6];
        const std::int32_t clip_x = static_cast<std::int32_t>(ctx.gpr[7]);
        auto fit = g_fonts.find(fh);
        auto *lib = library();
        if (fit == g_fonts.end() || !lib) { ctx.set_gpr(2, 0x80460005u); return; }
        const auto [libh, slot] = fit->second;
        auto lit = g_libs.find(libh);
        if (lit == g_libs.end()) { ctx.set_gpr(2, 0x80460002u); return; }
        const int internal = lit->second.data[lit->second.slots[slot].data].internal;
        if (internal < 0 || internal >= lib->count()) { ctx.set_gpr(2, 0x80460003u); return; }
        const std::uint16_t alt = static_cast<std::uint16_t>(lit->second.alt_code);
        std::int32_t clip_y = 0, clip_w = 0, clip_h = 0;
        if (clipped) {
            // PSP import ABI: args 5+ are passed in t0-t3 (gpr[8..11]).
            clip_y = static_cast<std::int32_t>(ctx.gpr[8]);
            clip_w = static_cast<std::int32_t>(ctx.gpr[9]);
            clip_h = static_cast<std::int32_t>(ctx.gpr[10]);
        }
        const auto sizes = lib->font(internal).glyph_buffer_sizes(code, alt, true);
        ctx.set_gpr(2, 0u);
        schedule_hle_deferred(rt, ctx, 0ull, 0u, glyph_ops(lit->second, lit->second.slots[slot], sizes),
            [libh, slot, internal, code, alt, imagep, clipped, clip_x, clip_y, clip_w, clip_h, loaded = !sizes.empty()](
                Runtime &rt, AllegrexContext &res, std::vector<HleDeferredOp> &ops) {
                if (!keep_glyph_buffers(libh, slot, loaded, ops)) { res.set_gpr(2, 0x80460001u); return; }
                if (!loaded) { res.set_gpr(2, 0u); return; }
                const auto &font = library()->font(internal);
                if (valid_ptr(rt, imagep, 24u)) {
                    gt::hle::font::GlyphImage image{};
                    image.pixel_format = rt.memory().load32(imagep + 0u);
                    image.x = static_cast<std::int32_t>(rt.memory().load32(imagep + 4u));
                    image.y = static_cast<std::int32_t>(rt.memory().load32(imagep + 8u));
                    image.width = rt.memory().load16(imagep + 12u);
                    image.height = rt.memory().load16(imagep + 14u);
                    image.bytes_per_line = rt.memory().load16(imagep + 16u);
                    image.unknown = rt.memory().load16(imagep + 18u);
                    const std::uint32_t data_ptr = rt.memory().load32(imagep + 20u);
                    const std::uint64_t bytes = static_cast<std::uint64_t>(image.bytes_per_line) * image.height;
                    if (bytes > 0u && bytes <= 0x200000u && valid_ptr(rt, data_ptr, static_cast<std::uint32_t>(bytes))) {
                        std::vector<std::uint8_t> host(static_cast<std::size_t>(bytes));
                        rt.memory().copy_out(data_ptr, std::span<std::uint8_t>(host));
                        const bool alone = std::all_of(host.begin(), host.end(), [](std::uint8_t b) { return b == 0; });
                        bool ok;
                        if (clipped && clip_w > 0 && clip_h > 0)
                            ok = font.draw_glyph(code, alt, image, host.data(), host.size(),
                                                 clip_x, clip_y, clip_w, clip_h);
                        else
                            ok = font.draw_glyph(code, alt, image, host.data(), host.size());
                        if (ok) rt.memory().copy_in(data_ptr, std::span<const std::uint8_t>(host));
                        gt::hle::font::GlyphDims dims{};
                        if (g_letter_written && ok && alone && image.pixel_format == gt::hle::font::kPixelL4 &&
                            font.glyph_dims(code, alt, dims)) {
                            const std::string &file = library()->entry(internal).file_name;
                            g_letter_written({image.bytes_per_line, image.height, std::string_view(file).substr(0, file.find('.')),
                                              font.has_char(code) ? code : alt, static_cast<float>(image.x) / 64, std::floor(static_cast<float>(image.y) / 64),
                                              dims.width, dims.height}, host.data());
                        }
                    }
                }
                res.set_gpr(2, 0u);
            });
    };
    gt::core::hle_register(rt, "sceLibFont", 0xCA1E6945u,
        [glyph_fn](Runtime &rt, AllegrexContext &ctx) { glyph_fn(rt, ctx, true); });
    // Unlisted in imports.json but part of the SDK.
    gt::core::hle_register(rt, "sceLibFont", 0x6E6091A5u,
        [glyph_fn](Runtime &rt, AllegrexContext &ctx) { glyph_fn(rt, ctx, false); });

    // sceFontOpenUserFile(lib, path, mode, error)
    gt::core::hle_register(rt, "sceLibFont", 0x57FCB733u,
        [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
}
} // namespace gt::hle
