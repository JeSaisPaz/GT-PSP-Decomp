// MIT. Clean-room PGF font parser and glyph rasteriser.
#include "hle/font/font.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

namespace gt::hle::font {
namespace {

constexpr uint32_t kHeaderSizeMin = 392;
constexpr uint32_t kHeaderSizeRev3 = 412;
constexpr size_t kMaxFileSize = 16u * 1024u * 1024u;
constexpr uint32_t kMaxCount = 1048576;

uint16_t le16(const uint8_t* p) {
  return static_cast<uint16_t>(p[0] | (p[1] << 8));
}
uint32_t le32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}
int32_t les32(const uint8_t* p) { return static_cast<int32_t>(le32(p)); }

bool read_range(size_t total, uint64_t off, uint64_t len) {
  return off <= total && len <= total - off;
}

// Low-bit-first bit field reader as used by the PGF character map, pointer
// table and glyph record prefix.
bool read_bits(const uint8_t* data, size_t data_size, uint64_t bit_pos, unsigned bits,
               uint64_t& out) {
  if (bits > 64) return false;
  uint64_t byte_pos = bit_pos >> 3;
  unsigned bit_in_byte = static_cast<unsigned>(bit_pos & 7);
  uint64_t need_bits = static_cast<uint64_t>(bits) + bit_in_byte;
  uint64_t need_bytes = (need_bits + 7) >> 3;
  if (need_bytes > 8 || !read_range(data_size, byte_pos, need_bytes)) return false;
  uint64_t v = 0;
  for (unsigned i = 0; i < need_bytes; ++i)
    v |= static_cast<uint64_t>(data[byte_pos + i]) << (8 * i);
  v >>= bit_in_byte;
  if (bits < 64) v &= (uint64_t{1} << bits) - 1;
  out = v;
  return true;
}

int32_t sign_extend_7(uint32_t v) {
  v &= 0x7f;
  return v >= 64 ? static_cast<int32_t>(v) - 128 : static_cast<int32_t>(v);
}

uint32_t round_up(uint64_t n, uint32_t unit) {
  if (unit == 0) return 0;
  uint64_t r = (n + unit - 1) / unit * unit;
  if (r > std::numeric_limits<uint32_t>::max()) return 0xffffffffu;
  return static_cast<uint32_t>(r);
}

}  // namespace

struct PgfFont::ParsedGlyph {
  uint32_t gid = 0;
  uint32_t record_offset = 0;      // relative to glyph_data_offset_
  uint32_t bitmap_offset = 0;      // absolute file offset
  uint32_t record_bytes = 0;       // fixed prefix + metric groups
  uint32_t field_len = 0;          // bits 0..13 (shadow distance / record length)
  uint16_t width = 0;
  uint16_t height = 0;
  int32_t left = 0;                // signed 7-bit horizontal bitmap adjustment
  int32_t top = 0;                 // signed 7-bit vertical bitmap adjustment
  uint8_t row_order = 0;           // 1 rows, 2 columns, 3 composite
  uint16_t shadow_id = 0;
  uint16_t shadow_flags = 0;
  int32_t dim[2] = {};
  int32_t xadj[2] = {};
  int32_t yadj[2] = {};
  int32_t adv[2] = {};
  uint16_t shadow_row_order = 0;
};

std::unique_ptr<PgfFont> PgfFont::parse(std::vector<uint8_t> data, std::string file_name) {
  if (data.size() < kHeaderSizeMin || data.size() > kMaxFileSize) return nullptr;
  const uint8_t* d = data.data();
  if (le16(d + 0x00) != 0) return nullptr;
  const uint16_t header_size = le16(d + 0x02);
  if (header_size != kHeaderSizeMin && header_size != kHeaderSizeRev3) return nullptr;
  if (header_size > data.size()) return nullptr;
  if (std::memcmp(d + 0x04, "PGF0", 4) != 0) return nullptr;
  int32_t revision = les32(d + 0x08);
  if (revision < 0 || revision > 3) return nullptr;
  if (header_size == kHeaderSizeRev3 && revision != 3) return nullptr;
  int32_t version = les32(d + 0x0c);
  if (version < 0) return nullptr;

  int32_t char_map_len = les32(d + 0x10);
  int32_t pointer_len = les32(d + 0x14);
  int32_t map_bpe = les32(d + 0x18);
  int32_t pointer_bpe = les32(d + 0x1c);
  if (char_map_len < 0 || pointer_len <= 0 || pointer_len > static_cast<int32_t>(kMaxCount) ||
      char_map_len > static_cast<int32_t>(kMaxCount))
    return nullptr;
  if (map_bpe < 1 || map_bpe > 32 || pointer_bpe < 1 || pointer_bpe > 32) return nullptr;
  const uint8_t map_round = d[0x20];
  const uint8_t pointer_round = d[0x21];
  if (map_round == 0 || pointer_round == 0) return nullptr;
  const uint8_t bpp = d[0x22];

  const uint16_t first_glyph = le16(d + 0xb6);
  const uint16_t last_glyph = le16(d + 0xb8);
  if (first_glyph > last_glyph) return nullptr;

  int32_t shadow_map_len = les32(d + 0x16c);
  int32_t shadow_bpe = les32(d + 0x170);
  if (shadow_map_len < 0 || shadow_map_len > static_cast<int32_t>(kMaxCount)) return nullptr;
  if (shadow_map_len == 0) {
    if (shadow_bpe != 0 && shadow_bpe != 16) return nullptr;
  } else if (shadow_bpe != 16) {
    return nullptr;
  }

  // Sections, validated in file order.
  uint64_t off = header_size;
  const uint32_t dim_count = d[0x102];
  const uint32_t xadj_count = d[0x103];
  const uint32_t yadj_count = d[0x104];
  const uint32_t adv_count = d[0x105];
  auto take = [&](uint64_t size, uint32_t& out) -> bool {
    if (size > 0xffffffffu || !read_range(data.size(), off, size)) return false;
    out = static_cast<uint32_t>(off);
    off += size;
    return true;
  };
  uint32_t dim_off = 0, xadj_off = 0, yadj_off = 0, adv_off = 0;
  if (!take(static_cast<uint64_t>(dim_count) * 8, dim_off)) return nullptr;
  if (!take(static_cast<uint64_t>(xadj_count) * 8, xadj_off)) return nullptr;
  if (!take(static_cast<uint64_t>(yadj_count) * 8, yadj_off)) return nullptr;
  if (!take(static_cast<uint64_t>(adv_count) * 8, adv_off)) return nullptr;

  // Shadow character map: 16-bit codes, rounded to a 32-bit word.
  if (shadow_map_len > 0) {
    uint32_t shadow_bytes = round_up(static_cast<uint64_t>(shadow_map_len) * 2, 4);
    if (shadow_bytes == 0xffffffffu || !read_range(data.size(), off, shadow_bytes)) return nullptr;
    off += shadow_bytes;
  }

  // Revision-3 412-byte header: two declared 4-byte record tables.
  std::vector<std::pair<uint16_t, uint16_t>> charmap_ranges;
  if (header_size == kHeaderSizeRev3) {
    uint32_t t1_count = le16(d + 0x18c);
    uint32_t t2_count = le16(d + 0x194);
    uint64_t t1_bytes = static_cast<uint64_t>(t1_count) * 4;
    uint64_t t2_bytes = static_cast<uint64_t>(t2_count) * 4;
    if (!read_range(data.size(), off, t1_bytes)) return nullptr;
    uint64_t t1_off = off;
    off += t1_bytes;
    if (!read_range(data.size(), off, t2_bytes)) return nullptr;
    off += t2_bytes;
    charmap_ranges.reserve(t1_count);
    for (uint32_t i = 0; i < t1_count; ++i) {
      const uint8_t* p = d + t1_off + static_cast<size_t>(i) * 4;
      charmap_ranges.emplace_back(le16(p), le16(p + 2));
    }
  }

  const uint64_t map_bytes_bits = static_cast<uint64_t>(char_map_len) * map_bpe;
  const uint32_t map_bytes = round_up((map_bytes_bits + 7) / 8, map_round);
  const uint64_t ptr_bytes_bits = static_cast<uint64_t>(pointer_len) * pointer_bpe;
  const uint32_t ptr_bytes = round_up((ptr_bytes_bits + 7) / 8, pointer_round);
  if (map_bytes == 0xffffffffu || ptr_bytes == 0xffffffffu) return nullptr;
  uint32_t map_off = 0, ptr_off = 0;
  if (!take(map_bytes, map_off)) return nullptr;
  if (!take(ptr_bytes, ptr_off)) return nullptr;
  if (off >= data.size()) return nullptr;  // glyph data must exist
  const uint32_t glyph_off = static_cast<uint32_t>(off);

  auto font = std::unique_ptr<PgfFont>(new PgfFont());
  font->data_ = std::move(data);
  font->file_name_ = std::move(file_name);
  font->revision_ = revision;
  font->char_map_length_ = static_cast<uint32_t>(char_map_len);
  font->glyph_count_ = static_cast<uint32_t>(pointer_len);
  font->first_glyph_ = first_glyph;
  font->last_glyph_ = last_glyph;
  font->shadow_map_length_ = static_cast<uint32_t>(shadow_map_len);
  font->max_glyph_width_ = le16(font->data_.data() + 0xfc);
  font->max_glyph_height_ = le16(font->data_.data() + 0xfe);
  font->bpp_ = bpp;
  font->char_map_bpe_ = static_cast<uint32_t>(map_bpe);
  font->pointer_bpe_ = static_cast<uint32_t>(pointer_bpe);
  font->char_map_offset_ = map_off;
  font->pointer_offset_ = ptr_off;
  font->glyph_data_offset_ = glyph_off;
  font->dim_table_offset_ = dim_off;
  font->xadj_table_offset_ = xadj_off;
  font->yadj_table_offset_ = yadj_off;
  font->adv_table_offset_ = adv_off;
  font->dim_table_count_ = dim_count;
  font->xadj_table_count_ = xadj_count;
  font->yadj_table_count_ = yadj_count;
  font->adv_table_count_ = adv_count;
  font->charmap_ranges_ = std::move(charmap_ranges);
  const uint8_t* fd = font->data_.data();
  // SceFontInfo order: width, height, ascender, descender, leftX, baseY,
  // centreX, topY, advanceH, advanceV.
  font->metrics_[0] = les32(fd + 0xf4);
  font->metrics_[1] = les32(fd + 0xf8);
  font->metrics_[2] = les32(fd + 0xd4);
  font->metrics_[3] = les32(fd + 0xd8);
  font->metrics_[4] = les32(fd + 0xdc);
  font->metrics_[5] = les32(fd + 0xe0);
  font->metrics_[6] = les32(fd + 0xe4);
  font->metrics_[7] = les32(fd + 0xe8);
  font->metrics_[8] = les32(fd + 0xec);
  font->metrics_[9] = les32(fd + 0xf0);
  font->h_size_ = le32(fd + 0x24);
  font->v_size_ = le32(fd + 0x28);
  font->h_resolution_ = le32(fd + 0x2c);
  font->v_resolution_ = le32(fd + 0x30);
  std::memcpy(font->font_name_, fd + 0x35, 64);
  std::memcpy(font->font_type_, fd + 0x75, 64);

  const size_t heap_bytes = 9 * 4 + size_t{font->glyph_count_} * 4, end = font->data_.size();
  if (end - glyph_off > heap_bytes + 4 && std::memcmp(fd + end - heap_bytes - 4, "HEAP", 4) == 0)
    font->heap_offset_ = static_cast<uint32_t>(end - heap_bytes);

  // Validate every glyph record at open.
  for (uint32_t gid = 0; gid < font->glyph_count_; ++gid) {
    ParsedGlyph g;
    if (!font->parse_glyph(gid, g)) return nullptr;
  }
  return font;
}

bool PgfFont::parse_glyph(uint32_t gid, ParsedGlyph& g) const {
  if (gid >= glyph_count_) return false;
  const uint8_t* d = data_.data();
  const size_t size = data_.size();
  uint64_t ptr_val = 0;
  if (!read_bits(d + pointer_offset_, size - pointer_offset_,
                 static_cast<uint64_t>(gid) * pointer_bpe_, pointer_bpe_, ptr_val))
    return false;
  const uint32_t factor = le16(d + 0x100);
  uint64_t rec_off = ptr_val * factor;
  const uint64_t glyph_data_size = size - glyph_data_offset_;
  if (rec_off >= glyph_data_size) return false;

  const uint64_t rec_abs = static_cast<uint64_t>(glyph_data_offset_) + rec_off;
  uint64_t prefix = 0;
  if (!read_bits(d, size, rec_abs * 8, 64, prefix)) return false;
  g = ParsedGlyph{};
  g.gid = gid;
  g.record_offset = static_cast<uint32_t>(rec_off);
  g.field_len = static_cast<uint32_t>(prefix & 0x3fff);
  g.width = static_cast<uint16_t>((prefix >> 14) & 0x7f);
  g.height = static_cast<uint16_t>((prefix >> 21) & 0x7f);
  g.left = sign_extend_7(static_cast<uint32_t>((prefix >> 28) & 0x7f));
  g.top = sign_extend_7(static_cast<uint32_t>((prefix >> 35) & 0x7f));
  g.row_order = static_cast<uint8_t>((prefix >> 42) & 3);
  const bool dim_indexed = ((prefix >> 44) & 1) != 0;
  const bool xadj_indexed = ((prefix >> 45) & 1) != 0;
  const bool yadj_indexed = ((prefix >> 46) & 1) != 0;
  const bool adv_indexed = ((prefix >> 47) & 1) != 0;
  // Bits 48-54 hold the shadow flags in the order the firmware repacks them:
  // two bits <<5, two bits <<3, three bits.
  g.shadow_flags = static_cast<uint16_t>(((prefix >> 48) & 3) << 5) |
                   static_cast<uint16_t>(((prefix >> 50) & 3) << 3) |
                   static_cast<uint16_t>((prefix >> 52) & 7);
  g.shadow_id = static_cast<uint16_t>((prefix >> 55) & 0x1ff);

  uint64_t cur_bit = rec_abs * 8 + 64;
  auto read_pair = [&](bool indexed, uint32_t table_off, uint32_t table_count, int32_t out[2],
                       uint64_t& cur_bit) -> bool {
    if (indexed) {
      uint64_t idx = 0;
      if (!read_bits(d, size, cur_bit, 8, idx)) return false;
      cur_bit += 8;
      if (idx == 255) {
        out[0] = out[1] = 0;
        return true;
      }
      if (idx >= table_count) return false;
      size_t p = table_off + static_cast<size_t>(idx) * 8;
      if (!read_range(size, p, 8)) return false;
      out[0] = les32(d + p);
      out[1] = les32(d + p + 4);
      return true;
    }
    uint64_t a = 0, b = 0;
    if (!read_bits(d, size, cur_bit, 32, a)) return false;
    cur_bit += 32;
    if (!read_bits(d, size, cur_bit, 32, b)) return false;
    cur_bit += 32;
    out[0] = static_cast<int32_t>(a);
    out[1] = static_cast<int32_t>(b);
    return true;
  };
  if (!read_pair(dim_indexed, dim_table_offset_, dim_table_count_, g.dim, cur_bit))
    return false;
  if (!read_pair(xadj_indexed, xadj_table_offset_, xadj_table_count_, g.xadj, cur_bit))
    return false;
  if (!read_pair(yadj_indexed, yadj_table_offset_, yadj_table_count_, g.yadj, cur_bit))
    return false;
  if (!adv_indexed) return false;  // inline advances are not a PGF feature
  {
    uint64_t idx = 0;
    if (!read_bits(d, size, cur_bit, 8, idx)) return false;
    cur_bit += 8;
    if (idx == 255) {
      g.adv[0] = g.adv[1] = 0;
    } else {
      if (idx >= adv_table_count_) return false;
      size_t p = adv_table_offset_ + static_cast<size_t>(idx) * 8;
      if (!read_range(size, p, 8)) return false;
      g.adv[0] = les32(d + p);
      g.adv[1] = les32(d + p + 4);
    }
  }
  g.record_bytes = static_cast<uint32_t>((cur_bit - rec_abs * 8) / 8);
  g.bitmap_offset = static_cast<uint32_t>(rec_abs + g.record_bytes);

  if (g.row_order == 3) {
    if (!read_range(size, g.bitmap_offset, 6)) return false;
  }
  // Shadow record row order is observable through CharInfo.
  if (g.shadow_id != 0) {
    if (g.shadow_id > shadow_map_length_) return false;
    uint64_t shadow_code = 0;
    // Locate the shadow map section. It directly follows the metric tables.
    uint64_t shadow_off = static_cast<uint64_t>(adv_table_offset_) + adv_table_count_ * 8;
    if (!read_range(size, shadow_off + (g.shadow_id - 1) * 2, 2)) return false;
    shadow_code = le16(d + shadow_off + (g.shadow_id - 1) * 2);
    if (shadow_code != 0) {
      uint32_t shadow_gid = 0;
      if (!char_map_lookup(static_cast<uint16_t>(shadow_code), shadow_gid)) return false;
      uint64_t ptr2 = 0;
      if (!read_bits(d + pointer_offset_, size - pointer_offset_,
                     static_cast<uint64_t>(shadow_gid) * pointer_bpe_, pointer_bpe_, ptr2))
        return false;
      uint64_t s_off = ptr2 * factor;
      if (s_off >= glyph_data_size) return false;
      uint64_t s_abs = glyph_data_offset_ + s_off;
      uint64_t sp = 0;
      if (!read_bits(d, size, s_abs * 8, 64, sp)) return false;
      g.shadow_row_order = static_cast<uint16_t>((sp >> 42) & 3);
    }
  }
  return true;
}

bool PgfFont::char_map_lookup(uint16_t code, uint32_t& gid) const {
  const uint8_t* d = data_.data();
  const size_t size = data_.size();
  int64_t index;
  if (!charmap_ranges_.empty()) {
    index = -1;
    int64_t base = 0;
    for (const auto& rg : charmap_ranges_) {
      if (code >= rg.first && code < rg.first + rg.second) {
        index = base + (static_cast<int64_t>(code) - rg.first);
        break;
      }
      base += rg.second;
    }
    if (index < 0) return false;
  } else {
    index = static_cast<int64_t>(code) - static_cast<int64_t>(first_glyph_);
  }
  if (index < 0 || static_cast<uint64_t>(index) >= char_map_length_) return false;
  uint64_t v = 0;
  if (!read_bits(d + char_map_offset_, size - char_map_offset_,
                 static_cast<uint64_t>(index) * char_map_bpe_, char_map_bpe_, v))
    return false;
  if (char_map_bpe_ < 64 && v == ((uint64_t{1} << char_map_bpe_) - 1)) return false;
  if (v >= glyph_count_) return false;
  gid = static_cast<uint32_t>(v);
  return true;
}

bool PgfFont::has_char(uint16_t code) const {
  uint32_t gid = 0;
  if (!char_map_lookup(code, gid)) return false;
  ParsedGlyph g;
  return parse_glyph(gid, g) && g.width > 0 && g.height > 0;
}

bool PgfFont::resolve_glyph(uint16_t code, uint16_t alt_code, ParsedGlyph& g) const {
  uint32_t gid = 0;
  if (char_map_lookup(code, gid) && parse_glyph(gid, g)) return true;
  return code >= first_glyph_ && char_map_lookup(alt_code, gid) && parse_glyph(gid, g);
}

std::vector<uint32_t> PgfFont::open_table_sizes() const {
  const uint8_t* d = data_.data();
  if (heap_offset_ != 0) {
    std::vector<uint32_t> sizes;
    for (int i = 0; i < 9; ++i) sizes.push_back(le32(d + heap_offset_ + i * 4));
    return sizes;
  }
  const auto bits = [](uint64_t count, uint32_t bpe, uint8_t unit) {
    return round_up((count * bpe + 7) / 8, unit);
  };
  const auto ranges = [&](size_t at) {  // revision 3: 16-bit pairs
    return revision_ < 3 ? 0u : round_up(uint64_t{(le16(d + at + 4) * le32(d + at) + 7) / 8} * 2, d[at + 6]);
  };
  return {dim_table_count_ * 8,
          xadj_table_count_ * 8,
          yadj_table_count_ * 8,
          adv_table_count_ * 8,
          revision_ < 2 ? 0u : bits(shadow_map_length_, le32(d + 0x170), d[0x174]),
          ranges(0x188),
          ranges(0x190),
          bits(char_map_length_, char_map_bpe_, d[0x20]),
          bits(glyph_count_, pointer_bpe_, d[0x21])};
}

std::vector<std::pair<uint32_t, uint32_t>> PgfFont::glyph_buffer_sizes(uint16_t code, uint16_t alt_code,
                                                                       bool parts) const {
  std::vector<std::pair<uint32_t, uint32_t>> out;
  ParsedGlyph g;
  if (!resolve_glyph(code, alt_code, g)) return out;
  const uint32_t prefix = revision_ >= 2 ? 8 : 6;
  const auto add = [&](const ParsedGlyph& p) {
    if (const uint8_t* psp = data_.data() + heap_offset_ + 36 + p.gid * 4; heap_offset_ != 0) out.emplace_back(le16(psp), le16(psp + 2));
    else out.emplace_back(p.field_len - prefix, static_cast<uint32_t>(p.width) * p.height);
  };
  add(g);
  if (parts && g.row_order == 3) {
    for (int i = 0; i < 3; ++i) {
      ParsedGlyph part;
      uint32_t gid = 0;
      if (char_map_lookup(le16(data_.data() + g.bitmap_offset + i * 2), gid) && parse_glyph(gid, part)) add(part);
    }
  }
  return out;
}

bool PgfFont::get_char_info(uint16_t code, uint16_t alt_code, CharInfo& out) const {
  std::memset(&out, 0, sizeof(out));
  ParsedGlyph g;
  if (!resolve_glyph(code, alt_code, g)) return false;
  out.width = g.width;
  out.height = g.height;
  out.x = g.left;
  out.y = g.top;
  out.data.width = g.dim[0];
  out.data.height = g.dim[1];
  out.data.top = g.yadj[0];           // ascender / baseline Y
  out.data.bottom = g.yadj[0] - g.dim[1];  // descender
  out.data.shift_x = g.xadj[0];
  out.data.shift_y = g.yadj[0];
  out.data.shift_vert_x = g.xadj[1];
  out.data.shift_vert_y = g.yadj[1];
  out.data.h_shift = g.adv[0];
  out.data.v_shift = g.adv[1];
  out.unknown[0] = static_cast<uint8_t>(g.shadow_flags & 0xff);
  out.unknown[1] = static_cast<uint8_t>(g.shadow_flags >> 8);
  out.unknown[2] = static_cast<uint8_t>(g.shadow_id & 0xff);
  out.unknown[3] = static_cast<uint8_t>(g.shadow_id >> 8);
  return true;
}

bool PgfFont::glyph_dims(uint16_t code, uint16_t alt_code, GlyphDims& out) const {
  ParsedGlyph g;
  if (!resolve_glyph(code, alt_code, g)) return false;
  out.width = g.width;
  out.height = g.height;
  out.left = g.left;
  out.top = g.top;
  out.row_order = g.row_order;
  return true;
}

void PgfFont::fill_font_info(FontInfo& info) const {
  std::memset(&info, 0, sizeof(info));
  int32_t* fixed = &info.max_fixed.width;
  for (int i = 0; i < 10; ++i) fixed[i] = metrics_[i];
  float* fl = &info.max_float.width;
  for (int i = 0; i < 10; ++i) fl[i] = static_cast<float>(metrics_[i]) / 64.0f;
  info.max_width = static_cast<uint16_t>(max_glyph_width_);
  info.max_height = static_cast<uint16_t>(max_glyph_height_);
  info.characters = glyph_count_;
  info.sub_characters = 0;
  info.font_style.width = static_cast<float>(h_size_) / 64.0f;
  info.font_style.height = static_cast<float>(v_size_) / 64.0f;
  info.font_style.x_resolution = static_cast<float>(h_resolution_) / 64.0f;
  info.font_style.y_resolution = static_cast<float>(v_resolution_) / 64.0f;
  info.font_style.weight = 0.0f;
  info.font_style.family = 1;
  info.font_style.style = 1;
  info.font_style.sub_style = 0;
  uint32_t probe_gid = 0;
  info.font_style.language = char_map_lookup(0x3042, probe_gid) ? 1 : 2;
  info.font_style.region = 0;
  info.font_style.country = 1;
  std::memcpy(info.font_style.font_name, font_name_, 64);
  std::memset(info.font_style.file_name, 0, 64);
  const std::string& fn = file_name_;
  size_t n = std::min<size_t>(fn.size(), 63);
  std::memcpy(info.font_style.file_name, fn.data(), n);
  info.font_style.extra = 0;
  info.font_style.expiration = 0;
  info.depth = static_cast<uint8_t>(bpp_);
}

namespace {

struct RleDecoder {
  const uint8_t* data;
  size_t size;
  size_t pos;  // byte offset
  uint8_t nibble_byte = 0;
  bool have_nibble = false;
  bool read_nibble(uint8_t& n) {
    if (!have_nibble) {
      if (pos >= size) return false;
      nibble_byte = data[pos++];
      have_nibble = true;
      n = nibble_byte & 0xf;
      return true;
    }
    have_nibble = false;
    n = nibble_byte >> 4;
    return true;
  }
};

std::vector<uint8_t> decode_rle(const uint8_t* data, size_t data_size, size_t start,
                                uint32_t count) {
  std::vector<uint8_t> out(count, 0);
  RleDecoder r{data, data_size, start, 0, false};
  uint32_t produced = 0;
  while (produced < count) {
    uint8_t c;
    if (!r.read_nibble(c)) break;
    if (c < 8) {
      uint8_t s;
      if (!r.read_nibble(s)) break;
      uint32_t n = static_cast<uint32_t>(c) + 1;
      for (uint32_t i = 0; i < n && produced < count; ++i) out[produced++] = s;
    } else {
      uint32_t n = 16u - c;
      bool stop = false;
      for (uint32_t i = 0; i < n; ++i) {
        if (produced >= count) break;
        uint8_t s;
        if (!r.read_nibble(s)) {
          stop = true;
          break;
        }
        out[produced++] = s;
      }
      if (stop) break;
    }
  }
  return out;
}

// Canvas description for pixel writes.
struct Canvas {
  uint32_t pixel_format;
  int32_t x0;  // integer pen origin in destination pixels
  int32_t y0;
  uint32_t width;          // image width
  uint32_t height;         // image height
  uint32_t bytes_per_line;
  uint8_t* buffer;
  size_t buffer_size;
  int clip_x, clip_y, clip_w, clip_h;
};

uint32_t addressable_width(const Canvas& c) {
  switch (c.pixel_format) {
    case kPixelL4:
    case kPixelR4:
      return c.bytes_per_line * 2;
    case kPixel8:
      return c.bytes_per_line;
    case kPixel24:
      return c.bytes_per_line / 3;
    case kPixel32:
      return c.bytes_per_line / 4;
    default:
      return 0;
  }
}

bool in_bounds(const Canvas& c, int x, int y) {
  if (x < 0 || y < 0) return false;
  if (static_cast<uint32_t>(y) >= c.height) return false;
  uint32_t aw = std::min(c.width, addressable_width(c));
  if (static_cast<uint32_t>(x) >= aw) return false;
  if (x < c.clip_x || y < c.clip_y) return false;
  if (x >= c.clip_x + c.clip_w || y >= c.clip_y + c.clip_h) return false;
  int64_t off = static_cast<int64_t>(y) * c.bytes_per_line;
  switch (c.pixel_format) {
    case kPixelL4:
    case kPixelR4:
      off += x / 2;
      break;
    case kPixel8:
      off += x;
      break;
    case kPixel24:
      off += static_cast<int64_t>(x) * 3;
      break;
    case kPixel32:
      off += static_cast<int64_t>(x) * 4;
      break;
  }
  if (c.pixel_format == kPixel24)
    return off >= 0 && static_cast<uint64_t>(off) + 3 <= c.buffer_size;
  if (c.pixel_format == kPixel32)
    return off >= 0 && static_cast<uint64_t>(off) + 4 <= c.buffer_size;
  return off >= 0 && static_cast<uint64_t>(off) + 1 <= c.buffer_size;
}

// Adds a 4-bit sample to a packed L4 destination pixel with saturation.
void add_l4(const Canvas& c, int x, int y, uint32_t sample) {
  if (!in_bounds(c, x, y)) return;
  size_t b = static_cast<size_t>(y) * c.bytes_per_line + static_cast<size_t>(x / 2);
  bool low = (x & 1) == 0;
  uint8_t v = c.buffer[b];
  uint32_t old = low ? (v & 0xf) : (v >> 4);
  uint32_t nv = std::min<uint32_t>(15, old + std::min<uint32_t>(sample, 15));
  if (low)
    v = static_cast<uint8_t>((v & 0xf0) | nv);
  else
    v = static_cast<uint8_t>((v & 0x0f) | (nv << 4));
  c.buffer[b] = v;
}


void add_8(const Canvas& c, int x, int y, uint32_t sample8) {
  if (!in_bounds(c, x, y)) return;
  size_t b = static_cast<size_t>(y) * c.bytes_per_line + static_cast<size_t>(x);
  uint32_t old = c.buffer[b];
  uint32_t nv = std::min<uint32_t>(255, old + std::min<uint32_t>(sample8, 255));
  c.buffer[b] = static_cast<uint8_t>(nv);
}


// Real libfont sub-pixel placement (measured on PSP): vertical fraction is
// ignored (output height = glyph height); horizontal fraction fx/64 blends
// the previous and current source column with
//   floor(prev * fx / 64) + ceil(cur * (64 - fx) / 64)
// and adds the result to the destination with saturation.
void blend_glyph(const Canvas& c, const std::vector<uint8_t>& src, uint32_t w, uint32_t h,
                 int32_t x26, int32_t y26) {
  if (w == 0 || h == 0) return;
  int32_t bx = x26 / 64;
  int32_t rx = x26 % 64;
  if (rx < 0) {
    rx += 64;
    --bx;
  }
  int32_t by = y26 / 64;
  int32_t ry = y26 % 64;
  if (ry < 0) {
    ry += 64;
    --by;
  }
  (void)ry;  // vertical fraction is ignored by the PSP rasteriser
  const int32_t fx = rx;
  auto S = [&](int32_t ox, int32_t oy) -> int32_t {
    if (ox < 0 || oy < 0 || static_cast<uint32_t>(ox) >= w || static_cast<uint32_t>(oy) >= h)
      return 0;
    return src[static_cast<size_t>(oy) * w + ox];
  };
  const uint32_t ow = w + (fx ? 1 : 0);
  for (uint32_t oy = 0; oy < h; ++oy) {
    for (uint32_t ox = 0; ox < ow; ++ox) {
      int32_t prev = S(static_cast<int32_t>(ox) - 1, static_cast<int32_t>(oy));
      int32_t cur = S(static_cast<int32_t>(ox), static_cast<int32_t>(oy));
      int x = bx + static_cast<int>(ox), y = by + static_cast<int>(oy);
      if (c.pixel_format == kPixelL4) {
        uint32_t v =
            static_cast<uint32_t>((prev * fx) / 64 + (cur * (64 - fx) + 63) / 64);
        add_l4(c, x, y, v);
      } else {
        // The 8-bit blend runs on the 8-bit coverage values (17 * nibble),
        // not on the 4-bit samples.
        int32_t prev8 = prev * 17;
        int32_t cur8 = cur * 17;
        uint32_t byte =
            static_cast<uint32_t>((prev8 * fx) / 64 + (cur8 * (64 - fx) + 63) / 64);
        add_8(c, x, y, byte);
      }
    }
  }
}

}  // namespace

bool PgfFont::draw_glyph(uint16_t code, uint16_t alt_code, const GlyphImage& image,
                         uint8_t* buffer, size_t buffer_size) const {
  return draw_glyph(code, alt_code, image, buffer, buffer_size, 0, 0, image.width, image.height);
}

bool PgfFont::draw_glyph(uint16_t code, uint16_t alt_code, const GlyphImage& image,
                         uint8_t* buffer, size_t buffer_size, int clip_x, int clip_y,
                         int clip_width, int clip_height) const {
  if (!buffer) return false;
  // Real sceLibFont reports success and draws nothing for zero buffer
  // dimensions, zero-area glyphs and every pixel format except L4 (0) and
  // 8-bit (2); R4/24/32 were measured as no-ops on PSP 6.61.
  if (image.width == 0 || image.height == 0 || image.bytes_per_line == 0) return true;
  if (image.pixel_format != kPixelL4 && image.pixel_format != kPixel8) return true;
  if (clip_width <= 0 || clip_height <= 0) return true;
  const uint64_t need = static_cast<uint64_t>(image.bytes_per_line) * image.height;
  if (need > buffer_size) return false;
  ParsedGlyph g;
  if (!resolve_glyph(code, alt_code, g)) return true;
  if (g.row_order != 1 && g.row_order != 2 && g.row_order != 3) return true;

  Canvas c{};
  c.pixel_format = image.pixel_format;
  c.width = image.width;
  c.height = image.height;
  c.bytes_per_line = image.bytes_per_line;
  c.buffer = buffer;
  c.buffer_size = buffer_size;
  c.clip_x = clip_x;
  c.clip_y = clip_y;
  c.clip_w = clip_width;
  c.clip_h = clip_height;

  auto render_one_at = [&](const ParsedGlyph& pg, int32_t px, int32_t py) {
    if (pg.width == 0 || pg.height == 0) return;
    if (pg.row_order != 1 && pg.row_order != 2) return;
    uint32_t count = static_cast<uint32_t>(pg.width) * pg.height;
    std::vector<uint8_t> stream = decode_rle(data_.data(), data_.size(), pg.bitmap_offset, count);
    std::vector<uint8_t> grid(count);
    if (pg.row_order == 1) {
      grid = std::move(stream);
    } else {
      for (uint32_t i = 0; i < count; ++i) {
        uint32_t x = i / pg.height;
        uint32_t y = i % pg.height;
        grid[static_cast<size_t>(y) * pg.width + x] = stream[i];
      }
    }
    blend_glyph(c, grid, pg.width, pg.height, px, py);
  };

  if (g.row_order == 3) {
    // Composite glyph: three little-endian character codes. Each component is
    // placed relative to the composite's own top/left adjustment (measured on
    // the PSP) and added into the destination with saturation like a normal
    // glyph.
    if (!read_range(data_.size(), g.bitmap_offset, 6)) return false;
    const uint8_t* p = data_.data() + g.bitmap_offset;
    for (int part = 0; part < 3; ++part) {
      uint16_t cc = le16(p + part * 2);
      uint32_t cgid = 0;
      if (cc == 0) continue;
      if (!char_map_lookup(cc, cgid)) return false;
      ParsedGlyph cg;
      if (!parse_glyph(cgid, cg)) return false;
      if (cg.row_order != 1 && cg.row_order != 2) return false;
      int32_t px = image.x + (cg.left - g.left) * 64;
      int32_t py = image.y + (g.top - cg.top) * 64;
      render_one_at(cg, px, py);
    }
  } else {
    render_one_at(g, image.x, image.y);
  }
  return true;
}

// ---------------- Library ----------------

namespace {
// PSP firmware font file order in libfont's internal list. Measured against the
// real firmware font list.
// Firmware internal font registry (flash0:/font files in libfont's order) and
// the style metadata the firmware reports for them. Measured on the owner's
// PSP 6.61 via sceFontGetFontList (facts only).
struct RegistryMeta {
  const char* file;
  uint16_t family;
  uint16_t style;
  uint16_t sub_style;
  uint16_t language;
  uint16_t region;
  uint16_t country;
  const char* font_name;  // nullptr: use the PGF header fontName
};
const RegistryMeta kRegistry[] = {
    {"jpn0.pgf", 1, 103, 0, 1, 0, 1, nullptr},
    {"ltn0.pgf", 1, 1, 0, 2, 0, 1, nullptr},
    {"ltn1.pgf", 2, 1, 0, 2, 0, 1, nullptr},
    {"ltn2.pgf", 1, 2, 0, 2, 0, 1, nullptr},
    {"ltn3.pgf", 2, 2, 0, 2, 0, 1, nullptr},
    {"ltn4.pgf", 1, 5, 0, 2, 0, 1, nullptr},
    {"ltn5.pgf", 2, 5, 0, 2, 0, 1, nullptr},
    {"ltn6.pgf", 1, 6, 0, 2, 0, 1, nullptr},
    {"ltn7.pgf", 2, 6, 0, 2, 0, 1, nullptr},
    {"ltn8.pgf", 1, 1, 0, 2, 0, 1, nullptr},
    {"ltn9.pgf", 2, 1, 0, 2, 0, 1, nullptr},
    {"ltn10.pgf", 1, 2, 0, 2, 0, 1, nullptr},
    {"ltn11.pgf", 2, 2, 0, 2, 0, 1, nullptr},
    {"ltn12.pgf", 1, 5, 0, 2, 0, 1, nullptr},
    {"ltn13.pgf", 2, 5, 0, 2, 0, 1, nullptr},
    {"ltn14.pgf", 1, 6, 0, 2, 0, 1, nullptr},
    {"ltn15.pgf", 2, 6, 0, 2, 0, 1, nullptr},
    {"kr0.pgf", 1, 1, 0, 3, 0, 3, "AsiaNHH(512Johab)"},
};

std::vector<uint8_t> read_file(const std::filesystem::path& p, bool& ok) {
  ok = false;
  std::FILE* f = std::fopen(p.string().c_str(), "rb");
  if (!f) return {};
  std::fseek(f, 0, SEEK_END);
  long n = std::ftell(f);
  if (n < 0) {
    std::fclose(f);
    return {};
  }
  std::fseek(f, 0, SEEK_SET);
  std::vector<uint8_t> buf(static_cast<size_t>(n));
  if (!buf.empty() && std::fread(buf.data(), 1, buf.size(), f) != buf.size()) {
    std::fclose(f);
    return {};
  }
  std::fclose(f);
  ok = true;
  return buf;
}
}  // namespace

std::unique_ptr<Library> Library::load(const std::filesystem::path& font_dir,
                                       std::string* error) {
  auto lib = std::unique_ptr<Library>(new Library());
  if (error) error->clear();
  for (const RegistryMeta& meta : kRegistry) {
    const char* name = meta.file;
    std::filesystem::path p = font_dir / name;
    if (!std::filesystem::exists(p)) continue;
    bool ok = false;
    std::vector<uint8_t> bytes = read_file(p, ok);
    if (!ok) continue;
    auto font = PgfFont::parse(std::move(bytes), name);
    if (!font) {
      if (error) *error = std::string("failed to parse ") + name;
      continue;
    }
    FontEntry e;
    e.file_name = name;
    e.file_size = static_cast<uint32_t>(font->file_size());
    FontInfo fi;
    font->fill_font_info(fi);
    fi.font_style.family = meta.family;
    fi.font_style.style = meta.style;
    fi.font_style.sub_style = meta.sub_style;
    fi.font_style.language = meta.language;
    fi.font_style.region = meta.region;
    fi.font_style.country = meta.country;
    if (meta.font_name) {
      std::memset(fi.font_style.font_name, 0, sizeof(fi.font_style.font_name));
      std::strncpy(reinterpret_cast<char*>(fi.font_style.font_name), meta.font_name,
                   sizeof(fi.font_style.font_name) - 1);
    }
    if (std::strcmp(name, "kr0.pgf") == 0) {
      // The firmware's own registry bytes for kr0 include these fixed trailing
      // bytes after the NUL (measured on PSP 6.61), reproduced exactly.
      static const uint8_t kKr0Name[64] = {
          'A', 's', 'i', 'a', 'N', 'H', 'H', '(', '5', '1', '2', 'J', 'o', 'h', 'a', 'b',
          ')', 0,   't', 'i', 'n', 0};
      static const uint8_t kKr0File[64] = {'k', 'r', '0', '.', 'p', 'g', 'f', 0, 'f', 0};
      std::memcpy(fi.font_style.font_name, kKr0Name, sizeof(kKr0Name));
      std::memcpy(fi.font_style.file_name, kKr0File, sizeof(kKr0File));
    }
    e.style = fi.font_style;
    e.font = std::move(font);
    lib->entries_.push_back(std::move(e));
  }
  if (lib->entries_.empty()) {
    if (error && error->empty()) *error = "no PGF fonts found";
    return nullptr;
  }
  return lib;
}

FontInfo Library::font_info(int index) const {
  FontInfo fi;
  entries_[index].font->fill_font_info(fi);
  // The firmware reports the registry style in the SceFontStyle part.
  fi.font_style = entries_[index].style;
  return fi;
}

namespace {
bool values_close(float a, float b) {
  float ratio = a < b ? a / b : b / a;
  return ratio > 0.999f;
}
}  // namespace

int Library::find_optimum(const Style& requested) const {
  const float kDefaultHRes = 128.0f;
  const float kDefaultVRes = 128.0f;
  const bool has_h = requested.width > 0.0f;
  const bool has_v = requested.height > 0.0f;
  const bool has_weight = requested.weight > 0.0f;
  const bool has_hres = requested.x_resolution > 0.0f;
  const bool has_vres = requested.y_resolution > 0.0f;
  const float target_h = has_h ? requested.width * (has_hres ? requested.x_resolution : kDefaultHRes) : 0.0f;
  const float target_v = has_v ? requested.width * (has_vres ? requested.x_resolution : kDefaultVRes) : 0.0f;
  const bool sizes = has_h || has_v;
  const bool others = has_weight || requested.family != 0 || requested.style != 0 ||
                      requested.sub_style != 0 || requested.region != 0 ||
                      requested.country != 0 || requested.font_name[0] != 0 ||
                      requested.file_name[0] != 0;
  if (!sizes && !others && requested.language == 0) return 0;  // no criteria
  const bool language_and_more = requested.language != 0 && (sizes || others);

  auto matches = [&](const Style& f) {
    if (has_weight && !values_close(requested.weight, f.weight)) return false;
    if (requested.family != 0 && requested.family != f.family) return false;
    if (requested.style != 0 && requested.style != f.style) return false;
    if (requested.sub_style != 0 && requested.sub_style != f.sub_style) return false;
    if (requested.language != 0 && requested.language != f.language) return false;
    if (requested.region != 0 && requested.region != f.region) return false;
    if (requested.country != 0 && requested.country != f.country) return false;
    if (requested.font_name[0] != 0 &&
        std::memcmp(requested.font_name, f.font_name, sizeof(requested.font_name)) != 0)
      return false;
    if (requested.file_name[0] != 0 &&
        std::memcmp(requested.file_name, f.file_name, sizeof(requested.file_name)) != 0)
      return false;
    return true;
  };
  auto search = [&](auto&& field_match) -> int {
    float best_dist = 4294967296.0f;
    int best = -1;
    for (int i = 0; i < count(); ++i) {
      const Style& f = entries_[i].style;
      if (!field_match(f)) continue;
      if (has_h) {
        const float size = f.x_resolution * f.width;
        if (values_close(target_h, size)) return i;
        const float dist = std::fabs(target_h - size);
        if (dist < best_dist) {
          best_dist = dist;
          best = i;
        }
      }
      if (has_v) {
        const float size = f.y_resolution * f.height;
        if (values_close(target_v, size)) return i;
        const float dist = std::fabs(target_v - size);
        if (dist < best_dist) {
          best_dist = dist;
          best = i;
        }
      }
      if (!has_h && !has_v) best = i;
    }
    return best;
  };
  int index = search(matches);
  if (index < 0 && language_and_more) {
    Style language_only{};
    language_only.language = requested.language;
    // Re-run with only the language field present and no size.
    const bool saved_h = has_h;
    (void)saved_h;
    index = -1;
    for (int i = 0; i < count(); ++i)
      if (entries_[i].style.language == language_only.language) index = i;
  }
  return index < 0 ? 0 : index;
}

}  // namespace gt::hle::font
