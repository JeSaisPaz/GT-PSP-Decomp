// Export the glyphs of the PSP PGF fonts that a language needs as PNG pictures with metrics,
// using the runtime's PGF reader (runtime/hle/font). Reference for redrawing text as outlines.
// Usage: pgf_export FONTDIR OUTDIR LANGUAGE   (latin | ru | ja | ko | menu | symbols)
// menu: every character the game keeps of the ltn fonts (its table at 0x4db570 in the EBOOT);
// symbols: the characters outside that table which the European texts use, drawn from jpn0, and their kin.
// Writes OUTDIR/LANGUAGE/fonts_info.tsv, metrics.tsv and <font>/U+XXXX.png (coverage in alpha).
// Own code, MIT; the font files themselves are local-only and never committed.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <zlib.h>

#include "hle/font/font.hpp"

namespace fs = std::filesystem;
using namespace gt::hle::font;

struct Range { uint16_t lo, hi; };

static std::vector<Range> ranges_for(const std::string& lang, std::vector<std::string>& fonts) {
    const std::vector<Range> latin = {
        {0x0020, 0x007E}, {0x00A0, 0x024F}, {0x2010, 0x203A}, {0x20AC, 0x20AC},
        {0x2116, 0x2116}, {0x2122, 0x2122}, {0x2190, 0x2193}, {0x25A0, 0x25CF},
        {0x2605, 0x2606}};
    if (lang == "latin" || lang == "en") {
        for (int i = 0; i < 16; ++i) fonts.push_back("ltn" + std::to_string(i) + ".pgf");
        return latin;
    }
    if (lang == "ru") {
        for (int i = 0; i < 16; ++i) fonts.push_back("ltn" + std::to_string(i) + ".pgf");
        auto r = latin;
        r.push_back({0x0400, 0x045F});
        return r;
    }
    if (lang == "menu") {
        for (int i = 0; i < 16; ++i) fonts.push_back("ltn" + std::to_string(i) + ".pgf");
        return {{0x20, 0x7E}, {0xA0, 0xFF}, {0x152, 0x153}, {0x160, 0x161}, {0x178, 0x178}, {0x192, 0x192},
                {0x2C6, 0x2C6}, {0x2DC, 0x2DC}, {0x301, 0x301}, {0x306, 0x306}, {0x308, 0x308}, {0x338, 0x338},
                {0x401, 0x40C}, {0x40E, 0x44F}, {0x451, 0x45C}, {0x45E, 0x45F}, {0x490, 0x491}, {0x4C0, 0x4C0},
                {0x2013, 0x2014}, {0x2018, 0x201A}, {0x201C, 0x201E}, {0x2020, 0x2022}, {0x2026, 0x2026},
                {0x2030, 0x2030}, {0x2039, 0x203A}, {0x20AC, 0x20AC}, {0x2116, 0x2116}, {0x2122, 0x2122},
                {0x2206, 0x2206}, {0x2219, 0x221A}, {0x221E, 0x221E}, {0x2248, 0x2248}, {0x2260, 0x2260},
                {0x2264, 0x2265}};
    }
    if (lang == "symbols") {
        fonts.push_back("jpn0.pgf");
        return {{0x2011, 0x2011}, {0x2015, 0x2015}, {0x2161, 0x2164}, {0x2190, 0x2193}, {0x24B8, 0x24B8},
                {0x24C5, 0x24C5}, {0x24C7, 0x24C7}, {0x25A0, 0x25A1}, {0x25B2, 0x25B3}, {0x25BC, 0x25BC},
                {0x25CB, 0x25CB}, {0x25CF, 0x25CF}, {0x2605, 0x2606}, {0x3000, 0x3000}, {0x30FB, 0x30FC},
                {0xFF08, 0xFF09}, {0xFF65, 0xFF65}, {0xFFE1, 0xFFE1}};
    }
    if (lang == "ja") {
        fonts.push_back("jpn0.pgf");
        return {{0x0020, 0x007E}, {0x00A0, 0x00FF}, {0x2000, 0x206F}, {0x2190, 0x2193},
                {0x25A0, 0x25CF}, {0x2605, 0x2606}, {0x3000, 0x30FF}, {0x4E00, 0x9FFF},
                {0xFF00, 0xFFEF}};
    }
    if (lang == "ko") {
        fonts.push_back("kr0.pgf");
        return {{0x0020, 0x007E}, {0x00A0, 0x00FF}, {0x1100, 0x11FF}, {0x2000, 0x206F},
                {0x3130, 0x318F}, {0xAC00, 0xD7A3}};
    }
    return {};
}

static void put32(std::string& s, uint32_t v) {
    for (int i = 0; i < 4; ++i) s.push_back(static_cast<char>((v >> (24 - 8 * i)) & 0xFF));
}

static void chunk(std::string& out, const char* kind, const uint8_t* body, size_t n) {
    put32(out, static_cast<uint32_t>(n));
    out.append(kind, 4);
    out.append(reinterpret_cast<const char*>(body), n);
    uLong c = crc32(0, reinterpret_cast<const Bytef*>(kind), 4);
    c = crc32(c, body, static_cast<uInt>(n));
    put32(out, static_cast<uint32_t>(c));
}

static bool write_png(const fs::path& path, const uint8_t* coverage, uint32_t w, uint32_t h) {
    std::vector<uint8_t> raw;
    raw.reserve((size_t{w} * 4 + 1) * h);
    for (uint32_t y = 0; y < h; ++y) {
        raw.push_back(0);
        for (uint32_t x = 0; x < w; ++x) {
            raw.push_back(0);
            raw.push_back(0);
            raw.push_back(0);
            raw.push_back(coverage[size_t{y} * w + x]);
        }
    }
    uLongf packed = compressBound(static_cast<uLong>(raw.size()));
    std::vector<uint8_t> z(packed);
    if (compress2(z.data(), &packed, raw.data(), static_cast<uLong>(raw.size()), Z_BEST_SPEED) != Z_OK)
        return false;
    std::string out("\x89PNG\r\n\x1a\n", 8);
    uint8_t ihdr[13] = {};
    ihdr[0] = w >> 24; ihdr[1] = w >> 16; ihdr[2] = w >> 8; ihdr[3] = w;
    ihdr[4] = h >> 24; ihdr[5] = h >> 16; ihdr[6] = h >> 8; ihdr[7] = h;
    ihdr[8] = 8; ihdr[9] = 6;
    chunk(out, "IHDR", ihdr, sizeof ihdr);
    chunk(out, "IDAT", z.data(), packed);
    chunk(out, "IEND", nullptr, 0);
    std::ofstream f(path, std::ios::binary);
    return static_cast<bool>(f.write(out.data(), static_cast<std::streamsize>(out.size())));
}

static std::string utf8(uint16_t code) {
    std::string s;
    if (code < 0x80) {
        if (code >= 0x20 && code != 0x7F) s.push_back(static_cast<char>(code));
    } else if (code < 0x800) {
        s.push_back(static_cast<char>(0xC0 | (code >> 6)));
        s.push_back(static_cast<char>(0x80 | (code & 0x3F)));
    } else {
        s.push_back(static_cast<char>(0xE0 | (code >> 12)));
        s.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
        s.push_back(static_cast<char>(0x80 | (code & 0x3F)));
    }
    return s;
}

int main(int argc, char** argv) {
    if (argc != 4) {
        std::fprintf(stderr, "usage: pgf_export FONTDIR OUTDIR LANGUAGE (latin|ru|ja|ko)\n");
        return 2;
    }
    const fs::path fontdir = argv[1];
    const fs::path out = fs::path(argv[2]) / argv[3];
    const std::string lang = argv[3];
    std::vector<std::string> wanted;
    const std::vector<Range> ranges = ranges_for(lang, wanted);
    if (wanted.empty()) {
        std::fprintf(stderr, "unknown language %s\n", lang.c_str());
        return 2;
    }
    std::string error;
    auto lib = Library::load(fontdir, &error);
    if (!lib) {
        std::fprintf(stderr, "cannot load fonts from %s: %s\n", fontdir.string().c_str(), error.c_str());
        return 1;
    }
    fs::create_directories(out);
    std::ofstream info(out / "fonts_info.tsv");
    info << "font\tfile\tglyphs_exported\tstyle_width\tstyle_height\tx_resolution\ty_resolution\t"
            "max_width\tmax_height\tcharacters\tdepth\th_shift\tv_shift\tascender\tdescender\tfamily\tstyle\tlanguage\n";
    std::ofstream metrics(out / "metrics.tsv");
    metrics << "font\tcode_hex\tchar\tpng\twidth\theight\tx\ty\trow_order\tdata_width\tdata_height\t"
               "top\tbottom\tshift_x\tshift_y\tshift_vert_x\tshift_vert_y\th_shift\tv_shift\t"
               "unknown0\tunknown1\tunknown2\tunknown3\n";
    size_t total_glyphs = 0;
    for (const std::string& name : wanted) {
        const FontEntry* entry = nullptr;
        int index = -1;
        for (int i = 0; i < lib->count(); ++i)
            if (lib->entry(i).file_name == name) { entry = &lib->entry(i); index = i; break; }
        if (!entry) {
            std::fprintf(stderr, "font %s not in the library\n", name.c_str());
            continue;
        }
        const PgfFont& font = *entry->font;
        const fs::path gdir = out / fs::path(name).stem();
        fs::create_directories(gdir);
        const FontInfo fi = lib->font_info(index);
        size_t count = 0;
        for (const Range& rg : ranges) {
            for (uint32_t ci_code = rg.lo; ci_code <= rg.hi; ++ci_code) {
                const uint16_t code = static_cast<uint16_t>(ci_code);
                CharInfo ci{};  // spaces have no picture but a line of metrics
                GlyphDims dims{};
                if (!font.get_char_info(code, 0, ci) || !font.glyph_dims(code, 0, dims)) continue;
                const uint32_t w = ci.width, h = ci.height;
                std::string png;
                if (w > 0 && h > 0) {
                    std::vector<uint8_t> buf(size_t{w} * h, 0);
                    GlyphImage img{};
                    img.pixel_format = kPixel8;
                    img.x = 0;
                    img.y = 0;
                    img.width = static_cast<uint16_t>(w);
                    img.height = static_cast<uint16_t>(h);
                    img.bytes_per_line = static_cast<uint16_t>(w);
                    if (!font.draw_glyph(code, 0, img, buf.data(), buf.size())) continue;
                    char leaf[24];
                    std::snprintf(leaf, sizeof leaf, "U+%04X.png", code);
                    write_png(gdir / leaf, buf.data(), w, h);
                    png = fs::path(name).stem().string() + "/" + leaf;
                }
                char hex[8];
                std::snprintf(hex, sizeof hex, "U+%04X", code);
                std::string ch = utf8(code);
                if (ch.find('\t') != ch.npos) ch.clear();
                metrics << fs::path(name).stem().string() << '\t' << hex << '\t' << ch << '\t'
                        << (png.empty() ? "-" : png) << '\t' << w << '\t' << h << '\t' << ci.x
                        << '\t' << ci.y << '\t' << dims.row_order << '\t' << ci.data.width << '\t'
                        << ci.data.height << '\t' << ci.data.top << '\t' << ci.data.bottom << '\t'
                        << ci.data.shift_x << '\t' << ci.data.shift_y << '\t'
                        << ci.data.shift_vert_x << '\t' << ci.data.shift_vert_y << '\t'
                        << ci.data.h_shift << '\t' << ci.data.v_shift << '\t'
                        << int(ci.unknown[0]) << '\t' << int(ci.unknown[1]) << '\t'
                        << int(ci.unknown[2]) << '\t' << int(ci.unknown[3]) << '\n';
                ++count;
                ++total_glyphs;
            }
        }
        info << name << '\t' << name << '\t' << count << '\t' << fi.font_style.width << '\t'
             << fi.font_style.height << '\t' << fi.font_style.x_resolution << '\t'
             << fi.font_style.y_resolution << '\t' << fi.max_width << '\t' << fi.max_height << '\t'
             << fi.characters << '\t' << int(fi.depth) << '\t' << fi.max_fixed.h_shift << '\t'
             << fi.max_fixed.v_shift << '\t' << fi.max_fixed.top << '\t' << fi.max_fixed.bottom
             << '\t' << entry->style.family << '\t' << entry->style.style << '\t'
             << entry->style.language << '\n';
        std::printf("%s: %zu glyphs\n", name.c_str(), count);
    }
    std::printf("language %s: %zu glyphs in %zu fonts -> %s\n", lang.c_str(), total_glyphs,
                wanted.size(), out.string().c_str());
    return 0;
}
