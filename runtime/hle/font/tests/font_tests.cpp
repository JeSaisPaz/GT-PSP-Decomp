// Synthetic-fixture tests for the PGF parser/rasteriser, plus optional local
// reference comparison against captures from the real PSP (not committed).
#include "hle/font/font.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

using namespace gt::hle::font;

namespace {

int g_failures = 0;
#define CHECK(cond)                                                              \
  do {                                                                           \
    if (!(cond)) {                                                               \
      std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__,      \
                   #cond);                                                       \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

struct BitWriter {
  std::vector<uint8_t> bytes;
  size_t bit = 0;
  void put(uint64_t v, int n) {
    for (int i = 0; i < n; ++i) {
      size_t bi = bit >> 3;
      if (bi >= bytes.size()) bytes.push_back(0);
      if ((v >> i) & 1) bytes[bi] |= static_cast<uint8_t>(1u << (bit & 7));
      ++bit;
    }
  }
  void align_bytes() {
    while (bit & 7) put(0, 1);
  }
  std::vector<uint8_t> take() {
    align_bytes();
    return bytes;
  }
};

void put_u16(std::vector<uint8_t>& b, size_t off, uint16_t v) {
  b[off] = static_cast<uint8_t>(v);
  b[off + 1] = static_cast<uint8_t>(v >> 8);
}
void put_u32(std::vector<uint8_t>& b, size_t off, uint32_t v) {
  for (int i = 0; i < 4; ++i) b[off + i] = static_cast<uint8_t>(v >> (8 * i));
}
void put_s32(std::vector<uint8_t>& b, size_t off, int32_t v) {
  put_u32(b, off, static_cast<uint32_t>(v));
}

std::vector<uint8_t> rle_literals(const std::vector<uint8_t>& samples) {
  BitWriter w;
  size_t i = 0;
  while (i < samples.size()) {
    size_t n = std::min<size_t>(8, samples.size() - i);
    w.put(static_cast<uint64_t>(16 - n), 4);
    for (size_t k = 0; k < n; ++k) w.put(samples[i + k] & 0xf, 4);
    i += n;
  }
  return w.take();
}

struct RecordSpec {
  int w = 0, h = 0, left = 0, top = 0, row = 1, shadow_id = 0;
  bool dim_indexed = true, x_indexed = true, y_indexed = true;
  int dim_idx = 0, x_idx = 0, y_idx = 0, adv_idx = 0;
  int32_t inline_dim[2] = {0, 0};
  int32_t inline_x[2] = {0, 0};
  int32_t inline_y[2] = {0, 0};
  std::vector<uint8_t> bitmap;
};

int record_header_bytes(const RecordSpec& r) {
  int n = 12;
  if (!r.dim_indexed) n += 7;
  if (!r.x_indexed) n += 7;
  if (!r.y_indexed) n += 7;
  return n;
}

std::vector<uint8_t> build_glyph_record(const RecordSpec& r, uint16_t len_field) {
  BitWriter w;
  uint32_t left = static_cast<uint32_t>(r.left) & 0x7f;
  uint32_t top = static_cast<uint32_t>(r.top) & 0x7f;
  w.put(len_field, 14);
  w.put(r.w, 7);
  w.put(r.h, 7);
  w.put(left, 7);
  w.put(top, 7);
  w.put(r.row, 2);
  w.put(r.dim_indexed ? 1 : 0, 1);
  w.put(r.x_indexed ? 1 : 0, 1);
  w.put(r.y_indexed ? 1 : 0, 1);
  w.put(1, 1);  // advance indexed
  w.put(0, 7);
  w.put(r.shadow_id, 9);
  auto group = [&](bool indexed, int idx, const int32_t* inline_pair) {
    if (indexed) {
      w.put(idx, 8);
    } else {
      w.put(static_cast<uint32_t>(inline_pair[0]), 32);
      w.put(static_cast<uint32_t>(inline_pair[1]), 32);
    }
  };
  group(r.dim_indexed, r.dim_idx, r.inline_dim);
  group(r.x_indexed, r.x_idx, r.inline_x);
  group(r.y_indexed, r.y_idx, r.inline_y);
  w.put(r.adv_idx, 8);
  std::vector<uint8_t> rec = w.take();
  rec.insert(rec.end(), r.bitmap.begin(), r.bitmap.end());
  return rec;
}

std::vector<uint8_t> build_fixture() {
  const uint32_t header_size = 392;
  const uint32_t char_map_len = 5;
  const uint32_t glyph_count = 4;
  const uint32_t map_bpe = 9, ptr_bpe = 13;
  const uint32_t first_glyph = 0x41, last_glyph = 0x45;
  const uint8_t dim_count = 3, x_count = 2, y_count = 2, adv_count = 2;

  const int32_t dim_tab[3][2] = {{640, 640}, {256, 192}, {640, 0}};
  const int32_t x_tab[2][2] = {{0, 0}, {64, -32}};
  const int32_t y_tab[2][2] = {{448, 512}, {-64, 32}};
  const int32_t adv_tab[2][2] = {{512, 0}, {640, 64}};

  std::vector<uint8_t> tables;
  auto append_table = [&](const int32_t (*tab)[2], int n) {
    for (int i = 0; i < n; ++i) {
      size_t o = tables.size();
      tables.resize(o + 8);
      put_s32(tables, o, tab[i][0]);
      put_s32(tables, o + 4, tab[i][1]);
    }
  };
  append_table(dim_tab, dim_count);
  append_table(x_tab, x_count);
  append_table(y_tab, y_count);
  append_table(adv_tab, adv_count);

  std::vector<RecordSpec> recs(4);
  recs[0] = RecordSpec{};
  recs[0].row = 1;

  recs[1].w = 4;
  recs[1].h = 3;
  recs[1].left = 1;
  recs[1].top = -2;
  recs[1].row = 1;
  recs[1].dim_idx = 1;
  recs[1].x_idx = 1;
  recs[1].y_idx = 0;
  recs[1].adv_idx = 1;
  recs[1].bitmap = {0x11, 0x21, 0x30, 0x02, 0xF2, 0x50};

  recs[2].w = 3;
  recs[2].h = 4;
  recs[2].left = -64;
  recs[2].top = 63;
  recs[2].row = 2;
  recs[2].dim_idx = 0;
  recs[2].x_idx = 0;
  recs[2].y_idx = 0;
  recs[2].adv_idx = 0;
  recs[2].bitmap = rle_literals({1, 1, 2, 2, 3, 0, 0, 0, 15, 15, 15, 5});

  recs[3].w = 4;
  recs[3].h = 1;
  recs[3].left = 0;
  recs[3].top = 0;
  recs[3].row = 1;
  recs[3].dim_indexed = false;
  recs[3].inline_dim[0] = 640;
  recs[3].inline_dim[1] = 0;
  recs[3].x_idx = 0;
  recs[3].y_idx = 0;
  recs[3].adv_idx = 0;
  recs[3].bitmap = rle_literals({10, 5, 0, 0});

  std::vector<uint8_t> glyph_data;
  std::vector<uint32_t> offsets;
  for (int i = 0; i < 4; ++i) {
    offsets.push_back(static_cast<uint32_t>(glyph_data.size()));
    uint16_t len = static_cast<uint16_t>(record_header_bytes(recs[i]) + recs[i].bitmap.size());
    std::vector<uint8_t> rec = build_glyph_record(recs[i], len);
    glyph_data.insert(glyph_data.end(), rec.begin(), rec.end());
    while (glyph_data.size() & 3) glyph_data.push_back(0);
  }

  BitWriter map_w;
  const uint64_t map_vals[5] = {1, 2, 3, 1, 0x1ff};
  for (int i = 0; i < 5; ++i) map_w.put(map_vals[i], map_bpe);
  std::vector<uint8_t> map_bytes = map_w.take();
  while (map_bytes.size() % 4) map_bytes.push_back(0);

  BitWriter ptr_w;
  for (int i = 0; i < 4; ++i) ptr_w.put(offsets[i] / 4, ptr_bpe);
  std::vector<uint8_t> ptr_bytes = ptr_w.take();
  while (ptr_bytes.size() % 4) ptr_bytes.push_back(0);

  std::vector<uint8_t> f(header_size, 0);
  put_u16(f, 0x00, 0);
  put_u16(f, 0x02, 392);
  std::memcpy(f.data() + 0x04, "PGF0", 4);
  put_s32(f, 0x08, 2);
  put_s32(f, 0x0c, 6);
  put_s32(f, 0x10, char_map_len);
  put_s32(f, 0x14, glyph_count);
  put_s32(f, 0x18, map_bpe);
  put_s32(f, 0x1c, ptr_bpe);
  f[0x20] = 4;
  f[0x21] = 4;
  f[0x22] = 4;
  put_s32(f, 0x24, 648);
  put_s32(f, 0x28, 648);
  put_s32(f, 0x2c, 8192);
  put_s32(f, 0x30, 8192);
  std::memcpy(f.data() + 0x35, "TestFont", 8);
  std::memcpy(f.data() + 0x75, "Regular", 7);
  put_u16(f, 0xb6, first_glyph);
  put_u16(f, 0xb8, last_glyph);
  put_s32(f, 0xd4, 863);
  put_s32(f, 0xd8, -196);
  put_s32(f, 0xdc, 195);
  put_s32(f, 0xe0, 1202);
  put_s32(f, 0xe4, -727);
  put_s32(f, 0xe8, 18);
  put_s32(f, 0xec, 1585);
  put_s32(f, 0xf0, 1094);
  put_s32(f, 0xf4, 1455);
  put_s32(f, 0xf8, 1222);
  put_u16(f, 0xfc, 23);
  put_u16(f, 0xfe, 20);
  put_u16(f, 0x100, 4);
  f[0x102] = dim_count;
  f[0x103] = x_count;
  f[0x104] = y_count;
  f[0x105] = adv_count;
  put_s32(f, 0x16c, 0);
  put_s32(f, 0x170, 16);
  put_u32(f, 0x174, 1540);
  put_s32(f, 0x178, 32);
  put_s32(f, 0x17c, 32);

  f.insert(f.end(), tables.begin(), tables.end());
  f.insert(f.end(), map_bytes.begin(), map_bytes.end());
  f.insert(f.end(), ptr_bytes.begin(), ptr_bytes.end());
  f.insert(f.end(), glyph_data.begin(), glyph_data.end());
  return f;
}

bool read_whole_file(const std::filesystem::path& p, std::vector<uint8_t>& out) {
  std::FILE* f = std::fopen(p.string().c_str(), "rb");
  if (!f) return false;
  std::fseek(f, 0, SEEK_END);
  long n = std::ftell(f);
  std::fseek(f, 0, SEEK_SET);
  if (n < 0) {
    std::fclose(f);
    return false;
  }
  out.resize(static_cast<size_t>(n));
  bool ok = out.empty() || std::fread(out.data(), 1, out.size(), f) == out.size();
  std::fclose(f);
  return ok;
}

uint32_t rd32(const std::vector<uint8_t>& b, size_t off) {
  uint32_t v = 0;
  if (off + 4 <= b.size())
    std::memcpy(&v, b.data() + off, 4);
  return v;
}

struct RefRecord {
  uint32_t kind = 0;
  uint32_t a[4] = {};
  uint32_t ret = 0, err = 0, len = 0;
  size_t data = 0;
};

// Optional local-only comparison against captures from the real PSP.
void run_local_reference() {
  const std::filesystem::path root = GT_REPO_ROOT;
  const std::filesystem::path font_dir = root / "work" / "psp-fonts";
  const std::filesystem::path ref_path = root / "work" / "font-ref" / "ref.bin";
  if (!std::filesystem::exists(font_dir) || !std::filesystem::exists(ref_path)) {
    std::printf("local reference test skipped (need work/psp-fonts and work/font-ref/ref.bin)\n");
    return;
  }
  std::vector<uint8_t> ref;
  if (!read_whole_file(ref_path, ref) || ref.size() < 20 || std::memcmp(ref.data(), "GTFR", 4) != 0) {
    std::fprintf(stderr, "local reference: bad ref.bin\n");
    ++g_failures;
    return;
  }
  size_t pos = 4;
  uint32_t version = rd32(ref, pos);
  pos += 4;
  uint32_t nstyles = rd32(ref, pos);
  pos += 4;
  uint32_t list_ret = rd32(ref, pos);
  pos += 4;
  uint32_t list_err = rd32(ref, pos);
  pos += 4;
  (void)version;
  (void)list_ret;
  (void)list_err;
  if (pos + static_cast<size_t>(nstyles) * sizeof(Style) > ref.size()) {
    std::fprintf(stderr, "local reference: truncated styles\n");
    ++g_failures;
    return;
  }
  std::vector<Style> styles(nstyles);
  std::memcpy(styles.data(), ref.data() + pos, nstyles * sizeof(Style));
  pos += nstyles * sizeof(Style);

  std::vector<RefRecord> recs;
  while (pos + 32 <= ref.size()) {
    RefRecord r;
    r.kind = rd32(ref, pos);
    pos += 4;
    if (r.kind == 0xffffffffu) break;
    for (int i = 0; i < 4; ++i) {
      r.a[i] = rd32(ref, pos);
      pos += 4;
    }
    r.ret = rd32(ref, pos);
    pos += 4;
    r.err = rd32(ref, pos);
    pos += 4;
    r.len = rd32(ref, pos);
    pos += 4;
    if (pos + r.len > ref.size()) break;
    r.data = pos;
    pos += r.len;
    recs.push_back(r);
  }

  std::string lerr;
  auto lib = Library::load(font_dir, &lerr);
  if (!lib) {
    std::fprintf(stderr, "local reference: Library::load failed: %s\n", lerr.c_str());
    ++g_failures;
    return;
  }
  std::printf("local reference: %u PSP styles, library has %d fonts, %zu records\n", nstyles,
              lib->count(), recs.size());

  // Map PSP open index -> our library index using the FontInfo fontStyle names.
  std::vector<int> map(256, -1);
  for (const auto& r : recs) {
    if (r.kind != 3 || r.a[0] >= map.size() || r.len < 0x108) continue;
    const uint8_t* fi = ref.data() + r.data;
    char psp_file[65] = {};
    char psp_name[65] = {};
    std::memcpy(psp_file, fi + 0xbc, 64);
    std::memcpy(psp_name, fi + 0x7c, 64);
    int found = -1;
    for (int i = 0; i < lib->count(); ++i) {
      if (psp_file[0] && lib->entry(i).file_name == psp_file) {
        found = i;
        break;
      }
    }
    if (found < 0) {
      for (int i = 0; i < lib->count(); ++i) {
        FontInfo my;
        lib->font(i).fill_font_info(my);
        if (std::memcmp(my.font_style.font_name, psp_name, 64) == 0) {
          found = i;
          break;
        }
      }
    }
    if (found < 0 && static_cast<int>(r.a[0]) < lib->count()) found = static_cast<int>(r.a[0]);
    map[r.a[0]] = found;
  }

  int find_bad = 0, fi_bad = 0, ci_bad = 0, gl_bad = 0;
  std::map<std::pair<std::string, uint32_t>, uint32_t> allocs;  // (call, size) -> count, as alloc.log
  int n_find = 0, n_fi = 0, n_ci = 0, n_gl = 0;
  int shown = 0;
  auto show = [&](const char* what, const RefRecord& r, const char* detail) {
    if (shown++ < 25)
      std::fprintf(stderr, "local ref mismatch %s kind=%u a0=%u a1=%u a2=%u ret=%u err=%u: %s\n",
                   what, r.kind, r.a[0], r.a[1], r.a[2], r.ret, r.err, detail);
  };

  for (const auto& r : recs) {
    if (r.kind == 1) {
      ++n_find;
      if (r.len < sizeof(Style)) continue;
      Style req;
      std::memcpy(&req, ref.data() + r.data, sizeof(Style));
      int mine = lib->find_optimum(req);
      if (mine != static_cast<int>(r.ret)) {
        ++find_bad;
        char d[96];
        std::snprintf(d, sizeof(d), "psp=%u mine=%d (fam=%u style=%u w=%g lang=%u)", r.ret,
                      mine, req.family, req.style, req.width, req.language);
        show("find_optimum", r, d);
      }
    } else if (r.kind == 3) {
      ++n_fi;
      int mi = r.a[0] < map.size() ? map[r.a[0]] : -1;
      if (mi < 0 || r.len < sizeof(FontInfo)) {
        ++fi_bad;
        show("font_info", r, "unmapped font");
        continue;
      }
      FontInfo mine = lib->font_info(mi);
      if (std::memcmp(&mine, ref.data() + r.data, sizeof(FontInfo)) != 0) {
        ++fi_bad;
        char d[128];
        size_t k = 0;
        const uint8_t* p = ref.data() + r.data;
        const uint8_t* q = reinterpret_cast<const uint8_t*>(&mine);
        while (k < sizeof(FontInfo) && p[k] == q[k]) ++k;
        std::snprintf(d, sizeof(d), "first diff at 0x%zx psp=%02x mine=%02x", k, p[k], q[k]);
        show("font_info", r, d);
      }
    } else if (r.kind == 4) {
      ++n_ci;
      int mi = r.a[0] < map.size() ? map[r.a[0]] : -1;
      if (mi < 0) continue;
      uint16_t code = static_cast<uint16_t>(r.a[1]);
      uint16_t alt = static_cast<uint16_t>(r.a[2]);
      for (const auto& [packed, bitmap] : lib->font(mi).glyph_buffer_sizes(code, alt, false)) {
        ++allocs[{"getcharinfo", packed}];
        ++allocs[{"getcharinfo", bitmap}];
      }
      CharInfo ci;
      bool ok = lib->font(mi).get_char_info(code, alt, ci);
      bool psp_ok = r.ret == 0;
      bool ok_expect = (ok || !psp_ok) || psp_ok;  // PSP returns 0 with zeroed data on miss
      if (!psp_ok || r.len < sizeof(CharInfo) ||
          std::memcmp(&ci, ref.data() + r.data, sizeof(CharInfo)) != 0) {
        if (ok_expect) {
          ++ci_bad;
          char d[128];
          if (!psp_ok)
            std::snprintf(d, sizeof(d), "ok mine=%d psp=%d", ok, psp_ok);
          else {
            size_t k = 0;
            const uint8_t* p = ref.data() + r.data;
            const uint8_t* q = reinterpret_cast<const uint8_t*>(&ci);
            while (k < sizeof(CharInfo) && p[k] == q[k]) ++k;
            std::snprintf(d, sizeof(d), "code=%u first diff at 0x%zx psp=%02x mine=%02x", code,
                          k, p[k], q[k]);
          }
          show("char_info", r, d);
        }
      }
    } else if (r.kind == 5) {
      ++n_gl;
      int mi = r.a[0] < map.size() ? map[r.a[0]] : -1;
      if (mi < 0 || r.len < 48) continue;
      const uint8_t* p = ref.data() + r.data;
      uint32_t pf; int32_t gx, gy;
      uint32_t bw, bh, bpl, clip_flag; int32_t cx, cy;
      uint32_t cw, ch, blen;
      std::memcpy(&pf, p + 0, 4);
      std::memcpy(&gx, p + 4, 4);
      std::memcpy(&gy, p + 8, 4);
      std::memcpy(&bw, p + 12, 4);
      std::memcpy(&bh, p + 16, 4);
      std::memcpy(&bpl, p + 20, 4);
      std::memcpy(&clip_flag, p + 24, 4);
      std::memcpy(&cx, p + 28, 4);
      std::memcpy(&cy, p + 32, 4);
      std::memcpy(&cw, p + 36, 4);
      std::memcpy(&ch, p + 40, 4);
      std::memcpy(&blen, p + 44, 4);
      if (r.len < 48 + blen) continue;
      const uint8_t* psp_buf = ref.data() + r.data + 48;
      std::vector<uint8_t> buf(blen);
      for (uint32_t i = 0; i < blen; ++i) buf[i] = static_cast<uint8_t>(i * 37 + 11);
      GlyphImage img{};
      img.pixel_format = pf;
      img.x = gx;
      img.y = gy;
      img.width = static_cast<uint16_t>(bw);
      img.height = static_cast<uint16_t>(bh);
      img.bytes_per_line = static_cast<uint16_t>(bpl);
      img.unknown = 0;
      uint16_t code = static_cast<uint16_t>(r.a[1]);
      uint16_t alt = static_cast<uint16_t>(r.a[3]);
      bool ok;
      if (clip_flag)
        ok = lib->font(mi).draw_glyph(code, alt, img, buf.data(), buf.size(), cx, cy,
                                      static_cast<int>(cw), static_cast<int>(ch));
      else
        ok = lib->font(mi).draw_glyph(code, alt, img, buf.data(), buf.size());
      bool psp_ok = r.ret == 0;
      bool same_buf = blen > 0 && std::memcmp(buf.data(), psp_buf, blen) == 0;
      if (ok != psp_ok || !same_buf) {
        ++gl_bad;
        char d[192];
        if (ok != psp_ok) {
          std::snprintf(d, sizeof(d),
                        "code=%u pf=%u x=%d y=%d clip=%u(%d,%d,%u,%u) ok mine=%d psp=%d", code,
                        pf, gx, gy, clip_flag, cx, cy, cw, ch, ok, psp_ok);
        } else {
          uint32_t k = 0;
          while (k < blen && buf[k] == psp_buf[k]) ++k;
          std::snprintf(d, sizeof(d),
                        "code=%u pf=%u x=%d y=%d clip=%u(%d,%d,%u,%u) buf diff at %u psp=%02x "
                        "mine=%02x",
                        code, pf, gx, gy, clip_flag, cx, cy, cw, ch, k,
                        k < blen ? psp_buf[k] : 0, k < blen ? buf[k] : 0);
        }
        show("glyph", r, d);
      }
    }
  }
  std::printf(
      "local reference: find %d/%d bad, font_info %d/%d bad, char_info %d/%d bad, glyph "
      "%d/%d bad\n",
      find_bad, n_find, fi_bad, n_fi, ci_bad, n_ci, gl_bad, n_gl);
  if (find_bad || fi_bad || ci_bad || gl_bad) ++g_failures;

  // Allocation callbacks the probe counted per call and size. Its table held 512 rows, so sizes can be
  // missing from the log, but every row in it is complete.
  for (int i = 0; i < lib->count(); ++i)
    for (uint32_t size : lib->font(i).open_table_sizes()) ++allocs[{"open_m0_i" + std::to_string(i), size}];
  std::ifstream log(root / "work" / "font-ref" / "alloc.log");
  int rows = 0, rows_bad = 0;
  for (std::string line; std::getline(log, line);) {
    char tag[40];
    unsigned size, count, frees;
    if (std::sscanf(line.c_str(), "tag=%39s size=%u alloc=%u free=%u", tag, &size, &count, &frees) != 4) continue;
    if (std::strcmp(tag, "getcharinfo") != 0 && std::strncmp(tag, "open_m0_", 8) != 0) continue;
    ++rows;
    if (allocs[{tag, size}] != count) {
      ++rows_bad;
      std::printf("alloc %s size %u: psp %u mine %u\n", tag, size, count, allocs[{tag, size}]);
    }
  }
  std::printf("local reference: alloc callbacks %d/%d rows bad\n", rows_bad, rows);
  if (rows_bad) ++g_failures;
}

}  // namespace

int main() {
  std::vector<uint8_t> bytes = build_fixture();
  auto font = PgfFont::parse(bytes, "test.pgf");
  CHECK(font != nullptr);
  if (!font) return 1;
  CHECK(font->glyph_count() == 4);
  CHECK(font->char_map_length() == 5);
  CHECK(font->first_glyph() == 0x41);
  CHECK(font->last_glyph() == 0x45);
  CHECK(font->has_char('A'));
  CHECK(font->has_char('B'));
  CHECK(font->has_char('C'));
  CHECK(font->has_char('D'));
  CHECK(!font->has_char('E'));
  CHECK(!font->has_char(0x40));

  CharInfo ci;
  CHECK(font->get_char_info('A', 0x5f, ci));
  CHECK(ci.width == 4 && ci.height == 3);
  CHECK(ci.x == 1 && ci.y == -2);
  CHECK(ci.data.width == 256 && ci.data.height == 192);
  CHECK(ci.data.top == 448 && ci.data.bottom == 256);
  CHECK(ci.data.shift_x == 64 && ci.data.shift_y == 448);
  CHECK(ci.data.shift_vert_x == -32 && ci.data.shift_vert_y == 512);
  CHECK(ci.data.h_shift == 640 && ci.data.v_shift == 64);

  CHECK(font->get_char_info('B', 0x5f, ci));
  CHECK(ci.x == -64 && ci.y == 63);
  CHECK(ci.data.width == 640 && ci.data.height == 640);
  CHECK(ci.data.shift_x == 0 && ci.data.shift_y == 448);
  CHECK(ci.data.h_shift == 512 && ci.data.v_shift == 0);

  CHECK(font->get_char_info('C', 0x5f, ci));
  CHECK(ci.data.width == 640 && ci.data.height == 0);

  CHECK(font->get_char_info('E', 'A', ci));
  CHECK(ci.width == 4 && ci.height == 3);
  CHECK(!font->get_char_info(0x40, 'A', ci));
  CHECK(ci.width == 0 && ci.height == 0);

  GlyphImage img{};
  img.pixel_format = kPixel8;
  img.x = 0;
  img.y = 0;
  img.width = 16;
  img.height = 4;
  img.bytes_per_line = 16;
  std::vector<uint8_t> buf(16 * 4, 0x00);
  CHECK(font->draw_glyph('C', 0x5f, img, buf.data(), buf.size()));
  CHECK(buf[0] == 170 && buf[1] == 85 && buf[2] == 0 && buf[3] == 0);
  CHECK(buf[4] == 0);

  // Additive saturation into a prefilled destination.
  std::fill(buf.begin(), buf.end(), 100);
  CHECK(font->draw_glyph('C', 0x5f, img, buf.data(), buf.size()));
  CHECK(buf[0] == 255 && buf[1] == 185);

  std::fill(buf.begin(), buf.end(), 0);
  img.x = 32;
  CHECK(font->draw_glyph('C', 0x5f, img, buf.data(), buf.size()));
  CHECK(buf[0] == 85 && buf[1] == 128 && buf[2] == 42 && buf[3] == 0 && buf[4] == 0);
  CHECK(buf[5] == 0);

  img.x = 0;
  img.y = 0;
  img.pixel_format = kPixelL4;
  img.width = 8;
  img.height = 4;
  img.bytes_per_line = 4;
  std::vector<uint8_t> l4(4 * 4, 0x00);
  CHECK(font->draw_glyph('A', 0x5f, img, l4.data(), l4.size()));
  CHECK(l4[0] == 0x11 && l4[1] == 0x22 && l4[2] == 0x00 && l4[3] == 0x00);
  CHECK(l4[4] == 0x03 && l4[5] == 0x00);
  CHECK(l4[8] == 0xff && l4[9] == 0x5f);

  // Additive saturation per 4-bit nibble.
  std::fill(l4.begin(), l4.end(), 0xab);
  CHECK(font->draw_glyph('A', 0x5f, img, l4.data(), l4.size()));
  CHECK(l4[0] == 0xbc && l4[1] == 0xcd);
  CHECK(l4[8] == 0xff && l4[9] == 0xff);

  // Row order 2 (B): row0 = 1,3,15; row1 = 1,0,15; row2 = 2,0,15; row3 = 2,0,5
  std::fill(l4.begin(), l4.end(), 0x00);
  img.pixel_format = kPixelL4;
  CHECK(font->draw_glyph('B', 0x5f, img, l4.data(), l4.size()));
  CHECK(l4[0] == 0x31 && l4[1] == 0x0f);
  CHECK(l4[4] == 0x01 && l4[5] == 0x0f);
  CHECK(l4[8] == 0x02 && l4[9] == 0x0f);
  CHECK(l4[12] == 0x02 && l4[13] == 0x05);

  // R4/24/32 are no-ops on the PSP rasteriser.
  std::fill(l4.begin(), l4.end(), 0xab);
  img.pixel_format = kPixelR4;
  CHECK(font->draw_glyph('B', 0x5f, img, l4.data(), l4.size()));
  CHECK(l4[0] == 0xab && l4[1] == 0xab);

  std::fill(buf.begin(), buf.end(), 0xcc);
  img.pixel_format = kPixel8;
  img.width = 16;
  img.height = 4;
  img.bytes_per_line = 16;
  std::fill(buf.begin(), buf.end(), 0);
  CHECK(font->draw_glyph('A', 0x5f, img, buf.data(), buf.size(), 1, 0, 2, 2));
  CHECK(buf[0] == 0 && buf[1] == 17 && buf[2] == 34 && buf[3] == 0);
  CHECK(buf[16] == 0 && buf[17] == 0 && buf[18] == 0 && buf[19] == 0);

  // Missing glyph, zero buffer dimensions and unknown pixel formats succeed
  // without writing (real sceLibFont behaviour).
  std::fill(buf.begin(), buf.end(), 0xcc);
  CHECK(font->draw_glyph(0x40, 0x5f, img, buf.data(), buf.size()));
  CHECK(buf[0] == 0xcc);
  img.width = 0;
  img.x = 0;
  CHECK(font->draw_glyph('A', 0x5f, img, buf.data(), buf.size()));
  CHECK(buf[0] == 0xcc);
  img.width = 16;
  img.pixel_format = 9;
  CHECK(font->draw_glyph('A', 0x5f, img, buf.data(), buf.size()));
  CHECK(buf[0] == 0xcc);

  auto bad = bytes;
  bad[0x04] = 'X';
  CHECK(!PgfFont::parse(bad, "bad.pgf"));
  bad = bytes;
  bad.resize(391);
  CHECK(!PgfFont::parse(bad, "bad.pgf"));

  run_local_reference();

  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("font_tests: all checks passed\n");
  return 0;
}
