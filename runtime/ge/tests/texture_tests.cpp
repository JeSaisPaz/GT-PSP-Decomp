// GE texture decode/cache tests. MIT licensed.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "ge/texture.hpp"

using namespace gt::ge;

static int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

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

constexpr uint32_t rgba(uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    return r | (g << 8) | (b << 16) | (a << 24);
}

void put16(std::vector<uint8_t>& v, uint16_t x) {
    v.push_back(static_cast<uint8_t>(x));
    v.push_back(static_cast<uint8_t>(x >> 8));
}
void put32(std::vector<uint8_t>& v, uint32_t x) {
    put16(v, static_cast<uint16_t>(x));
    put16(v, static_cast<uint16_t>(x >> 16));
}

std::vector<uint32_t> decode(TexFormat f, const std::vector<uint8_t>& src, uint32_t w, uint32_t h,
                             uint32_t bufw, const ClutDesc* clut = nullptr, bool swz = false) {
    std::vector<uint32_t> out(w * h, 0xDEADBEEFu);
    CHECK(decode_texture_level(f, swz, src.data(), w, h, bufw, clut, out.data()));
    return out;
}

void test_direct_formats() {
    // 565: R low 5 bits, G middle 6, B high 5; bit replication.
    std::vector<uint8_t> s;
    put16(s, 0x001F);  // pure red
    put16(s, 0x07E0);  // pure green
    put16(s, 0xF800);  // pure blue
    put16(s, (0x10u) | (0x20u << 5) | (0x08u << 11));
    auto o = decode(TexFormat::Rgb565, s, 2, 2, 2);
    CHECK_EQ(o[0], rgba(255, 0, 0, 255));
    CHECK_EQ(o[1], rgba(0, 255, 0, 255));
    CHECK_EQ(o[2], rgba(0, 0, 255, 255));
    CHECK_EQ(o[3], rgba(0x84, 0x82, 0x42, 255));

    s.clear();
    put16(s, 0x801F);  // red, alpha set
    put16(s, 0x03E0);  // green, alpha clear
    put16(s, 0xFC00);  // blue + alpha
    put16(s, 0x0421);  // 1,1,1 -> 8
    o = decode(TexFormat::Rgba5551, s, 2, 2, 2);
    CHECK_EQ(o[0], rgba(255, 0, 0, 255));
    CHECK_EQ(o[1], rgba(0, 255, 0, 0));
    CHECK_EQ(o[2], rgba(0, 0, 255, 255));
    CHECK_EQ(o[3], rgba(8, 8, 8, 0));

    s.clear();
    put16(s, 0x4321);
    put16(s, 0xF000);
    o = decode(TexFormat::Rgba4444, s, 2, 1, 2);
    CHECK_EQ(o[0], rgba(0x11, 0x22, 0x33, 0x44));
    CHECK_EQ(o[1], rgba(0, 0, 0, 0xFF));

    s.clear();
    put32(s, 0x80402010u);
    put32(s, 0x01020304u);
    o = decode(TexFormat::Rgba8888, s, 2, 1, 2);
    CHECK_EQ(o[0], 0x80402010u);
    CHECK_EQ(o[1], 0x01020304u);
}

void test_buffer_width() {
    // 2x2 texture inside a 4-texel-wide buffer: texels 2,3 of each row skipped.
    std::vector<uint8_t> s;
    for (uint32_t i = 0; i < 8; ++i) put32(s, i);
    auto o = decode(TexFormat::Rgba8888, s, 2, 2, 4);
    CHECK_EQ(o[0], 0u);
    CHECK_EQ(o[1], 1u);
    CHECK_EQ(o[2], 4u);
    CHECK_EQ(o[3], 5u);
    CHECK_EQ(texture_level_bytes(TexFormat::Rgba8888, 4, 2, false), 32u);
    CHECK_EQ(texture_level_bytes(TexFormat::Clut4, 32, 8, false), 128u);
}

void test_clut() {
    std::vector<uint8_t> c32;
    for (uint32_t i = 0; i < 256; ++i) put32(c32, 0xFF000000u | i);
    ClutDesc clut = ClutDesc::from_word(3u /*8888*/ | (0xFFu << 8), c32.data(), static_cast<uint32_t>(c32.size()));

    // CLUT4: low nibble = first texel.
    std::vector<uint8_t> s = {0x21, 0x43};
    auto o = decode(TexFormat::Clut4, s, 4, 1, 4, &clut);
    CHECK_EQ(o[0], 0xFF000001u);
    CHECK_EQ(o[1], 0xFF000002u);
    CHECK_EQ(o[2], 0xFF000003u);
    CHECK_EQ(o[3], 0xFF000004u);

    // CLUT8 with shift 4, mask 0x0F, start 2 -> index ((i>>4)&15) | 0x20.
    clut = ClutDesc::from_word(3u | (4u << 2) | (0x0Fu << 8) | (2u << 16), c32.data(), static_cast<uint32_t>(c32.size()));
    CHECK_EQ(clut.shift, 4);
    CHECK_EQ(clut.mask, 0x0F);
    CHECK_EQ(clut.start, 2);
    s = {0x35, 0xF0};
    o = decode(TexFormat::Clut8, s, 2, 1, 2, &clut);
    CHECK_EQ(o[0], 0xFF000023u);
    CHECK_EQ(o[1], 0xFF00002Fu);

    // CLUT16 index with 4444 CLUT entries (wrap mask 0x1FF), shift 8.
    std::vector<uint8_t> c16;
    for (uint32_t i = 0; i < 512; ++i) put16(c16, static_cast<uint16_t>(0xF000u | (i & 0xFFF)));
    clut = ClutDesc::from_word(2u | (8u << 2) | (0xFFu << 8), c16.data(), static_cast<uint32_t>(c16.size()));
    s.clear();
    put16(s, 0x1234);
    o = decode(TexFormat::Clut16, s, 1, 1, 1, &clut);
    CHECK_EQ(o[0], expand16(0xF012, 2));

    // CLUT32 index with 5551 CLUT entries, start 0x1F gives index 0x1F0|x.
    std::vector<uint8_t> c5;
    for (uint32_t i = 0; i < 512; ++i) put16(c5, static_cast<uint16_t>(i == 0x1F7 ? 0x801F : 0));
    clut = ClutDesc::from_word(1u | (0x0Fu << 8) | (0x1Fu << 16), c5.data(), static_cast<uint32_t>(c5.size()));
    s.clear();
    put32(s, 0xABCD0007u);
    o = decode(TexFormat::Clut32, s, 1, 1, 1, &clut);
    CHECK_EQ(o[0], rgba(255, 0, 0, 255));

    // 32-bit CLUT index wraps at 256 entries.
    clut = ClutDesc::from_word(3u | (0xFFu << 8) | (0x10u << 16), c32.data(), static_cast<uint32_t>(c32.size()));
    s = {0x05};
    o = decode(TexFormat::Clut8, s, 1, 1, 1, &clut);
    CHECK_EQ(o[0], 0xFF000005u);  // (5 | 0x100) & 0xFF

    // Missing CLUT is rejected.
    std::vector<uint32_t> out(1);
    CHECK(!decode_texture_level(TexFormat::Clut8, false, s.data(), 1, 1, 1, nullptr, out.data()));
}

void test_swizzle() {
    // 32x16 8888 texture: 128-byte rows = 8 blocks, 2 bands.
    const uint32_t w = 32, h = 16, row = w * 4;
    std::vector<uint8_t> lin(row * h), swz(row * h), back(row * h);
    for (size_t i = 0; i < lin.size(); ++i) lin[i] = static_cast<uint8_t>(i * 7 + (i >> 8));
    swizzle_texture(lin.data(), swz.data(), row, h);
    // Block (bx=1, band 0) row 0 starts at 128; source = row 0 bytes 16..31.
    CHECK(std::memcmp(swz.data() + 128, lin.data() + 16, 16) == 0);
    // Row 1 of block 0 follows row 0 of block 0.
    CHECK(std::memcmp(swz.data() + 16, lin.data() + row, 16) == 0);
    // Band 1 starts after 8 blocks * 128 bytes.
    CHECK(std::memcmp(swz.data() + 8 * 128, lin.data() + 8 * row, 16) == 0);
    unswizzle_texture(swz.data(), back.data(), row, h);
    CHECK(back == lin);

    auto a = decode(TexFormat::Rgba8888, lin, w, h, w);
    auto b = decode(TexFormat::Rgba8888, swz, w, h, w, nullptr, true);
    CHECK(a == b);

    // Swizzled CLUT4 32x8 (16-byte rows) decodes like linear.
    std::vector<uint8_t> c32;
    for (uint32_t i = 0; i < 16; ++i) put32(c32, 0x10101010u * i);
    ClutDesc clut = ClutDesc::from_word(3u | (0xFFu << 8), c32.data(), 64);
    std::vector<uint8_t> l4(16 * 8), s4(16 * 8);
    for (size_t i = 0; i < l4.size(); ++i) l4[i] = static_cast<uint8_t>(i * 13);
    swizzle_texture(l4.data(), s4.data(), 16, 8);
    CHECK(decode(TexFormat::Clut4, l4, 32, 8, 32, &clut) == decode(TexFormat::Clut4, s4, 32, 8, 32, &clut, true));

    // A partial last band only reads up to the last needed row.
    CHECK_EQ(texture_level_bytes(TexFormat::Rgba8888, 32, 16, true), 2048u);
    CHECK_EQ(texture_level_bytes(TexFormat::Rgba8888, 32, 4, true), 7u * 128u + 64u);
}

void test_dxt() {
    // DXT1: 4 index bytes first, then colour1, colour2 (565, R in the HIGH bits,
    // not bit-replicated). colour1 > colour2 (raw u16) -> 4-colour mode.
    std::vector<uint8_t> b = {0xE4, 0xE4, 0xE4, 0xE4};  // per row: idx 0,1,2,3
    put16(b, 0xF800);                                    // red -> 0xF8
    put16(b, 0x001F);                                    // blue -> 0xF8
    auto o = decode(TexFormat::Dxt1, b, 4, 4, 4);
    CHECK_EQ(o[0], rgba(0xF8, 0, 0, 255));
    CHECK_EQ(o[1], rgba(0, 0, 0xF8, 255));
    CHECK_EQ(o[2], rgba(165, 0, 82, 255));
    CHECK_EQ(o[3], rgba(82, 0, 165, 255));
    CHECK_EQ(o[15], o[3]);
    b = {0, 0, 0, 0};
    put16(b, 0xFFFF);
    put16(b, 0x0000);
    o = decode(TexFormat::Dxt1, b, 4, 4, 4);
    CHECK_EQ(o[0], rgba(0xF8, 0xFC, 0xF8, 255));  // no low-bit replication

    // colour1 <= colour2: index 2 = midpoint, index 3 = transparent black.
    b = {0xE4, 0, 0, 0};
    put16(b, 0x001F);
    put16(b, 0xF800);
    o = decode(TexFormat::Dxt1, b, 4, 4, 4);
    CHECK_EQ(o[2], rgba(124, 0, 124, 255));
    CHECK_EQ(o[3], 0u);
    CHECK_EQ(o[4], rgba(0, 0, 0xF8, 255));

    // DXT3: colour block then 4 x u16 alpha rows; alpha = nibble << 4.
    b = {0, 0, 0, 0};
    put16(b, 0x07E0);
    put16(b, 0x07E0);
    put16(b, 0x3210);
    put16(b, 0xFEDC);
    put16(b, 0);
    put16(b, 0xF000);
    o = decode(TexFormat::Dxt3, b, 4, 4, 4);
    CHECK_EQ(o[0], rgba(0, 0xFC, 0, 0x00));
    CHECK_EQ(o[3], rgba(0, 0xFC, 0, 0x30));
    CHECK_EQ(o[4], rgba(0, 0xFC, 0, 0xC0));
    CHECK_EQ(o[15], rgba(0, 0xFC, 0, 0xF0));
    // The 3-colour rule also applies to DXT3/5 colour blocks (index 3 = black).
    b = {0xFF, 0, 0, 0};
    put16(b, 0x07E0);
    put16(b, 0x07E0);
    for (int i = 0; i < 4; ++i) put16(b, 0xFFFF);
    o = decode(TexFormat::Dxt3, b, 4, 4, 4);
    CHECK_EQ(o[0], rgba(0, 0, 0, 0xF0));

    // DXT5: colour block, u32 alphadata2, u16 alphadata1, alpha1, alpha2;
    // stream = alphadata1 << 32 | alphadata2, texel i uses bits 3i..3i+2.
    uint64_t bits = 0;
    for (uint32_t i = 0; i < 16; ++i) bits |= static_cast<uint64_t>(i & 7u) << (3 * i);
    auto make5 = [&](uint8_t a0, uint8_t a1) {
        std::vector<uint8_t> v = {0, 0, 0, 0};
        put16(v, 0xFFFF);
        put16(v, 0x0000);
        put32(v, static_cast<uint32_t>(bits));
        put16(v, static_cast<uint16_t>(bits >> 32));
        v.push_back(a0);
        v.push_back(a1);
        return v;
    };
    o = decode(TexFormat::Dxt5, make5(255, 0), 4, 4, 4);
    const uint32_t exp8[8] = {255, 0, 218, 182, 145, 109, 72, 36};  // (a*k*256/7 + 31) >> 8
    for (uint32_t i = 0; i < 16; ++i) CHECK_EQ(o[i] >> 24, exp8[i & 7]);
    CHECK_EQ(o[0] & 0xFFFFFFu, 0xF8FCF8u);
    o = decode(TexFormat::Dxt5, make5(0, 250), 4, 4, 4);
    const uint32_t exp6[8] = {0, 250, 50, 100, 150, 200, 0, 255};
    for (uint32_t i = 0; i < 16; ++i) CHECK_EQ(o[i] >> 24, exp6[i & 7]);

    // Two blocks across (bufw 8 -> 2 blocks per row): second block at +8 bytes.
    std::vector<uint8_t> two = {0, 0, 0, 0};
    put16(two, 0x001F);
    put16(two, 0x001F);
    two.insert(two.end(), {0, 0, 0, 0});
    put16(two, 0xF800);
    put16(two, 0xF800);
    o = decode(TexFormat::Dxt1, two, 8, 4, 8);
    CHECK_EQ(o[0], rgba(0, 0, 0xF8, 255));
    CHECK_EQ(o[4], rgba(0xF8, 0, 0, 255));
    CHECK_EQ(texture_level_bytes(TexFormat::Dxt1, 8, 4, false), 16u);
    CHECK_EQ(texture_level_bytes(TexFormat::Dxt5, 8, 8, false), 64u);
}

void test_invalid_format() {
    std::vector<uint8_t> none;
    std::vector<uint32_t> out(4, 1u);
    CHECK(decode_texture_level(static_cast<TexFormat>(12), false, none.data(), 2, 2, 2, nullptr, out.data()));
    CHECK_EQ(out[3], 0u);
    CHECK_EQ(texel_bits(static_cast<TexFormat>(11)), 0u);
}

class FakeBackend : public GeBackend {
public:
    uint32_t uploads = 0, releases = 0, last_levels = 0;
    std::vector<uint32_t> last_pixels, level1;
    void begin_frame(uint32_t, uint32_t, PixelFormat) override {}
    void end_frame() override {}
    void set_state(const GeState&) override {}
    TextureHandle upload_texture(const TextureUpload& t) override {
        ++uploads;
        last_levels = t.level_count;
        const TextureLevel& l = t.levels[0];
        last_pixels.assign(reinterpret_cast<const uint32_t*>(l.rgba8),
                           reinterpret_cast<const uint32_t*>(l.rgba8) + l.width * l.height);
        level1.clear();
        if (t.level_count > 1)
            level1.assign(reinterpret_cast<const uint32_t*>(t.levels[1].rgba8),
                          reinterpret_cast<const uint32_t*>(t.levels[1].rgba8) + t.levels[1].width * t.levels[1].height);
        return uploads;
    }
    void release_texture(TextureHandle) override { ++releases; }
    void draw(Primitive, const Vertex*, uint32_t) override {}
    void clear(const ClearDesc&) override {}
};

void test_cache() {
    std::vector<uint8_t> ram(1 << 20), vram(2 << 20);
    gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), vram.data(), static_cast<uint32_t>(vram.size())};
    TextureCache cache(guest);
    FakeBackend be;
    CommandWords cmd{};
    // 4x4 8888 at 0x08001000 (linear), level 1 2x2 at 0x08002000.
    cmd[0xA0] = 0xA0001000u;
    cmd[0xA8] = 0xA8080004u;  // bufw 4, addr high 0x08
    cmd[0xB8] = 0xB8000202u;
    cmd[0xA1] = 0xA1002000u;
    cmd[0xA9] = 0xA9080002u;
    cmd[0xB9] = 0xB9000101u;
    cmd[0xC2] = 0xC2010000u;  // max level 1, linear
    cmd[0xC3] = 0xC3000003u;
    for (uint32_t i = 0; i < 16; ++i) std::memcpy(&ram[0x1000 + 4 * i], &i, 4);

    const TextureHandle h1 = cache.bind(cmd, be);
    CHECK(h1 != kNoTexture);
    CHECK_EQ(be.uploads, 1u);
    CHECK_EQ(be.last_levels, 2u);
    CHECK_EQ(be.last_pixels[5], 5u);
    CHECK_EQ(cache.bind(cmd, be), h1);  // same frame: no re-hash, no upload
    CHECK_EQ(be.uploads, 1u);

    // Data changes are picked up on the next frame (re-hash) ...
    ram[0x1000] = 0x77;
    CHECK_EQ(cache.bind(cmd, be), h1);
    cache.next_frame();
    const TextureHandle h2 = cache.bind(cmd, be);
    CHECK(h2 != h1);
    CHECK_EQ(be.uploads, 2u);
    CHECK_EQ(be.releases, 1u);
    CHECK_EQ(be.last_pixels[0], 0x77u);
    // ... unchanged data is not re-uploaded ...
    cache.next_frame();
    CHECK_EQ(cache.bind(cmd, be), h2);
    CHECK_EQ(be.uploads, 2u);
    // ... and invalidate() forces a re-decode within the frame (level 1 range).
    ram[0x1004] = 0x55;
    cache.invalidate(0x08002000u, 4);
    CHECK(cache.bind(cmd, be) != h2);
    CHECK_EQ(be.last_pixels[1], 0x55u);
    CHECK_EQ(be.uploads, 3u);
    cache.invalidate(0x08003000u, 0x100);  // unrelated range
    cache.bind(cmd, be);
    CHECK_EQ(be.uploads, 3u);

    // CLUT8 texture: a new LOADCLUT with different colours selects a new entry.
    CommandWords c2{};
    c2[0xA0] = 0xA0004000u;
    c2[0xA8] = 0xA8080004u;
    c2[0xB8] = 0xB8000202u;
    c2[0xC3] = 0xC3000005u;
    c2[0xC5] = 0xC500FF03u;
    c2[0xB0] = 0xB0005000u;
    c2[0xB1] = 0xB1080000u;
    c2[0xC4] = 0xC4000001u;  // 32 bytes = 8 entries
    for (uint32_t i = 0; i < 16; ++i) ram[0x4000 + i] = static_cast<uint8_t>(i & 7);
    for (uint32_t i = 0; i < 8; ++i) {
        const uint32_t c = 0xFF000000u | i;
        std::memcpy(&ram[0x5000 + 4 * i], &c, 4);
    }
    cache.load_clut(c2);
    cache.bind(c2, be);
    CHECK_EQ(be.last_pixels[3], 0xFF000003u);
    const uint32_t c = 0xFF00FF00u;
    std::memcpy(&ram[0x5000 + 12], &c, 4);
    cache.bind(c2, be);  // CLUT is a snapshot: RAM change alone is invisible
    CHECK_EQ(be.uploads, 4u);
    cache.load_clut(c2);
    cache.bind(c2, be);
    CHECK_EQ(be.uploads, 5u);
    CHECK_EQ(be.last_pixels[3], 0xFF00FF00u);

    // Unreadable address -> no texture.
    c2[0xA0] = 0xA0000000u;
    c2[0xA8] = 0xA8000004u;
    CHECK_EQ(cache.bind(c2, be), kNoTexture);

    const uint32_t before = be.releases;
    const size_t n = cache.size();
    cache.clear(be);
    CHECK_EQ(cache.size(), 0u);
    CHECK_EQ(be.releases, before + static_cast<uint32_t>(n));
}

} // namespace

void set_dump(const std::string& folder) {
#ifdef _WIN32
    ::_putenv_s("GT_HD_DUMP", folder.c_str());
#else
    folder.empty() ? ::unsetenv("GT_HD_DUMP") : ::setenv("GT_HD_DUMP", folder.c_str(), 1);
#endif
}

// What an author gets to replace: each picture that stays on the screen, once; no frames of a film, and one of a picture
// with a palette whose unseen part changes in each frame.
void test_dump() {
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / "gt_texture_dump_test";
    fs::remove_all(dir);
    set_dump(dir.string());
    std::vector<uint8_t> ram(1 << 20);
    gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), nullptr, 0};
    CommandWords still{}, film{};
    still[0xA0] = 0xA0001000u, still[0xA8] = 0xA8080004u, still[0xB8] = 0xB8000202u, still[0xC3] = 0xC3000003u;
    film = still, film[0xA0] = 0xA0002000u;
    const uint32_t red = 0xFF0000FFu;
    for (uint32_t i = 0; i < 16; ++i) std::memcpy(&ram[0x1000 + 4 * i], &red, 4);
    const auto play = [&] {
        TextureCache cache(guest);
        FakeBackend be;
        for (uint32_t frame = 0; frame < 60; ++frame) {
            ram[0x2000] = static_cast<uint8_t>(frame / 6);
            cache.bind(still, be);
            cache.bind(film, be);
            cache.next_frame();
        }
    };
    const auto list = [&] {
        std::ifstream in(dir / "pictures.tsv", std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in), {});
    };
    const std::vector<uint32_t> pixels(16, red);
    const std::string name = texture_key(pixels.data(), 4, 4), line = name + "\t-\n";
    const auto noisy = [&] {
        CommandWords c = still;
        c[0xA0] = 0xA0004000u, c[0xC3] = 0xC3000005u, c[0xC5] = 0xC500FF03u;
        c[0xB0] = 0xB0005000u, c[0xB1] = 0xB1080000u, c[0xC4] = 0xC4000001u;
        for (uint32_t i = 0; i < 32; ++i) ram[0x5000 + i] = static_cast<uint8_t>(i);
        TextureCache cache(guest);
        FakeBackend be;
        for (uint32_t frame = 0; frame < 60; ++frame) {
            ++ram[0x4000];
            cache.load_clut(c);
            cache.bind(c, be);
            cache.next_frame();
        }
    };
    noisy();
    const std::string once = list();
    CHECK(std::count(once.begin(), once.end(), '\n') == 1 && once.find("\tp-") != once.npos);
    ram[0x4000] = 3;
    noisy();
    CHECK(list() == once);
    fs::remove_all(dir);

    play();
    CHECK(list() == line);
    CHECK(fs::is_regular_file(dir / (name + ".png")));
    play();  // the next game finds it there
    CHECK(list() == line);
    // A game that was ended between the picture and its line: it is listed the next time.
    std::ofstream(dir / "pictures.tsv", std::ios::binary | std::ios::trunc).close();
    play();
    CHECK(list() == line);
    set_dump("");
    fs::remove_all(dir);
}

void test_cache_registers() {
    std::vector<uint8_t> ram(1 << 20);
    gt::GuestView guest{ram.data(), static_cast<uint32_t>(ram.size()), nullptr, 0};
    TextureCache cache(guest);
    FakeBackend be;
    for (uint32_t i = 0; i < 64; ++i) std::memcpy(&ram[0x1000 + 4 * i], &i, 4);

    // 8888: bufw 6 aligns down to 4 texels (16 bytes); TEXADDR low nibble ignored.
    CommandWords cmd{};
    cmd[0xA0] = 0xA0001008u;
    cmd[0xA8] = 0xA8080006u;
    cmd[0xB8] = 0xB8000202u;
    cmd[0xC3] = 0xC3000103u;  // bit 8 ignored -> 8888
    CHECK(cache.bind(cmd, be) != kNoTexture);
    CHECK_EQ(be.last_pixels[0], 0u);
    CHECK_EQ(be.last_pixels[4], 4u);  // row 1 starts at texel 4
    // bufw 0 becomes the 16-byte minimum (4 texels for 8888).
    cmd[0xA8] = 0xA8080000u;
    cache.bind(cmd, be);
    CHECK_EQ(be.last_pixels[4], 4u);

    // CLUT4 with separate per-level CLUTs (TEXMODE bit 8): level 1 adds 16 entries.
    CommandWords c{};
    c[0xA0] = 0xA0002000u;
    c[0xA8] = 0xA8080020u;  // bufw 32
    c[0xB8] = 0xB8000101u;
    c[0xA1] = 0xA1002100u;
    c[0xA9] = 0xA9080020u;
    c[0xB9] = 0xB9000000u;
    c[0xC2] = 0xC2010100u;  // max level 1, separate CLUTs
    c[0xC3] = 0xC3000004u;
    c[0xC5] = 0xC500FF03u;
    c[0xB0] = 0xB0003000u;
    c[0xB1] = 0xB1080000u;
    c[0xC4] = 0xC4000004u;  // 128 bytes = 32 entries
    ram[0x2000] = 0x21;     // level 0 texels 1, 2
    ram[0x2100] = 0x03;     // level 1 texel 3 -> entry 19
    for (uint32_t i = 0; i < 32; ++i) {
        const uint32_t col = 0xFF000000u | (i << 8);
        std::memcpy(&ram[0x3000 + 4 * i], &col, 4);
    }
    cache.load_clut(c);
    cache.bind(c, be);
    CHECK_EQ(be.last_pixels[0], 0xFF000100u);
    CHECK_EQ(be.last_pixels[1], 0xFF000200u);
    CHECK_EQ(be.level1.size(), 1u);
    if (!be.level1.empty()) CHECK_EQ(be.level1[0], 0xFF001300u);
    c[0xC2] = 0xC2010000u;  // shared CLUT
    cache.bind(c, be);
    if (!be.level1.empty()) CHECK_EQ(be.level1[0], 0xFF000300u);
}

int main() {
    test_direct_formats();
    test_buffer_width();
    test_clut();
    test_swizzle();
    test_dxt();
    test_invalid_format();
    test_cache_registers();
    test_dump();
    test_cache();
    if (g_failures == 0) std::printf("texture_tests: all passed\n");
    return g_failures == 0 ? 0 : 1;
}
