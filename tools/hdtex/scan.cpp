// scan VOLDIR OUT: every palette, and every texture without one, of the disc's unpacked volume (TXS3), to
// OUT/records.bin; OUT/keys.tsv has, for each texture without a palette and in the same order, the key our renderer
// gives it. Own code.
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <unordered_set>
#include <vector>

#include "ge/hdtex.hpp"
#include "ge/texture.hpp"

namespace fs = std::filesystem;
using namespace gt::ge;

static uint32_t le32(const uint8_t* p) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t{p[3]} << 24; }
static uint16_t le16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }

// ---- TXS3 parsing (layout as host/txs3.hpp, MIT amt911 knowledge; reimplemented) ------------
struct Texture {
    uint32_t set_offset=0, pixels=0, image_bytes=0, image_width=0, image_height=0;
    uint32_t tmode=0, tpf=0, cload=0, clut=0, dim=0, buffer_width=0;
    bool has_palette=false; uint32_t palette=0, palette_colors=0;
};
static constexpr uint32_t kInfoSize=0x98, kImageSize=0x20, kPaletteSize=0x0C;

static bool inside(size_t n, uint64_t at, uint64_t len){ return at <= n && len <= n - at; }

static std::vector<Texture> read_set(std::span<const uint8_t> f, uint32_t at) {
    if (!inside(f.size(), at, 0x40)) return {};
    const uint32_t own = le32(&f[at+8]);
    if (own > at) return {};
    const uint64_t origin = at - own;
    const uint32_t infos = le16(&f[at+0x14]), images = le16(&f[at+0x16]), palettes = le16(&f[at+0x26]);
    const uint64_t info_at = origin + le32(&f[at+0x18]);
    const uint64_t image_at = origin + le32(&f[at+0x1C]);
    const uint64_t palette_at = origin + le32(&f[at+0x2C]);
    if (!infos || !inside(f.size(), info_at, uint64_t{infos}*kInfoSize) ||
        !inside(f.size(), image_at, uint64_t{images}*kImageSize) ||
        !inside(f.size(), palette_at, uint64_t{palettes}*kPaletteSize)) return {};
    struct Img { uint32_t pixels, bytes, w, h; };
    std::vector<Img> ilist;
    for (uint32_t i=0;i<images;i++) {
        const uint64_t p = image_at + uint64_t{i}*kImageSize;
        const uint64_t pix = origin + le32(&f[p]);
        uint32_t bytes = le32(&f[p+4]);
        if (!inside(f.size(), pix, bytes)) return {};
        ilist.push_back({(uint32_t)pix, bytes, uint16_t(le16(&f[p+12])), uint16_t(le16(&f[p+14]))});
    }
    struct Pal { uint32_t offset, colors; };
    std::vector<Pal> plist;
    for (uint32_t i=0;i<palettes;i++) {
        const uint64_t p = palette_at + uint64_t{i}*kPaletteSize;
        const uint64_t off = origin + le32(&f[p+4]);
        if (off > f.size()) return {};
        plist.push_back({(uint32_t)off, uint16_t(le16(&f[p+2]))});
    }
    std::vector<Texture> out;
    for (uint32_t i=0;i<infos;i++) {
        const uint64_t p = info_at + uint64_t{i}*kInfoSize;
        Texture t; t.set_offset=at;
        for (uint32_t w=6; w<=16; ++w) {
            uint32_t command = le32(&f[p+4*w]), data = command & 0x00FFFFFFu;
            switch (command >> 24) { case 0xC2: t.tmode=data; break; case 0xC3: t.tpf=data; break; case 0xC4: t.cload=data; break; case 0xC5: t.clut=data; break; default: break; }
        }
        uint32_t level0 = le32(&f[p+4*19]);
        t.buffer_width = level0 & 0xFFFFu;
        t.dim = (((level0 >> 24) & 0xFu) << 8) | ((level0 >> 16) & 0xFu);
        int16_t palette = int16_t(le16(&f[p+0x8A]));
        uint16_t image = le16(&f[p+0x8E]);
        if (image >= ilist.size()) continue;
        t.pixels = ilist[image].pixels; t.image_bytes = ilist[image].bytes;
        t.image_width = ilist[image].w; t.image_height = ilist[image].h;
        uint32_t format = t.tpf & 0xFu;
        if (format >= 4 && format <= 7) {
            if (palette < 0 || size_t(palette) >= plist.size()) continue;
            t.has_palette = true; t.palette = plist[size_t(palette)].offset; t.palette_colors = plist[size_t(palette)].colors;
        }
        out.push_back(t);
    }
    return out;
}

static std::vector<Texture> find_textures(std::span<const uint8_t> file) {
    std::vector<Texture> all;
    for (size_t at=0; at + 0x40 <= file.size(); at += 4) {
        if (le32(&file[at]) != 0x54585333u) continue;
        auto set = read_set(file, (uint32_t)at);
        all.insert(all.end(), set.begin(), set.end());
    }
    return all;
}

static bool is_pack(std::span<const uint8_t> f) { return f.size() >= 0x50 && std::memcmp(f.data(), "PACL", 4) == 0; }
static std::vector<std::vector<uint8_t>> pack_objects(std::span<const uint8_t> f) {
    std::vector<std::vector<uint8_t>> objs;
    if (!is_pack(f)) return objs;
    const uint32_t count = le32(&f[0x3C]);
    if (!count || !inside(f.size(), 0x40, uint64_t{count}*0x10)) return {};
    struct Sec { uint32_t off, size; };
    std::vector<Sec> secs;
    for (uint32_t i=0;i<count;i++) {
        Sec s{le32(&f[0x40+0x10*i+8]), le32(&f[0x40+0x10*i+12])};
        if (!inside(f.size(), s.off, s.size)) return {};
        secs.push_back(s);
    }
    const uint64_t base = secs[0].off, end = base + secs[0].size;
    std::vector<uint64_t> starts; uint64_t first = end;
    for (uint64_t at=base; at+4 <= first && at+4 <= end; at+=4) {
        uint32_t entry = le32(&f[at]); if (!entry) continue;
        if (base + entry >= end) return {};
        starts.push_back(base + entry); first = std::min(first, base + entry);
    }
    std::sort(starts.begin(), starts.end()); starts.erase(std::unique(starts.begin(), starts.end()), starts.end());
    size_t next_sec = 1;
    for (size_t i=0;i<starts.size();i++) {
        uint64_t at = starts[i], room = (i+1<starts.size()? starts[i+1]:end) - at;
        if (room < 8 || (std::memcmp(&f[at],"3LDM",4) && std::memcmp(&f[at],"3SXT",4))) continue;
        uint32_t size = le32(&f[at+4]);
        std::vector<uint8_t> obj(f.begin()+(ptrdiff_t)at, f.begin()+(ptrdiff_t)(at+room));
        if (size > room) {
            while (next_sec < secs.size() && secs[next_sec].size != size - room) next_sec++;
            if (next_sec == secs.size()) continue;
            Sec tail = secs[next_sec++];
            obj.insert(obj.end(), f.begin()+tail.off, f.begin()+tail.off+tail.size);
        }
        objs.push_back(std::move(obj));
    }
    return objs;
}

// The renderer's key of a record without a palette (level 0, decoded).
static std::string key_of(const std::string& r) {
    uint32_t head[9];
    std::memcpy(head, r.data(), sizeof head);
    const uint32_t w = 1u << head[4], h = 1u << head[5];
    std::vector<uint32_t> px(size_t{w} * h);
    const auto* data = reinterpret_cast<const uint8_t*>(r.data()) + sizeof head;
    if (!decode_texture_level(static_cast<TexFormat>(head[0]), head[1] != 0, data, w, h, head[6], nullptr, px.data())) return "-";
    return texture_key(px.data(), w, h);
}

// One record of records.bin, which probe.py draws in PPSSPP: nine words (texture format, swizzle, CLUT format word,
// CLUT blocks, log2 width, log2 height, buffer width, CLUT bytes, data bytes), then the CLUT and the data. A texture
// with a palette is recorded as its palette alone (no data): the pack names it by the palette.
static std::string record(std::span<const uint8_t> obj, const Texture& t) {
    const uint32_t tpf = t.tpf & 0xF;
    if (tpf > 10) return {};
    const auto format = static_cast<TexFormat>(tpf);
    const uint32_t wlog = std::min(t.dim & 0xF, 9u), hlog = std::min((t.dim >> 8) & 0xF, 9u);
    const auto copy = [&](std::string& out, size_t from, size_t n) {  // bytes past the object's end are zero
        const size_t at = out.size();
        out.resize(at + n, 0);
        if (from < obj.size()) std::memcpy(&out[at], obj.data() + from, std::min(n, obj.size() - from));
    };
    uint32_t head[9] = {tpf, t.tmode & 1u, 0, 0, wlog, hlog, t.buffer_width & 0x7FFu, 0, 0};
    std::string body;
    if (format >= TexFormat::Clut4 && format <= TexFormat::Clut32) {
        if (!t.has_palette) return {};
        uint32_t bytes = std::min<uint32_t>((t.cload & 0x3Fu) * 32u, 1024u);
        if (!bytes) bytes = std::min<uint32_t>(t.palette_colors * ((t.clut & 3u) == 3u ? 4u : 2u) + 31u, 1024u) & ~31u;
        head[1] = head[4] = head[5] = head[6] = 0;
        head[2] = t.clut;
        head[3] = bytes / 32u;
        head[7] = bytes;
        copy(body, t.palette, bytes);
    } else {
        uint32_t bufw = head[6];
        if (format < TexFormat::Dxt1) {
            const uint32_t align = 128u / texel_bits(format);
            bufw = std::max(bufw & ~(align - 1u), align);
        }
        head[6] = bufw;
        head[8] = texture_level_bytes(format, bufw, 1u << hlog, head[1] != 0);
        copy(body, t.pixels, head[8]);
    }
    return std::string(reinterpret_cast<const char*>(head), sizeof head) + body;
}

int main(int argc, char** argv) {
    if (argc != 3) return std::fprintf(stderr, "usage: scan VOLDIR OUT\n"), 2;
    std::vector<fs::path> files;
    for (const auto& e : fs::recursive_directory_iterator(argv[1]))
        if (e.is_regular_file()) files.push_back(e.path());
    std::sort(files.begin(), files.end());
    fs::create_directories(argv[2]);
    std::ofstream out(fs::path(argv[2]) / "records.bin", std::ios::binary);
    std::ofstream keys(fs::path(argv[2]) / "keys.tsv");
    std::unordered_set<uint64_t> seen;  // by the record's hash
    size_t palettes = 0, direct = 0;
    for (const fs::path& path : files) {
        std::ifstream in(path, std::ios::binary);
        std::vector<uint8_t> data{std::istreambuf_iterator<char>(in), {}};
        std::vector<std::vector<uint8_t>> objects = pack_objects(data);
        if (objects.empty()) objects.push_back(std::move(data));
        for (const auto& object : objects)
            for (const Texture& t : find_textures(object)) {
                const std::string r = record(object, t);
                if (r.empty() || !seen.insert(hash_bytes(reinterpret_cast<const uint8_t*>(r.data()), r.size())).second) continue;
                if (r[28] != 0 || r[29] != 0) {  // head[7]: CLUT bytes
                    ++palettes;
                } else {
                    ++direct;
                    keys << key_of(r) << '\n';
                }
                out.write(r.data(), static_cast<std::streamsize>(r.size()));
            }
    }
    std::printf("%zu files, %zu palettes, %zu textures without one\n", files.size(), palettes, direct);
}
