// GT native runtime: PSP GE texture decoding and cache. MIT; own code.
#include "ge/texture.hpp"

#include <algorithm>
#include <fstream>
#include <cstdlib>
#include <cstring>

namespace gt::ge {
namespace {

constexpr uint32_t d24(uint32_t word) { return word & 0x00FFFFFFu; }

uint16_t le16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }
uint32_t le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

uint32_t rgba(uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    return r | (g << 8) | (b << 16) | (a << 24);
}
uint32_t x5(uint32_t v) { return (v << 3) | (v >> 2); }
uint32_t x6(uint32_t v) { return (v << 2) | (v >> 4); }
uint32_t x4(uint32_t v) { return (v << 4) | v; }

uint32_t swizzle_pitch(uint32_t row_bytes) { return std::max<uint32_t>(row_bytes, 16u); }

// Bytes actually read for a swizzled level of `height` rows (the last 8-row
// band is only read up to the last needed row).
uint32_t swizzled_bytes(uint32_t row_bytes, uint32_t height) {
    if (height == 0) return 0;
    const uint32_t pitch = swizzle_pitch(row_bytes);
    const uint32_t blocks = pitch / 16u;
    const uint32_t band = (height - 1u) / 8u;
    return (band * blocks + blocks - 1u) * 128u + ((height - 1u) % 8u + 1u) * 16u;
}

// DXT colour block (8 bytes, PSP order: 4 index bytes, colour1, colour2).
// Endpoints are 565 with R in the HIGH bits and are not bit-replicated; the
// 3-colour + transparent-black mode applies to DXT1/3/5 alike (c1 <= c2).
void dxt_colors(const uint8_t* block, uint32_t out[4]) {
    const uint16_t c1 = le16(block + 4);
    const uint16_t c2 = le16(block + 6);
    const uint32_t r1 = (c1 >> 8) & 0xF8u, g1 = (c1 >> 3) & 0xFCu, b1 = (c1 << 3) & 0xF8u;
    const uint32_t r2 = (c2 >> 8) & 0xF8u, g2 = (c2 >> 3) & 0xFCu, b2 = (c2 << 3) & 0xF8u;
    out[0] = rgba(r1, g1, b1, 255);
    out[1] = rgba(r2, g2, b2, 255);
    if (c1 > c2) {
        out[2] = rgba((2 * r1 + r2) / 3, (2 * g1 + g2) / 3, (2 * b1 + b2) / 3, 255);
        out[3] = rgba((2 * r2 + r1) / 3, (2 * g2 + g1) / 3, (2 * b2 + b1) / 3, 255);
    } else {
        out[2] = rgba((r1 + r2) / 2, (g1 + g2) / 2, (b1 + b2) / 2, 255);
        out[3] = 0;
    }
}

void decode_dxt_block(TexFormat format, const uint8_t* block, uint32_t texels[16]) {
    uint32_t colors[4];
    dxt_colors(block, colors);
    for (uint32_t y = 0; y < 4; ++y)
        for (uint32_t x = 0; x < 4; ++x) texels[y * 4 + x] = colors[(block[y] >> (2 * x)) & 3u];
    if (format == TexFormat::Dxt3) {
        for (uint32_t y = 0; y < 4; ++y) {
            const uint16_t line = le16(block + 8 + 2 * y);
            for (uint32_t x = 0; x < 4; ++x) {
                uint32_t& t = texels[y * 4 + x];
                t = (t & 0x00FFFFFFu) | (((line >> (4 * x)) & 15u) << 28);  // nibble << 4, not replicated
            }
        }
    } else if (format == TexFormat::Dxt5) {
        // Alpha half: u32 alphadata2, u16 alphadata1, u8 alpha1, u8 alpha2;
        // index stream = alphadata1 << 32 | alphadata2, texel i at bit 3*i.
        const uint64_t bits = (static_cast<uint64_t>(le16(block + 12)) << 32) | le32(block + 8);
        const uint32_t a0 = block[14], a1 = block[15];
        uint32_t alphas[8] = {a0, a1};
        if (a0 > a1) {
            for (uint32_t n = 1; n < 7; ++n) alphas[n + 1] = (a0 * (7 - n) * 256 / 7 + a1 * n * 256 / 7 + 31) >> 8;
        } else {
            for (uint32_t n = 1; n < 5; ++n) alphas[n + 1] = (a0 * (5 - n) * 256 / 5 + a1 * n * 256 / 5 + 31) >> 8;
            alphas[6] = 0;
            alphas[7] = 255;
        }
        for (uint32_t i = 0; i < 16; ++i)
            texels[i] = (texels[i] & 0x00FFFFFFu) | (alphas[(bits >> (3 * i)) & 7u] << 24);
    }
}

bool is_clut(TexFormat f) { return f >= TexFormat::Clut4 && f <= TexFormat::Clut32; }
bool is_dxt(TexFormat f) { return f >= TexFormat::Dxt1 && f <= TexFormat::Dxt5; }
bool is_valid(TexFormat f) { return static_cast<uint32_t>(f) <= 10u; }

// TEXBUFWIDTH: 11 bits, aligned down to 16 bytes of texels (minimum 16 bytes);
// DXT is unaligned.
uint32_t effective_bufw(TexFormat format, uint32_t raw) {
    raw &= 0x7FFu;
    if (is_dxt(format) || !is_valid(format)) return raw;
    const uint32_t align = 128u / texel_bits(format);
    raw &= ~(align - 1u);
    return raw ? raw : align;
}

} // namespace

static uint64_t mix(uint64_t h, uint64_t v) {
    h ^= v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
    return h * 0xFF51AFD7ED558CCDull;
}

uint64_t hash_bytes(const uint8_t* p, size_t n, uint64_t h) {
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        uint64_t w;
        std::memcpy(&w, p + i, 8);
        h = mix(h, w);
    }
    uint64_t tail = 0;
    for (size_t k = 0; i < n; ++i, ++k) tail |= static_cast<uint64_t>(p[i]) << (8 * k);
    return mix(h, tail ^ n);
}

ClutDesc ClutDesc::from_word(uint32_t word, const uint8_t* data, uint32_t size) {
    ClutDesc c;
    c.data = data;
    c.size = size;
    c.format = static_cast<uint8_t>(word & 3u);
    c.shift = static_cast<uint8_t>((word >> 2) & 0x1Fu);
    c.mask = static_cast<uint8_t>((word >> 8) & 0xFFu);
    c.start = static_cast<uint8_t>((word >> 16) & 0x1Fu);
    return c;
}

uint32_t texel_bits(TexFormat format) {
    switch (format) {
    case TexFormat::Rgb565:
    case TexFormat::Rgba5551:
    case TexFormat::Rgba4444:
    case TexFormat::Clut16: return 16;
    case TexFormat::Rgba8888:
    case TexFormat::Clut32: return 32;
    case TexFormat::Clut4:
    case TexFormat::Dxt1: return 4;
    case TexFormat::Clut8:
    case TexFormat::Dxt3:
    case TexFormat::Dxt5: return 8;
    default: return 0;  // 11..15 invalid
    }
}

uint32_t texture_level_bytes(TexFormat format, uint32_t buffer_width, uint32_t height, bool swizzled) {
    if (is_dxt(format)) {
        const uint32_t block_bytes = format == TexFormat::Dxt1 ? 8u : 16u;
        return std::max(buffer_width / 4u, 1u) * ((height + 3u) / 4u) * block_bytes;
    }
    const uint32_t row_bytes = (buffer_width * texel_bits(format) + 7u) / 8u;
    return swizzled ? swizzled_bytes(row_bytes, height) : row_bytes * height;
}

uint32_t expand16(uint16_t t, uint32_t format) {
    switch (format) {
    case 0: return rgba(x5(t & 31u), x6((t >> 5) & 63u), x5((t >> 11) & 31u), 255);
    case 1: return rgba(x5(t & 31u), x5((t >> 5) & 31u), x5((t >> 10) & 31u), (t & 0x8000u) ? 255 : 0);
    default: return rgba(x4(t & 15u), x4((t >> 4) & 15u), x4((t >> 8) & 15u), x4(t >> 12));
    }
}

uint32_t clut_lookup(const ClutDesc& clut, uint32_t index) {
    uint32_t i = (((index >> clut.shift) & clut.mask) | (static_cast<uint32_t>(clut.start) << 4)) + clut.level_offset;
    if (clut.format == 3) {
        i &= 0xFFu;
        return i * 4u + 4u <= clut.size ? le32(clut.data + i * 4u) : 0u;
    }
    i &= 0x1FFu;
    return i * 2u + 2u <= clut.size ? expand16(le16(clut.data + i * 2u), clut.format) : 0u;
}

void unswizzle_texture(const uint8_t* swz, uint8_t* lin, uint32_t row_bytes, uint32_t height) {
    const uint32_t pitch = swizzle_pitch(row_bytes);
    const uint32_t blocks = pitch / 16u;
    for (uint32_t y = 0; y < height; ++y)
        for (uint32_t bx = 0; bx < blocks; ++bx)
            std::memcpy(lin + y * pitch + bx * 16u, swz + ((y / 8u) * blocks + bx) * 128u + (y % 8u) * 16u, 16);
}

void swizzle_texture(const uint8_t* lin, uint8_t* swz, uint32_t row_bytes, uint32_t height) {
    const uint32_t pitch = swizzle_pitch(row_bytes);
    const uint32_t blocks = pitch / 16u;
    for (uint32_t y = 0; y < height; ++y)
        for (uint32_t bx = 0; bx < blocks; ++bx)
            std::memcpy(swz + ((y / 8u) * blocks + bx) * 128u + (y % 8u) * 16u, lin + y * pitch + bx * 16u, 16);
}

bool decode_texture_level(TexFormat format, bool swizzled, const uint8_t* src, uint32_t width,
                          uint32_t height, uint32_t buffer_width, const ClutDesc* clut, uint32_t* out) {
    if (is_clut(format) && (clut == nullptr || clut->data == nullptr)) return false;
    if (!is_valid(format)) {  // formats 11..15 sample as texel 0
        std::fill(out, out + static_cast<size_t>(width) * height, 0u);
        return true;
    }
    if (is_dxt(format)) {
        const uint32_t block_bytes = format == TexFormat::Dxt1 ? 8u : 16u;
        const uint32_t blocks_per_row = std::max(buffer_width / 4u, 1u);
        uint32_t texels[16];
        for (uint32_t by = 0; by * 4u < height; ++by) {
            for (uint32_t bx = 0; bx * 4u < width && bx < blocks_per_row; ++bx) {
                decode_dxt_block(format, src + (by * blocks_per_row + bx) * block_bytes, texels);
                for (uint32_t y = 0; y < 4 && by * 4 + y < height; ++y)
                    for (uint32_t x = 0; x < 4 && bx * 4 + x < width; ++x)
                        out[(by * 4 + y) * width + bx * 4 + x] = texels[y * 4 + x];
            }
        }
        return true;
    }

    const uint32_t row_bytes = (buffer_width * texel_bits(format) + 7u) / 8u;
    uint32_t pitch = row_bytes;
    std::vector<uint8_t> linear;
    if (swizzled) {
        pitch = swizzle_pitch(row_bytes);
        linear.resize(static_cast<size_t>(pitch) * height);
        unswizzle_texture(src, linear.data(), row_bytes, height);
        src = linear.data();
    }
    for (uint32_t y = 0; y < height; ++y) {
        const uint8_t* row = src + static_cast<size_t>(y) * pitch;
        uint32_t* dst = out + static_cast<size_t>(y) * width;
        for (uint32_t x = 0; x < width; ++x) {
            switch (format) {
            case TexFormat::Rgb565:
            case TexFormat::Rgba5551:
            case TexFormat::Rgba4444:
                dst[x] = expand16(le16(row + 2 * x), static_cast<uint32_t>(format));
                break;
            case TexFormat::Rgba8888: dst[x] = le32(row + 4 * x); break;
            case TexFormat::Clut4: dst[x] = clut_lookup(*clut, (row[x / 2] >> ((x & 1u) * 4u)) & 15u); break;
            case TexFormat::Clut8: dst[x] = clut_lookup(*clut, row[x]); break;
            case TexFormat::Clut16: dst[x] = clut_lookup(*clut, le16(row + 2 * x)); break;
            case TexFormat::Clut32: dst[x] = clut_lookup(*clut, le32(row + 4 * x)); break;
            default: return false;
            }
        }
    }
    return true;
}

// ---------------------------------------------------------------------------

namespace {
constexpr uint32_t kStillFrames = 15;  // a film's buffer keeps a frame for up to six
}

TextureCache::TextureCache(const GuestView& guest) : guest_(guest) {
    if (const char* dir = std::getenv("GT_HD_DUMP"); dir != nullptr && *dir != '\0') dump_ = std::make_unique<PictureDump>(dir);
}

// What a bind draws with: the drawing or the pack's picture once it is there, else the game's.
TextureHandle TextureCache::shown(const Entry& e, const CommandWords& cmd, GeBackend& backend) {
    if (hd_ == nullptr) return e.handle;
    HdTextures::Item* item = e.hd;
    TextureHandle hd = kNoTexture;
    // A mod's picture goes before our drawing; while it loads, the game's own is seen.
    if (e.drawing != nullptr && (item == nullptr || !HdTextures::mod(*item)) && (hd_->show_drawings || HdTextures::own(*e.drawing))) {
        // A draw that ignores alpha shows the colour of clear pixels, which only the original knows.
        hd = hd_->use(*e.drawing, backend);
        if (hd == kNoTexture || (cmd[0xC9] & 0x100u) != 0 || HdTextures::opaque(*e.drawing)) item = e.drawing;
    }
    if (item != e.drawing) hd = item != nullptr ? hd_->use(*item, backend) : kNoTexture;
    hd_->count(hd != kNoTexture ? item : nullptr);
    return hd != kNoTexture ? hd : e.handle;
}

void TextureCache::load_clut(const CommandWords& cmd) {
    const uint32_t addr = (d24(cmd[0xB0]) & 0x00FFFFF0u) | ((d24(cmd[0xB1]) << 8) & 0x0F000000u);
    const uint32_t bytes = std::min<uint32_t>((d24(cmd[0xC4]) & 0x3Fu) * 32u, 1024u);
    if (bytes == 0) return;
    if (const uint8_t* p = guest_.ptr(addr, bytes)) {
        std::memcpy(clut_.data(), p, bytes);
        clut_bytes_ = bytes;
        ++epoch_;
        clut_hash_ = hash_bytes(clut_.data(), clut_.size());
    }
}

void TextureCache::invalidate(uint32_t addr, uint32_t len) {
    const uint32_t lo = addr & 0x1FFFFFFFu;
    ++epoch_;
    writes_.push_back({lo, lo + len});
}

void TextureCache::next_frame() {
    ++frame_;
    ++epoch_;
    writes_.clear();
    if (hd_ != nullptr) hd_->next_frame();
}

void TextureCache::clear(GeBackend& backend) {
    for (auto& [key, e] : entries_)
        if (e.handle != kNoTexture) backend.release_texture(e.handle);
    entries_.clear();
    if (hd_ != nullptr) hd_->clear(backend);
    ++epoch_;
}

TextureHandle TextureCache::bind(const CommandWords& cmd, GeBackend& backend) {
    if (swept_frame_ != frame_) {
        swept_frame_ = frame_;
        for (auto it = entries_.begin(); it != entries_.end();) {
            if (it->second.used_frame + 120u < frame_) {
                if (it->second.handle != kNoTexture) backend.release_texture(it->second.handle);
                it = entries_.erase(it);
            } else {
                ++it;
            }
        }
    }

    const uint32_t mode = d24(cmd[0xC2]);
    const bool swizzled = (mode & 1u) != 0;
    const uint32_t levels = std::min<uint32_t>(((mode >> 16) & 7u) + 1u, 8u);
    const auto format = static_cast<TexFormat>(d24(cmd[0xC3]) & 0xFu);
    const bool clut = is_clut(format);
    const bool clut_per_level = (mode & 0x100u) != 0;
    const uint32_t clut_word = d24(cmd[0xC5]);

    struct Level {
        const uint8_t* src;
        uint32_t addr, bytes, width, height, bufw;
    };
    std::array<Level, 8> lv{};
    uint32_t count = 0;
    uint64_t key = mix(static_cast<uint64_t>(format) | (static_cast<uint64_t>(mode) << 8), levels);
    if (clut) key = mix(mix(key, clut_word), clut_hash_);
    for (uint32_t n = 0; n < levels; ++n) {
        const uint32_t tbw = d24(cmd[0xA8 + n]);
        const uint32_t size = d24(cmd[0xB8 + n]);
        Level& l = lv[n];
        l.addr = (d24(cmd[0xA0 + n]) & 0x00FFFFF0u) | ((tbw << 8) & 0x0F000000u);
        l.bufw = effective_bufw(format, tbw);
        // shortcut: sizes above 512 decode as 512 (the sampler wraps/clamps at 511); exact
        // hardware behaviour for exponents > 9 is unverified.
        l.width = 1u << std::min<uint32_t>(size & 0xFu, 9u);
        l.height = 1u << std::min<uint32_t>((size >> 8) & 0xFu, 9u);
        l.bytes = texture_level_bytes(format, l.bufw, l.height, swizzled);
        l.src = guest_.ptr(l.addr, l.bytes);
        if (l.src == nullptr) break;
        key = mix(mix(key, l.addr), static_cast<uint64_t>(l.bufw) | (static_cast<uint64_t>(size) << 16));
        ++count;
    }
    if (count == 0) return kNoTexture;

    auto [it, inserted] = entries_.try_emplace(key);
    Entry& e = it->second;
    e.used_frame = frame_;
    const bool checked = !inserted && e.checked_frame == frame_ &&
                         std::none_of(writes_.begin() + e.checked_writes, writes_.end(),
                                      [&](const Range& w) { return e.addr_lo < w.hi && w.lo < e.addr_hi; });
    e.checked_writes = static_cast<uint32_t>(writes_.size());
    if (checked) return shown(e, cmd, backend);

    uint64_t data_hash = 0xCBF29CE484222325ull;
    for (uint32_t n = 0; n < count; ++n) data_hash = hash_bytes(lv[n].src, lv[n].bytes, data_hash);
    e.checked_frame = frame_;
    if (!inserted && data_hash == e.data_hash) {  // written to, often with the same bytes
        // A film's frames go through a few textures that change all the time: they are no pictures to replace. One that
        // keeps its bytes for a moment is.
        if (dump_ != nullptr && !e.dumped && frame_ - e.changed_frame >= kStillFrames) {
            const Level& l = lv[0];
            PictureDump::Job job{std::vector<uint32_t>(static_cast<size_t>(l.width) * l.height), l.width, l.height, {}, 0, 0};
            const ClutDesc desc = ClutDesc::from_word(clut_word, clut_.data(), static_cast<uint32_t>(clut_.size()));
            decode_texture_level(format, swizzled, l.src, l.width, l.height, l.bufw, &desc, job.rgba.data());
            if (clut) job.clut.assign(clut_.data(), clut_.data() + clut_bytes_), job.clut_word = clut_word, job.format = static_cast<uint32_t>(format);
            e.dumped = dump_->add(std::move(job));
        }
        return shown(e, cmd, backend);
    }
    e.changed_frame = frame_;
    e.dumped = false;

    const ClutDesc clut_desc = ClutDesc::from_word(clut_word, clut_.data(), static_cast<uint32_t>(clut_.size()));
    HdTextures::Item* letter = nullptr;
    if (hd_ != nullptr && format == TexFormat::Clut4 && !swizzled) {
        std::array<uint32_t, 16> colours;
        for (uint32_t i = 0; i < 16; ++i) colours[i] = clut_lookup(clut_desc, i);
        letter = hd_->find_letter(lv[0].src, lv[0].bufw / 2, lv[0].width, lv[0].height, colours.data());
        // All text goes through one texture whose bytes change with each letter: with ours at hand, those are not decoded.
        if (letter != nullptr && hd_->show_drawings && (cmd[0xC9] & 0x100u) != 0 && !inserted) {
            if (const TextureHandle ours = hd_->use(*letter, backend); ours != kNoTexture) {
                e.checked_frame = 0;  // `e` still stands for the bytes it was decoded from
                hd_->count(letter);
                return ours;
            }
        }
    }
    size_t total = 0;
    for (uint32_t n = 0; n < count; ++n) total += static_cast<size_t>(lv[n].width) * lv[n].height;
    scratch_.resize(total);
    std::array<TextureLevel, 8> up{};
    size_t offset = 0;
    e.addr_lo = 0xFFFFFFFFu;
    e.addr_hi = 0;
    for (uint32_t n = 0; n < count; ++n) {
        const Level& l = lv[n];
        ClutDesc level_clut = clut_desc;
        if (clut_per_level) {  // separate CLUTs per mip level (TEXMODE bit 8)
            if (format == TexFormat::Clut4) level_clut.level_offset = static_cast<uint16_t>(16u * n);
            else if (format == TexFormat::Clut8 && clut_desc.format != 3) level_clut.level_offset = static_cast<uint16_t>((n & 1u) * 256u);
        }
        decode_texture_level(format, swizzled, l.src, l.width, l.height, l.bufw, &level_clut, scratch_.data() + offset);
        up[n] = {reinterpret_cast<const uint8_t*>(scratch_.data() + offset), l.width, l.height};
        offset += static_cast<size_t>(l.width) * l.height;
        e.addr_lo = std::min(e.addr_lo, l.addr);
        e.addr_hi = std::max(e.addr_hi, l.addr + l.bytes);
    }
    // Some menu pictures have a part nobody sees that is new in each frame. A mod replaces them by their palette.
    if (dump_ != nullptr && clut && !inserted && letter == nullptr) {
        const uint32_t w = lv[0].width, h = lv[0].height;
        const uint64_t own = mix(mix(clut_hash_, clut_word), uint64_t{w} << 32 | h);
        if (!dumped_changing_.contains(own) &&
            dump_->add({{scratch_.begin(), scratch_.begin() + static_cast<ptrdiff_t>(size_t{w} * h)}, w, h,
                        {clut_.data(), clut_.data() + clut_bytes_}, clut_word, static_cast<uint32_t>(format), true}))
            dumped_changing_.insert(own);
    }
    if (e.handle != kNoTexture) backend.release_texture(e.handle);
    TextureUpload upload;
    upload.levels = up.data();
    upload.level_count = count;
    upload.psp_format = static_cast<uint8_t>(format);
    upload.psp_address = lv[0].addr;
    if (clut) upload.clut = clut_.data(), upload.clut_bytes = clut_bytes_, upload.clut_word = clut_word;
    e.handle = backend.upload_texture(upload);
    e.data_hash = data_hash;
    e.drawing = e.hd = nullptr;
    if (hd_ != nullptr) {  // by the first level: what a pack's picture replaces
        const std::string name = texture_key(scratch_.data(), lv[0].width, lv[0].height);
        // A picture made for this texture alone comes before one for its palette.
        const std::string palette = clut ? palette_key(clut_.data(), clut_bytes_, clut_word) : std::string();
        const std::string sized = clut ? palette + '-' + std::to_string(lv[0].width) + 'x' + std::to_string(lv[0].height) : std::string();
        const Level& l = lv[0];
        e.drawing = letter != nullptr ? letter : hd_->find_drawing(scratch_.data(), l.width, l.height);
        e.hd = hd_->find(name, sized);
    }
    return shown(e, cmd, backend);
}

} // namespace gt::ge
