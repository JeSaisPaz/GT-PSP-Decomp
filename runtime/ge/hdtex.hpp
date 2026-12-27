// GT native runtime: HD textures. A texture the game loads is replaced by one of the game's own drawings
// (assets/hdart, SVG, drawn at the size they have on screen), else by a picture of the player's pack (a zip or a
// folder of PNG files) when the table names one for it. The tables hold names and hashes only; the pack is never
// part of the game. MIT licensed; own code.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "ge/backend.hpp"

namespace gt::ge {

// The name a decoded texture has in the table and in a dump: "<W>x<H>-<16 hex digits>", from its RGBA8888 pixels.
std::string texture_key(const uint32_t* rgba, uint32_t width, uint32_t height);
bool write_png(const std::filesystem::path& path, const uint32_t* rgba, uint32_t width, uint32_t height);
// The name a palette has: "p-<16 hex digits of the bytes the game loaded>-<CLUT format word>". In the table it is
// followed by "-<W>x<H>", the size of the texture drawn with it: the pack has a picture per palette and size.
std::string palette_key(const uint8_t* clut, size_t bytes, uint32_t clut_word);
// A dumped palette: CLUT format word, texture format, byte count (all 32-bit little endian), then the bytes.
void write_palette(const std::filesystem::path& path, uint32_t clut_word, uint32_t format, const uint8_t* clut, uint32_t bytes);

struct Picture {
    uint32_t width = 0, height = 0;
    std::vector<uint32_t> rgba;  // R in the low byte, top row first
};
// Sides must be powers of two up to 2048, not interlaced. False and *error when the file is damaged or not that.
bool decode_png(std::span<const uint8_t> file, Picture& out, std::string* error, bool power_of_two = true);

// A letter the font code wrote into memory of the game (hle/libfont.cpp), four bits per pixel.
struct WrittenLetter {
    uint32_t stride, height;           // the buffer; two pixels per byte
    std::string_view font;             // "ltn0"
    uint16_t code;
    float x, y;                        // where the letter's bitmap lies in the buffer, in pixels
    uint32_t width, rows;              // the bitmap's size
};

// A picture the program put into the game itself (mod/pictures.hpp): a PNG with sides of any size up to 2048, for the
// game's texture `key` (texture_key) of width x height.
struct OwnPicture {
    std::string key;
    uint32_t width = 0, height = 0;
    std::shared_ptr<const std::vector<uint8_t>> png;
};

// Draws an SVG and its mip levels, down to 1x1, one after the other: gt_hdart_draw() of rust/hdart.
using DrawSvg = bool (*)(const uint8_t* svg, size_t svg_len, uint32_t width, uint32_t height, uint8_t* out, size_t out_len);

// The files of hdart.zip by name, "letters/ltn0/U+0041.svg": an outline in 1/64 pixels from the pen's place.
class Drawings {
public:
    explicit Drawings(const std::filesystem::path& zip);  // without the file it is empty
    ~Drawings();
    std::string read(const std::string& name) const;  // "" when it is not there

private:
    struct Files;
    std::unique_ptr<Files> d_;
};

// The render thread calls everything here; pictures are read, decoded and drawn on threads of its own.
class HdTextures {
public:
    struct Options {
        size_t budget = size_t{768} << 20;       // bytes of HD textures the backend holds at most
        size_t frame_upload = size_t{6} << 20;   // bytes handed to the backend in one game frame (one larger picture passes)
        double frame_ms = 2;                     // and the time after which no other is handed over in it
        unsigned threads = 0;                    // 0: by the machine
        std::filesystem::path drawings;          // hdart.zip (rust/hdart, hdart-pack); empty: none
        DrawSvg draw = nullptr;
        uint32_t scale = 1;                      // pixels drawn for one of the PSP's
        std::vector<OwnPicture> pictures;        // shown whatever show_drawings says
    };
    struct Stats {
        uint64_t binds = 0, replaced = 0;  // textures bound for drawing; of them, from the pack
        uint64_t drawn = 0, letters = 0;   // of them, our drawings and our letters
        uint32_t pictures = 0, named = 0;  // in the pack; of the table's names, those the pack has
        uint32_t drawings = 0, outlines = 0;  // pictures of the game we have a drawing for, letters
        double max_make_ms = 0;               // the longest a picture took to decode or draw, and which
        std::string slowest;
        uint32_t max_wait = 0;                // the most frames one was asked for before it was there
        uint32_t uploads = 0, evictions = 0, failed = 0;
        size_t resident = 0, peak = 0;
        double max_upload_ms = 0;  // the most one game frame spent handing pictures to the backend
    };
    struct Item;

    // table: lines "<key> <picture name without .png>", '#' starts a comment. An empty pack is none. Null without
    // anything to show; *error says what could not be opened, also when the rest was.
    static std::unique_ptr<HdTextures> open(const std::filesystem::path& pack, std::string_view table,
                                            const Options& options, std::string* error);
    ~HdTextures();
    bool show_drawings = true;  // may change at any time

    // Null when the pack has nothing for this texture.
    Item* find(const std::string& key);
    // Our drawing for the picture at the top left of a decoded texture. Pictures the game pads to a power of two are
    // known by what they show, not by what lies behind them in memory.
    Item* find_drawing(const uint32_t* rgba, uint32_t width, uint32_t height);
    void wrote_letter(const WrittenLetter& letter, const uint8_t* bytes);
    // Our letter for a 4-bit texture that has such a buffer at its top left: the game copies each letter to one place
    // before it draws it. `colours` are the texture's 16 colours.
    Item* find_letter(const uint8_t* bytes, uint32_t pitch, uint32_t width, uint32_t height, const uint32_t* colours);
    // False when `item` has clear pixels: a draw that ignores alpha would show what colour the original has there.
    static bool opaque(const Item& item);
    static bool own(const Item& item);  // an OwnPicture
    // The HD texture, or kNoTexture while it is not there yet: the caller draws the game's own.
    TextureHandle use(Item& item, GeBackend& backend);
    void count(const Item* shown);  // null: the game's own
    void next_frame();
    void clear(GeBackend& backend);
    Stats stats() const;

private:
    struct Impl;
    explicit HdTextures(std::unique_ptr<Impl> impl);
    std::unique_ptr<Impl> d_;
};

// The table built into the game, or the file GT_HD_MAP names.
std::string hd_table();

} // namespace gt::ge
