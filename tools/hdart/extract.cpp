// Extract every picture of the disc's piece_gt5m/.img, advertise/.img, projects/.gpb/.txs and font/.bin (the
// symbols inside texts) containers to PNG with the runtime's own TXS3 texture decoder (runtime/ge/texture.cpp).
// Usage: extract VOLDIR OUTDIR ROWS_TSV FILES_TSV
// ROWS_TSV: one line per picture (see header below). FILES_TSV: one line per file on the disc in
// piece_gt5m, advertise, projects and font, with its status. Own code, MIT.
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>

#include "ge/hdtex.hpp"
#include "ge/texture.hpp"

namespace fs = std::filesystem;
using namespace gt::ge;

static uint32_t le32(const uint8_t* p) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t{p[3]} << 24; }
static uint16_t le16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }
static bool inside(size_t n, uint64_t at, uint64_t len) { return at <= n && len <= n - at; }

struct ImageRec { uint64_t off = 0; uint32_t bytes = 0, w = 0, h = 0; };
struct PalRec { uint64_t off = 0; uint32_t colors = 0; };
struct Texture {
    uint32_t tmode = 0, tpf = 0, cload = 0, clut = 0;
    uint32_t buffer_width = 0, wlog = 0, hlog = 0;
    int32_t palette_index = -1, image_index = -1;
};

// A 3SXT texture set: header, images, palettes, texture infos (layout as tools/hdtex/scan.cpp).
struct Set {
    uint32_t offset = 0;
    std::vector<ImageRec> images;
    std::vector<PalRec> palettes;
    std::vector<Texture> textures;
    std::string error;
};

static bool parse_set(const std::vector<uint8_t>& f, uint32_t at, Set& out) {
    out = Set{};
    out.offset = at;
    if (!inside(f.size(), at, 0x40)) { out.error = "3SXT header past the end"; return false; }
    const uint32_t own = le32(&f[at + 8]);
    if (own > at) { out.error = "3SXT relative origin past the start"; return false; }
    const uint64_t origin = at - own;
    const uint32_t infos = le16(&f[at + 0x14]), images = le16(&f[at + 0x16]), palettes = le16(&f[at + 0x26]);
    const uint64_t info_at = origin + le32(&f[at + 0x18]);
    const uint64_t image_at = origin + le32(&f[at + 0x1C]);
    const uint64_t palette_at = origin + le32(&f[at + 0x2C]);
    if (!inside(f.size(), info_at, uint64_t{infos} * 0x98) ||
        !inside(f.size(), image_at, uint64_t{images} * 0x20) ||
        !inside(f.size(), palette_at, uint64_t{palettes} * 0x0C)) {
        out.error = "3SXT tables past the end";
        return false;
    }
    for (uint32_t i = 0; i < images; ++i) {
        const uint64_t p = image_at + uint64_t{i} * 0x20;
        const uint64_t px = origin + le32(&f[p]);
        const uint32_t bytes = le32(&f[p + 4]);
        if (!inside(f.size(), px, bytes)) { out.error = "3SXT image past the end"; return false; }
        out.images.push_back({px, bytes, uint16_t(le16(&f[p + 12])), uint16_t(le16(&f[p + 14]))});
    }
    for (uint32_t i = 0; i < palettes; ++i) {
        const uint64_t p = palette_at + uint64_t{i} * 0x0C;
        const uint64_t off = origin + le32(&f[p + 4]);
        if (off > f.size()) { out.error = "3SXT palette past the end"; return false; }
        out.palettes.push_back({off, uint16_t(le16(&f[p + 2]))});
    }
    for (uint32_t i = 0; i < infos; ++i) {
        const uint64_t p = info_at + uint64_t{i} * 0x98;
        Texture t;
        for (uint32_t w = 6; w <= 16; ++w) {
            const uint32_t command = le32(&f[p + 4 * w]), data = command & 0x00FFFFFFu;
            switch (command >> 24) {
            case 0xC2: t.tmode = data; break;
            case 0xC3: t.tpf = data; break;
            case 0xC4: t.cload = data; break;
            case 0xC5: t.clut = data; break;
            default: break;
            }
        }
        const uint32_t level0 = le32(&f[p + 4 * 19]);
        t.buffer_width = level0 & 0xFFFFu;
        t.wlog = std::min((level0 >> 16) & 0xFu, 9u);
        t.hlog = std::min((level0 >> 24) & 0xFu, 9u);
        t.palette_index = static_cast<int16_t>(le16(&f[p + 0x8A]));
        t.image_index = static_cast<int16_t>(le16(&f[p + 0x8E]));
        out.textures.push_back(t);
    }
    return true;
}

// PACL wrapper: unpack its 3LDM/3SXT objects (same walk as tools/hdtex/scan.cpp).
static bool is_pack(const std::vector<uint8_t>& f) { return f.size() >= 0x50 && std::memcmp(f.data(), "PACL", 4) == 0; }
static std::vector<std::vector<uint8_t>> pack_objects(const std::vector<uint8_t>& f) {
    std::vector<std::vector<uint8_t>> objs;
    if (!is_pack(f)) return objs;
    const uint32_t count = le32(&f[0x3C]);
    if (!count || !inside(f.size(), 0x40, uint64_t{count} * 0x10)) return {};
    struct Sec { uint32_t off, size; };
    std::vector<Sec> secs;
    for (uint32_t i = 0; i < count; ++i) {
        Sec s{le32(&f[0x40 + 0x10 * i + 8]), le32(&f[0x40 + 0x10 * i + 12])};
        if (!inside(f.size(), s.off, s.size)) return {};
        secs.push_back(s);
    }
    const uint64_t base = secs[0].off, end = base + secs[0].size;
    std::vector<uint64_t> starts;
    uint64_t first = end;
    for (uint64_t at = base; at + 4 <= first && at + 4 <= end; at += 4) {
        const uint32_t entry = le32(&f[at]);
        if (!entry) continue;
        if (base + entry >= end) return {};
        starts.push_back(base + entry);
        first = std::min(first, base + entry);
    }
    std::sort(starts.begin(), starts.end());
    starts.erase(std::unique(starts.begin(), starts.end()), starts.end());
    size_t next_sec = 1;
    for (size_t i = 0; i < starts.size(); ++i) {
        const uint64_t at = starts[i], room = (i + 1 < starts.size() ? starts[i + 1] : end) - at;
        if (room < 8 || (std::memcmp(&f[at], "3LDM", 4) && std::memcmp(&f[at], "3SXT", 4))) continue;
        const uint32_t size = le32(&f[at + 4]);
        std::vector<uint8_t> obj(f.begin() + (ptrdiff_t)at, f.begin() + (ptrdiff_t)(at + room));
        if (size > room) {
            while (next_sec < secs.size() && secs[next_sec].size != size - room) ++next_sec;
            if (next_sec == secs.size()) continue;
            const Sec tail = secs[next_sec++];
            obj.insert(obj.end(), f.begin() + tail.off, f.begin() + tail.off + tail.size);
        }
        objs.push_back(std::move(obj));
    }
    return objs;
}

static uint32_t eff_bufw(TexFormat format, uint32_t raw) {
    raw &= 0x7FFu;
    const uint32_t bits = texel_bits(format);
    if (format >= TexFormat::Dxt1 || bits == 0) return raw;
    const uint32_t align = 128u / bits;
    raw &= ~(align - 1u);
    return raw ? raw : align;
}

static void copy_src(const std::vector<uint8_t>& obj, uint64_t from, std::vector<uint8_t>& src) {
    // like the runtime reads the level from guest memory: bytes past the image are whatever follows it.
    if (from < obj.size()) {
        const size_t n = std::min(src.size(), obj.size() - (size_t)from);
        std::memcpy(src.data(), obj.data() + from, n);
    }
}

struct Row {
    std::string disc, png, name;
    uint32_t set_index = 0, tex_index = 0, set_offset = 0;
    uint32_t vis_w = 0, vis_h = 0, pow_w = 0, pow_h = 0, colors = 0;
    std::string key_vis, key_pow, pal_key, error;
    uint32_t format = 0, swizzled = 0, clut_word = 0, pal_bytes = 0;
};

static bool decode_texture(const std::vector<uint8_t>& obj, const Texture& t, const Set& s,
                           uint32_t set_index, uint32_t tex_index, const std::string& disc,
                           const std::string& name, Row& row, std::vector<uint32_t>& rgba,
                           std::string& why) {
    const uint32_t tpf = t.tpf & 0xFu;
    if (tpf > 10) { why = "texture format " + std::to_string(tpf); return false; }
    const auto format = static_cast<TexFormat>(tpf);
    if (t.image_index < 0 || size_t(t.image_index) >= s.images.size()) { why = "image index out of range"; return false; }
    const ImageRec& img = s.images[size_t(t.image_index)];
    if (!img.w || !img.h) { why = "image has zero size"; return false; }
    if (img.w > 2048 || img.h > 2048) { why = "image too large"; return false; }
    const bool swizzled = (t.tmode & 1u) != 0;
    const uint32_t bufw = eff_bufw(format, t.buffer_width);
    const uint32_t pow_w = 1u << t.wlog, pow_h = 1u << t.hlog;

    // CLUT
    std::vector<uint8_t> clut_store;
    ClutDesc clut{};
    const ClutDesc* clutp = nullptr;
    if (format >= TexFormat::Clut4 && format <= TexFormat::Clut32) {
        if (t.palette_index < 0 || size_t(t.palette_index) >= s.palettes.size()) {
            why = "CLUT texture without a palette";
            return false;
        }
        const PalRec& pal = s.palettes[size_t(t.palette_index)];
        uint32_t bytes = std::min<uint32_t>((t.cload & 0x3Fu) * 32u, 1024u);
        if (!bytes) {
            const uint32_t per = (t.clut & 3u) == 3u ? 4u : 2u;
            bytes = std::min<uint32_t>(pal.colors * per + 31u, 1024u) & ~31u;
        }
        if (!bytes) bytes = 32;
        if (pal.off >= obj.size()) { why = "palette past the end"; return false; }
        const size_t have = std::min<size_t>(bytes, obj.size() - (size_t)pal.off);
        clut_store.assign(bytes, 0);
        std::memcpy(clut_store.data(), obj.data() + pal.off, have);
        clut = ClutDesc::from_word(t.clut, clut_store.data(), bytes);
        clutp = &clut;
        row.clut_word = t.clut;
        row.pal_bytes = bytes;
    }

    auto decode = [&](uint32_t w, uint32_t h, std::vector<uint32_t>& out) -> bool {
        const uint32_t need = texture_level_bytes(format, bufw, h, swizzled);
        std::vector<uint8_t> src(need, 0);
        copy_src(obj, img.off, src);
        out.assign(size_t{w} * h, 0);
        return decode_texture_level(format, swizzled, src.data(), w, h, bufw, clutp, out.data());
    };

    if (!decode(img.w, img.h, rgba)) { why = "decode_texture_level failed"; return false; }
    std::vector<uint32_t> pp;
    decode(pow_w, pow_h, pp);

    std::vector<uint32_t> uniq = rgba;
    std::sort(uniq.begin(), uniq.end());
    uniq.erase(std::unique(uniq.begin(), uniq.end()), uniq.end());

    row.vis_w = img.w; row.vis_h = img.h;
    row.pow_w = pow_w; row.pow_h = pow_h;
    row.colors = static_cast<uint32_t>(uniq.size());
    row.format = tpf; row.swizzled = swizzled ? 1 : 0;
    row.key_vis = texture_key(rgba.data(), img.w, img.h);
    row.key_pow = texture_key(pp.data(), pow_w, pow_h);
    if (clutp) row.pal_key = palette_key(clut_store.data(), clut_store.size(), t.clut) + "-" +
                            std::to_string(pow_w) + "x" + std::to_string(pow_h);
    row.disc = disc; row.name = name;
    row.set_index = set_index; row.tex_index = tex_index; row.set_offset = s.offset;
    row.png = row.key_vis;
    return true;
}

int main(int argc, char** argv) {
    if (argc != 5) {
        std::fprintf(stderr, "usage: extract VOLDIR OUTDIR ROWS_TSV FILES_TSV\n");
        return 2;
    }
    const fs::path vol = argv[1], outdir = argv[2];
    fs::create_directories(outdir);
    std::ofstream rows(argv[3]), files(argv[4]);
    rows << "disc\tname\tset\ttex\tset_offset\tpng\tvis_w\tvis_h\tpow_w\tpow_h\tcolors\tformat\tswizzled\tkey_vis\tkey_pow\tpal_key\tpal_bytes\terror\n";
    files << "disc\text\tbytes\tkind\tsets\tpictures\tstatus\n";
    size_t total_files = 0, picture_files = 0, other_files = 0, set_count = 0, pic_count = 0, err_count = 0;
    std::vector<std::string> roots = {"piece_gt5m", "advertise", "projects", "font"};
    std::vector<fs::path> list;
    for (const auto& root : roots) {
        std::error_code ec;
        if (!fs::exists(vol / root, ec)) continue;
        for (fs::recursive_directory_iterator it(vol / root, ec), end; !ec && it != end; it.increment(ec))
            if (it->is_regular_file()) list.push_back(it->path());
    }
    std::sort(list.begin(), list.end());
    for (const fs::path& path : list) {
        const std::string rel = fs::relative(path, vol).generic_string();
        std::string ext = path.extension().string();
        if (!ext.empty() && ext[0] == '.') ext.erase(0, 1);
        for (char& c : ext) c = (char)std::tolower((unsigned char)c);
        std::ifstream in(path, std::ios::binary);
        std::vector<uint8_t> data((std::istreambuf_iterator<char>(in)), {});
        ++total_files;
        const bool picture_ext = (ext == "img" || ext == "txs" || ext == "gpb" || rel.starts_with("font/"));
        if (!picture_ext) {
            ++other_files;
            files << rel << '\t' << ext << '\t' << data.size() << "\tother\t0\t0\tnot a picture container\n";
            continue;
        }
        ++picture_files;
        std::vector<std::vector<uint8_t>> objs = pack_objects(data);
        if (objs.empty()) objs.push_back(std::move(data));
        std::string file_error, skipped_why;
        size_t file_sets = 0, file_pics = 0;
        uint32_t set_index = 0;
        for (const auto& obj : objs) {
            for (size_t at = 0; at + 0x40 <= obj.size(); at += 4) {
                if (std::memcmp(&obj[at], "3SXT", 4) != 0) continue;
                Set s;
                if (!parse_set(obj, (uint32_t)at, s)) {
                    if (file_error.empty()) file_error = s.error + " at " + std::to_string(at);
                    continue;
                }
                ++file_sets; ++set_count;
                for (uint32_t ti = 0; ti < s.textures.size(); ++ti) {
                    Row row;
                    std::vector<uint32_t> rgba;
                    std::string why;
                    const std::string name = path.stem().string() + "#" + std::to_string(set_index) +
                                             "." + std::to_string(ti);
                    if (!decode_texture(obj, s.textures[ti], s, set_index, ti, rel, name, row, rgba, why)) {
                        ++err_count;
                        if (skipped_why.empty()) skipped_why = why;
                        rows << rel << '\t' << name << '\t' << set_index << '\t' << ti << '\t' << s.offset
                             << "\t\t\t\t\t\t\t\t\t\t\t\t\t\t" << why << '\n';
                        continue;
                    }
                    fs::path png = outdir / (row.png + ".png");
                    std::error_code ec;
                    if (!fs::exists(png, ec)) write_png(png, rgba.data(), row.vis_w, row.vis_h);
                    ++file_pics; ++pic_count;
                    rows << row.disc << '\t' << row.name << '\t' << row.set_index << '\t' << row.tex_index
                         << '\t' << row.set_offset << '\t' << row.png << '\t' << row.vis_w << '\t' << row.vis_h
                         << '\t' << row.pow_w << '\t' << row.pow_h << '\t' << row.colors << '\t'
                         << row.format << '\t' << row.swizzled << '\t' << row.key_vis << '\t' << row.key_pow
                         << '\t' << row.pal_key << '\t' << row.pal_bytes << "\t\n";
                }
                ++set_index;
            }
        }
        std::string status;
        if (file_pics > 0) status = skipped_why.empty() && file_error.empty() ? "decoded" : "decoded, some skipped: " + (file_error.empty() ? skipped_why : file_error);
        else if (!file_error.empty()) status = "unreadable: " + file_error;
        else if (!skipped_why.empty()) status = "unreadable: " + skipped_why;
        else if (file_sets == 0) status = "no 3SXT picture inside";
        else status = "no texture info";
        files << rel << '\t' << ext << '\t' << data.size() << "\tpicture\t" << file_sets << '\t' << file_pics
              << '\t' << status << '\n';
    }
    std::printf("files %zu (picture containers %zu, other %zu), sets %zu, pictures %zu, skipped %zu\n",
                total_files, picture_files, other_files, set_count, pic_count, err_count);
    return 0;
}
