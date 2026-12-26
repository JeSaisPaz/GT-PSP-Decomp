// hwcompare: runs every case of a gehw cases.bin through GeEngine (+ the
// softraster backend) and diffs against the PSP results (MIT, own code).
//
// usage: hwcompare <cases.bin> <hw_dir> [--case name] [--png out_dir] [--cells]
//   hw_dir holds <name>.bin from tools/hw/ge/psp (format: tools/hw/ge/gehw.py).
//   Prints one line per case: events/sync/regs agreement and colour/depth
//   pixel mismatches; --cells adds per-16x16-cell mismatch counts.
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

std::vector<uint8_t> read_file(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

struct Reader {
    const std::vector<uint8_t>& d;
    size_t o = 0;
    uint32_t u() {
        uint32_t v = 0;
        if (o + 4 <= d.size()) std::memcpy(&v, &d[o], 4);
        o += 4;
        return v;
    }
    const uint8_t* bytes(uint32_t n) {
        const uint8_t* p = o + n <= d.size() ? &d[o] : nullptr;
        o += (n + 3) & ~3u;
        return p;
    }
};

struct Chunk { uint32_t addr; std::vector<uint8_t> data; };
struct Case {
    std::string name;
    uint32_t flags, list, fb, fbstride, fbbpp, fbw, fbh, zb, zstride;
    std::vector<uint32_t> regs;
    std::vector<Chunk> chunks;
};

std::vector<Chunk> read_chunks(Reader& r) {
    std::vector<Chunk> out(r.u());
    for (Chunk& c : out) {
        c.addr = r.u();
        const uint32_t n = r.u();
        const uint8_t* p = r.bytes(n);
        if (p) c.data.assign(p, p + n);
    }
    return out;
}

struct HwResult {
    bool ok = false;
    uint32_t status = 0, id = 0;
    std::vector<std::array<uint32_t, 4>> events;
    std::vector<std::pair<uint32_t, uint32_t>> sync, regs;
    uint32_t fb_row = 0, fb_h = 0, z_row = 0;
    std::vector<uint8_t> fb, z;
};

HwResult read_hw(const std::string& path) {
    HwResult h;
    const std::vector<uint8_t> d = read_file(path);
    if (d.size() < 16) return h;
    Reader r{d};
    if (r.u() != 0x53524547u) return h;
    h.status = r.u();
    h.id = r.u();
    h.events.resize(r.u());
    for (auto& e : h.events) for (auto& v : e) v = r.u();
    h.sync.resize(r.u());
    for (auto& s : h.sync) s = {r.u(), r.u()};
    h.regs.resize(r.u());
    for (auto& s : h.regs) s = {r.u(), r.u()};
    h.fb_row = r.u(); h.fb_h = r.u(); h.z_row = r.u();
    const size_t fbn = static_cast<size_t>(h.fb_row) * h.fb_h, zn = static_cast<size_t>(h.z_row) * h.fb_h;
    if (r.o + fbn + zn > d.size()) return h;
    h.fb.assign(d.begin() + r.o, d.begin() + r.o + fbn);
    h.z.assign(d.begin() + r.o + fbn, d.begin() + r.o + fbn + zn);
    h.ok = true;
    return h;
}

uint32_t to_rgba(const uint8_t* p, uint32_t fmt) {
    if (fmt == 3) { uint32_t v; std::memcpy(&v, p, 4); return v | 0xFF000000u; }
    const uint32_t v = p[0] | (p[1] << 8);
    auto x5 = [](uint32_t c) { return (c << 3) | (c >> 2); };
    auto x6 = [](uint32_t c) { return (c << 2) | (c >> 4); };
    auto x4 = [](uint32_t c) { return (c << 4) | c; };
    uint32_t r, g, b;
    if (fmt == 0) { r = x5(v & 31); g = x6((v >> 5) & 63); b = x5((v >> 11) & 31); }
    else if (fmt == 1) { r = x5(v & 31); g = x5((v >> 5) & 31); b = x5((v >> 10) & 31); }
    else { r = x4(v & 15); g = x4((v >> 4) & 15); b = x4((v >> 8) & 15); }
    return r | (g << 8) | (b << 16) | 0xFF000000u;
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::fprintf(stderr, "usage: hwcompare <cases.bin> <hw_dir> [--case name] [--png dir] [--cells]\n");
        return 2;
    }
    std::string only, png_dir;
    bool cells = false;
    for (int i = 3; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--case" && i + 1 < argc) only = argv[++i];
        else if (a == "--png" && i + 1 < argc) png_dir = argv[++i];
        else if (a == "--cells") cells = true;
    }
    const std::vector<uint8_t> file = read_file(argv[1]);
    Reader r{file};
    if (r.u() != 0x57484547u) { std::fprintf(stderr, "bad cases.bin\n"); return 2; }
    r.u();
    const uint32_t nblocks = r.u();
    for (uint32_t i = 0; i < nblocks; ++i) { r.u(); r.u(); }
    const std::vector<Chunk> globals = read_chunks(r);
    std::vector<Case> cases(r.u());
    for (Case& c : cases) {
        const uint8_t* n = r.bytes(32);
        c.name.assign(reinterpret_cast<const char*>(n), strnlen(reinterpret_cast<const char*>(n), 32));
        c.flags = r.u(); c.list = r.u();
        c.fb = r.u(); c.fbstride = r.u(); c.fbbpp = r.u(); c.fbw = r.u(); c.fbh = r.u();
        c.zb = r.u(); c.zstride = r.u();
        c.regs.resize(r.u());
        for (auto& x : c.regs) x = r.u();
        c.chunks = read_chunks(r);
    }

    int bad = 0, compared = 0;
    for (const Case& c : cases) {
        if (!only.empty() && c.name != only) continue;
        const HwResult hw = read_hw(std::string(argv[2]) + "/" + c.name + ".bin");
        if (!hw.ok) { std::printf("%-24s no hardware result\n", c.name.c_str()); continue; }
        ++compared;
        std::vector<uint8_t> ram(64u << 20), vram(2u << 20);
        gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
        for (const auto* set : {&globals, &c.chunks})
            for (const Chunk& ch : *set)
                if (uint8_t* p = guest.ptr(ch.addr, static_cast<uint32_t>(ch.data.size())))
                    std::memcpy(p, ch.data.data(), ch.data.size());
        // Hardware VRAM keeps the previous case: cases initialise what they dump.
        GeEngine e(guest);
        SoftRaster soft(guest);
        e.set_backend(&soft);
        std::vector<std::array<uint32_t, 4>> events;
        e.on_callback = [&](int, int kind, uint32_t arg) {
            events.push_back({static_cast<uint32_t>(kind), arg, kind == kGeSignal ? 0x5157u : 0xF151u, 0});
        };
        std::vector<std::pair<uint32_t, uint32_t>> sync;
        const int id = e.enqueue(c.list, 0, 0, 0, false);
        e.run();
        if ((c.flags & 1u) && e.list_sync(id, 1) == kGePaused) {
            sync.push_back({2, static_cast<uint32_t>(e.list_sync(id, 1))});
            sync.push_back({3, static_cast<uint32_t>(e.draw_sync(1))});
            sync.push_back({4, static_cast<uint32_t>(events.size())});
            for (uint32_t reg : c.regs) sync.push_back({0x100 + reg, e.context().cmd[reg]});
            sync.push_back({5, static_cast<uint32_t>(e.continue_queue())});
            e.run();
        }
        sync.push_back({1, static_cast<uint32_t>(e.list_sync(id, 1))});
        e.flush();

        std::string notes;
        const bool ev_ok = events.size() == hw.events.size() &&
            [&] { for (size_t i = 0; i < events.size(); ++i)
                      if (events[i][0] != hw.events[i][0] || events[i][1] != hw.events[i][1]) return false;
                  return true; }();
        if (!ev_ok) notes += " events";
        bool sync_ok = sync.size() == hw.sync.size();
        for (size_t i = 0; sync_ok && i < sync.size(); ++i) {
            const auto [tag, v] = sync[i];
            const uint32_t hv = hw.sync[i].second;
            // final listsync: hardware may report the freed id as an error; both mean "done"
            if (tag == 1) sync_ok = (v == 0) == (hv == 0 || static_cast<int32_t>(hv) < 0);
            else if (tag >= 0x100) sync_ok = (v & 0xFFFFFFu) == (hv & 0xFFFFFFu);
            else sync_ok = tag == hw.sync[i].first && v == hv;
        }
        if (!sync_ok) notes += " sync";
        int reg_bad = 0;
        for (const auto& [reg, hv] : hw.regs)
            if ((e.context().cmd[reg] & 0xFFFFFFu) != (hv & 0xFFFFFFu)) {
                ++reg_bad;
                char b[64];
                std::snprintf(b, sizeof b, " reg%02X=%06x(hw %06x)", reg, e.context().cmd[reg] & 0xFFFFFFu, hv & 0xFFFFFFu);
                notes += b;
            }
        uint64_t px_bad = 0, px = 0, z_bad = 0;
        std::map<int, int> cell_bad;
        const uint32_t fmt = c.fbbpp == 4 ? 3 : (e.context().cmd[0xD2] & 3u);
        // Hardware dumps depth through the linear 0x04600000 mirror (c.zb);
        // the software renderer keeps it linear at the GE depth target.
        const uint32_t depth_addr = depthbuffer_address(e.context().cmd);
        for (uint32_t y = 0; y < hw.fb_h && hw.fb_row; ++y) {
            const uint8_t* mine = guest.ptr(c.fb + y * c.fbstride * c.fbbpp, hw.fb_row);
            const uint8_t* theirs = &hw.fb[static_cast<size_t>(y) * hw.fb_row];
            if (mine == nullptr) continue;
            for (uint32_t x = 0; x < c.fbw; ++x) {
                ++px;
                if (std::memcmp(mine + x * c.fbbpp, theirs + x * c.fbbpp, c.fbbpp) != 0) {
                    ++px_bad;
                    ++cell_bad[static_cast<int>((y / 16) * 30 + x / 16)];
                }
            }
            if (hw.z_row) {
                // Hardware dumps through the 0x04600000 linear mirror; the
                // software keep depth in the GE's swizzled physical layout.
                const bool swz = depth_addr >= 0x04000000u && depth_addr < 0x04800000u && c.zstride == 512u;
                const uint32_t py = swz ? detail::swizzle_depth_y(y) : y;
                for (uint32_t x = 0; x < c.fbw; ++x) {
                    const uint32_t px = swz ? detail::swizzle_depth_x(x) : x;
                    const uint8_t* mz = guest.ptr(depth_addr + (py * c.zstride + px) * 2, 2);
                    if (mz == nullptr) continue;
                    if (std::memcmp(mz, &hw.z[static_cast<size_t>(y) * hw.z_row + 2 * x], 2) != 0) ++z_bad;
                }
            }
        }
        const bool pass = ev_ok && sync_ok && reg_bad == 0 && px_bad == 0 && z_bad == 0 && hw.status == 0;
        if (!pass) ++bad;
        std::printf("%-24s %s hwstatus=%u events=%zu/%zu px_bad=%llu/%llu z_bad=%llu%s\n", c.name.c_str(),
                    pass ? "PASS" : "FAIL", hw.status, events.size(), hw.events.size(),
                    (unsigned long long)px_bad, (unsigned long long)px, (unsigned long long)z_bad, notes.c_str());
        if (cells && !cell_bad.empty()) {
            std::printf("  cells:");
            for (const auto& [cell, n] : cell_bad) std::printf(" %d:%d", cell, n);
            std::printf("\n");
        }
        if (!png_dir.empty() && hw.fb_row) {
            std::vector<uint32_t> a(static_cast<size_t>(c.fbw) * hw.fb_h), b(a.size());
            for (uint32_t y = 0; y < hw.fb_h; ++y)
                for (uint32_t x = 0; x < c.fbw; ++x) {
                    a[y * c.fbw + x] = to_rgba(&hw.fb[static_cast<size_t>(y) * hw.fb_row + x * c.fbbpp], fmt);
                    b[y * c.fbw + x] = to_rgba(guest.ptr(c.fb + (y * c.fbstride + x) * c.fbbpp, c.fbbpp), fmt);
                }
            write_png_rgb(png_dir + "/" + c.name + "_hw.png", a.data(), c.fbw, hw.fb_h);
            write_png_rgb(png_dir + "/" + c.name + "_soft.png", b.data(), c.fbw, hw.fb_h);
        }
    }
    std::printf("%d/%d cases pass\n", compared - bad, compared);
    return bad ? 1 : 0;
}
