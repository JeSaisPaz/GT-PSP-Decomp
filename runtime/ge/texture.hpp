// GT native runtime: PSP GE texture decoding (all formats -> RGBA8888) and the
// decoded-texture cache that feeds GeBackend::upload_texture().
// MIT licensed; see THIRD_PARTY.md / LICENSE. Own code; format facts from the
// Library.
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "core/guest.hpp"
#include "ge/backend.hpp"
#include "ge/hdtex.hpp"

namespace gt::ge {

using CommandWords = std::array<uint32_t, 256>;

// TEXFORMAT (0xC3) low nibble.
enum class TexFormat : uint8_t {
    Rgb565 = 0,
    Rgba5551 = 1,
    Rgba4444 = 2,
    Rgba8888 = 3,
    Clut4 = 4,
    Clut8 = 5,
    Clut16 = 6,
    Clut32 = 7,
    Dxt1 = 8,
    Dxt3 = 9,
    Dxt5 = 10,
};

// CLUT state: the loaded CLUT bytes plus the CLUTFORMAT (0xC5) fields.
struct ClutDesc {
    const uint8_t* data = nullptr;  // CLUT cache contents (up to 1024 bytes)
    uint32_t size = 0;              // bytes valid at data
    uint8_t format = 3;             // 0 565, 1 5551, 2 4444, 3 8888
    uint8_t shift = 0;              // bits 2..6
    uint8_t mask = 0xFF;            // bits 8..15
    uint8_t start = 0;              // bits 16..20 (index |= start << 4)
    uint16_t level_offset = 0;      // per-mip CLUT offset in entries (TEXMODE bit 8)

    static ClutDesc from_word(uint32_t clutformat_data, const uint8_t* data, uint32_t size);
};

// Bits per texel of a format (DXT: 4 for DXT1, 8 for DXT3/5; 0 for 11..15).
uint32_t texel_bits(TexFormat format);

// Bytes the GE reads for one level (linear or swizzled; DXT ignores swizzle).
uint32_t texture_level_bytes(TexFormat format, uint32_t buffer_width, uint32_t height, bool swizzled);

// Applies the CLUT index transform and returns the RGBA8888 colour.
uint32_t clut_lookup(const ClutDesc& clut, uint32_t index);

// Expands a 16-bit texel/CLUT entry (565/5551/4444) to RGBA8888 (R low byte).
uint32_t expand16(uint16_t texel, uint32_t format);

// Decodes one level into out (width*height RGBA8888 words, top row first).
// src must hold texture_level_bytes() bytes. clut is required for CLUT formats.
// Formats 11..15 decode as transparent black. Returns false if a CLUT format
// has no CLUT.
bool decode_texture_level(TexFormat format, bool swizzled, const uint8_t* src, uint32_t width,
                          uint32_t height, uint32_t buffer_width, const ClutDesc* clut, uint32_t* out);

// Converts linear texel bytes (row pitch = buffer_width * bpp) to the GE's
// swizzled layout and back. Used by tests and tools.
void swizzle_texture(const uint8_t* linear, uint8_t* swizzled, uint32_t row_bytes, uint32_t height);
void unswizzle_texture(const uint8_t* swizzled, uint8_t* linear, uint32_t row_bytes, uint32_t height);

// Of the bytes; also names a texture for an HD pack (texture_key).
uint64_t hash_bytes(const uint8_t* p, size_t n, uint64_t h = 0xCBF29CE484222325ull);

// Decoded-texture cache. Keyed by (address, format, size, buffer width,
// swizzle, levels, CLUT hash); entries re-hash their source bytes once per
// frame (next_frame) and re-decode when invalidate() covers them.
class TextureCache {
public:
    explicit TextureCache(const GuestView& guest);

    // LOADCLUT (0xC4): snapshot CLUT bytes from CLUTADDR (0xB0/0xB1).
    void load_clut(const CommandWords& cmd);
    // Returns the backend handle for the current texture registers
    // (kNoTexture if the texture cannot be read).
    TextureHandle bind(const CommandWords& cmd, GeBackend& backend);
    void invalidate(uint32_t addr, uint32_t len);
    void next_frame();
    void clear(GeBackend& backend);
    // Null (the default): the game's textures only.
    void set_hd(HdTextures* hd) { hd_ = hd; }
    void no_dump() { dump_.reset(); }
    // Changes when a bind() with unchanged registers could return another texture.
    uint64_t epoch() const { return epoch_; }

    const uint8_t* clut_data() const { return clut_.data(); }
    size_t size() const { return entries_.size(); }

private:
    struct Entry {
        TextureHandle handle = kNoTexture;
        uint32_t addr_lo = 0, addr_hi = 0;  // source byte range over all levels
        uint64_t data_hash = 0;
        uint32_t checked_frame = 0;
        uint32_t checked_writes = 0;  // of writes_, in checked_frame
        uint32_t used_frame = 0;
        uint32_t changed_frame = 0;  // since when it holds these bytes, for the dump
        bool dumped = false;
        HdTextures::Item* drawing = nullptr;  // ours for it, when there is one
        HdTextures::Item* hd = nullptr;       // the pack's
    };
    struct Range {
        uint32_t lo, hi;
    };

    TextureHandle shown(const Entry& e, const CommandWords& cmd, GeBackend& backend);

    const GuestView& guest_;
    HdTextures* hd_ = nullptr;
    std::unique_ptr<PictureDump> dump_;  // GT_HD_DUMP
    std::unordered_set<uint64_t> dumped_changing_;  // palette and size of those
    std::array<uint8_t, 1024> clut_{};
    uint64_t clut_hash_ = 0;
    uint32_t clut_bytes_ = 0;  // of the last load
    uint32_t frame_ = 1;
    uint64_t epoch_ = 0;
    uint32_t swept_frame_ = 0;
    std::unordered_map<uint64_t, Entry> entries_;
    std::vector<Range> writes_;  // of this frame; every entry is checked again in the next one
    std::vector<uint32_t> scratch_;
};

} // namespace gt::ge
