// MIT. Clean-room PGF font parser and glyph rasteriser for the PSP font HLE
// (sceFontOpen / sceFontGetCharInfo / sceFontGetFontInfo / sceFontGetCharGlyphImage(_Clip)).
// Format facts are from the public PGF format description; drawing behaviour is
// matched against reference captures from the real PSP sceLibFont.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace gt::hle::font {

// ABI mirrors of the PSP SDK font structures (pspfont.h, little-endian).
struct Style {  // SceFontStyle, 0xA8 bytes
  float width;
  float height;
  float x_resolution;
  float y_resolution;
  float weight;
  uint16_t family;
  uint16_t style;
  uint16_t sub_style;
  uint16_t language;
  uint16_t region;
  uint16_t country;
  uint8_t font_name[64];
  uint8_t file_name[64];
  uint32_t extra;
  uint32_t expiration;
};
static_assert(sizeof(Style) == 0xA8);

struct CharMetrics {  // SceFontCharacterData, 40 bytes
  int32_t width;
  int32_t height;
  int32_t top;
  int32_t bottom;
  int32_t shift_x;
  int32_t shift_y;
  int32_t shift_vert_x;
  int32_t shift_vert_y;
  int32_t h_shift;
  int32_t v_shift;
};
static_assert(sizeof(CharMetrics) == 40);

struct CharMetricsFloat {  // SceFontCharacterDataFloat, 40 bytes
  float width;
  float height;
  float top;
  float bottom;
  float shift_x;
  float shift_y;
  float shift_vert_x;
  float shift_vert_y;
  float h_shift;
  float v_shift;
};
static_assert(sizeof(CharMetricsFloat) == 40);

struct FontInfo {  // SceFontInfo, 0x108 bytes
  CharMetrics max_fixed;
  CharMetricsFloat max_float;
  uint16_t max_width;
  uint16_t max_height;
  uint32_t characters;
  uint32_t sub_characters;
  Style font_style;
  uint8_t depth;
  uint8_t unknown[3];
};
static_assert(sizeof(FontInfo) == 0x108);

struct CharInfo {  // SceFontCharacterInfo, 0x3C bytes
  uint32_t width;
  uint32_t height;
  int32_t x;
  int32_t y;
  CharMetrics data;
  uint8_t unknown[4];
};
static_assert(sizeof(CharInfo) == 0x3C);

// Destination image buffer description (SceFontImageBuffer without the data pointer).
struct GlyphImage {
  uint32_t pixel_format;  // 0 L4, 1 R4, 2 8-bit, 3 24-bit, 4 32-bit
  int32_t x;              // pen position, 26.6 fixed point
  int32_t y;
  uint16_t width;         // destination buffer size in pixels
  uint16_t height;
  uint16_t bytes_per_line;
  uint16_t unknown;
};
static_assert(sizeof(GlyphImage) == 20);

enum PixelFormat : uint32_t {
  kPixelL4 = 0,
  kPixelR4 = 1,
  kPixel8 = 2,
  kPixel24 = 3,
  kPixel32 = 4,
};

// Raw glyph bitmap shape, before placement or scaling.
struct GlyphDims {
  uint32_t width;
  uint32_t height;
  int32_t left;
  int32_t top;
  uint32_t row_order;  // 1 horizontal rows, 2 vertical columns, 3 composite
};

class PgfFont {
 public:
  // Parse and fully validate a PGF image. Returns null on malformed input.
  static std::unique_ptr<PgfFont> parse(std::vector<uint8_t> data, std::string file_name);

  const std::string& file_name() const { return file_name_; }
  size_t file_size() const { return data_.size(); }

  // Raw header facts.
  int32_t revision() const { return revision_; }
  uint32_t char_map_length() const { return char_map_length_; }
  uint32_t glyph_count() const { return glyph_count_; }
  uint32_t first_glyph() const { return first_glyph_; }
  uint32_t last_glyph() const { return last_glyph_; }
  uint32_t shadow_map_length() const { return shadow_map_length_; }
  uint32_t max_glyph_width() const { return max_glyph_width_; }
  uint32_t max_glyph_height() const { return max_glyph_height_; }
  float source_bpp() const { return static_cast<float>(bpp_); }

  // Fills the PGF-derived fields of SceFontInfo (max_fixed, max_float, dims,
  // counts, style text/float fields, depth). Registry style fields (family,
  // style, language, ...) are filled by Library.
  void fill_font_info(FontInfo& info) const;

  bool has_char(uint16_t code) const;
  // Looks up `code`, falling back to `alt_code` when the primary is missing
  // (PSP behaviour; see reference recording). Returns false if no glyph.
  bool get_char_info(uint16_t code, uint16_t alt_code, CharInfo& out) const;

  // Memory libfont asks the game for, in call order (LIBFONT.PRX; measured in work/font-ref/alloc.log).
  // Mode-0 open: four metric tables, shadow map, two revision-3 tables, character map, glyph pointers.
  std::vector<uint32_t> open_table_sizes() const;
  // Loading one glyph: its compressed data, then its width * height bitmap. With `parts`, the components of a
  // composite glyph follow it, as when it is drawn. Empty when no glyph is loaded.
  std::vector<std::pair<uint32_t, uint32_t>> glyph_buffer_sizes(uint16_t code, uint16_t alt_code,
                                                                bool parts) const;

  // Returns the raw bitmap dimensions of the resolved glyph.
  bool glyph_dims(uint16_t code, uint16_t alt_code, GlyphDims& out) const;

  // Writes the clipped glyph into host memory `buffer` (size `buffer_size`)
  // described by `image`. `clip_*` is the clip rectangle in destination
  // buffer coordinates. `buffer` is the host copy of guest buffer_ptr.
  bool draw_glyph(uint16_t code, uint16_t alt_code, const GlyphImage& image,
                  uint8_t* buffer, size_t buffer_size, int clip_x, int clip_y,
                  int clip_width, int clip_height) const;

  // Convenience wrapper for sceFontGetCharGlyphImage (no explicit clip rect).
  bool draw_glyph(uint16_t code, uint16_t alt_code, const GlyphImage& image,
                  uint8_t* buffer, size_t buffer_size) const;

  // Internal access for Library / tests.
  struct Impl;

 private:
  PgfFont() = default;
  struct ParsedGlyph;
  bool parse_glyph(uint32_t gid, ParsedGlyph& g) const;
  bool char_map_lookup(uint16_t code, uint32_t& gid) const;
  bool resolve_glyph(uint16_t code, uint16_t alt_code, ParsedGlyph& g) const;

  std::vector<uint8_t> data_;
  std::string file_name_;

  int32_t revision_ = 0;
  uint32_t char_map_length_ = 0;
  uint32_t glyph_count_ = 0;
  uint32_t heap_offset_ = 0;  // 0 or, in our fonts, where the PSP font's memory requests are (tools/fonts/make_pgf.py)
  uint32_t first_glyph_ = 0;
  uint32_t last_glyph_ = 0;
  uint32_t shadow_map_length_ = 0;
  uint32_t max_glyph_width_ = 0;
  uint32_t max_glyph_height_ = 0;
  uint32_t bpp_ = 0;

  uint32_t char_map_bpe_ = 0;
  uint32_t pointer_bpe_ = 0;
  uint32_t char_map_offset_ = 0;
  uint32_t pointer_offset_ = 0;
  uint32_t glyph_data_offset_ = 0;
  uint32_t dim_table_offset_ = 0;
  uint32_t xadj_table_offset_ = 0;
  uint32_t yadj_table_offset_ = 0;
  uint32_t adv_table_offset_ = 0;
  uint32_t dim_table_count_ = 0;
  uint32_t xadj_table_count_ = 0;
  uint32_t yadj_table_count_ = 0;
  uint32_t adv_table_count_ = 0;
  std::vector<std::pair<uint16_t, uint16_t>> charmap_ranges_;
  // Header metrics (26.6 raw values, in SceFontInfo order).
  int32_t metrics_[10] = {};
  uint32_t h_size_ = 0;
  uint32_t v_size_ = 0;
  uint32_t h_resolution_ = 0;
  uint32_t v_resolution_ = 0;
  uint8_t font_name_[64] = {};
  uint8_t font_type_[64] = {};
};

// Internal font registry (the PSP firmware flash0:/font set, in libfont's order).
struct FontEntry {
  std::string file_name;
  uint32_t file_size = 0;
  Style style;                     // as reported by the firmware font list
  std::unique_ptr<PgfFont> font;
};

class Library {
 public:
  // Loads the firmware font set from `font_dir` (the user's own PSP dump of
  // flash0:/font/*.pgf). Returns null if no usable font is found.
  static std::unique_ptr<Library> load(const std::filesystem::path& font_dir,
                                       std::string* error = nullptr);

  int count() const { return static_cast<int>(entries_.size()); }
  const FontEntry& entry(int index) const { return entries_[index]; }
  const PgfFont& font(int index) const { return *entries_[index].font; }
  const Style& style(int index) const { return entries_[index].style; }
  FontInfo font_info(int index) const;

  // Returns the firmware internal font index for the requested style (the
  // value sceFontFindOptimumFont returns: 1-based into the font list, 0 none).
  int find_optimum(const Style& requested) const;

 private:
  std::vector<FontEntry> entries_;
};

}  // namespace gt::hle::font
