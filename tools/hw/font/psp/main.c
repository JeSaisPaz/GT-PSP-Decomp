/* fontprobe: dumps the owner's own flash0:/font PGF files through PSPLink host0,
 * and records reference outputs of the real sceLibFont for the PGF parser /
 * glyph rasteriser. Results are local-only (work/psp-fonts, work/font-ref).
 *
 * Usage: ./gtfont/fontprobe.prx dump
 *        ./gtfont/fontprobe.prx ref
 */
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <pspkernel.h>
#include <pspiofilemgr.h>
#include <pspfont.h>

PSP_MODULE_INFO("gt_fontprobe", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

_Static_assert(sizeof(SceFontStyle) == 0xA8, "SceFontStyle size");
_Static_assert(sizeof(SceFontInfo) == 0x108, "SceFontInfo size");
_Static_assert(sizeof(SceFontCharacterInfo) == 0x3C, "SceFontCharacterInfo size");
_Static_assert(sizeof(SceFontImageBuffer) == 0x18, "SceFontImageBuffer size");

/* ---------------- dump mode ---------------- */

static int copy_flash_file(const char* src_path, const char* host_path, FILE* log) {
  SceUID fd = sceIoOpen(src_path, PSP_O_RDONLY, 0777);
  if (fd < 0) {
    fprintf(log, "open %s failed 0x%08x\n", src_path, (unsigned)fd);
    return 0;
  }
  FILE* out = fopen(host_path, "wb");
  if (!out) {
    fprintf(log, "fopen %s failed\n", host_path);
    sceIoClose(fd);
    return 0;
  }
  static unsigned char buf[65536];
  unsigned total = 0;
  for (;;) {
    int n = sceIoRead(fd, buf, sizeof(buf));
    if (n <= 0) break;
    if (fwrite(buf, 1, (size_t)n, out) != (size_t)n) {
      fprintf(log, "write %s failed at %u\n", host_path, total);
      break;
    }
    total += (unsigned)n;
  }
  fclose(out);
  sceIoClose(fd);
  fprintf(log, "copied %s -> %s (%u bytes)\n", src_path, host_path, total);
  return 1;
}

static int do_dump(void) {
  FILE* log = fopen("host0:/gtfont/dump.log", "w");
  if (!log) return 1;
  SceUID dfd = sceIoDopen("flash0:/font");
  if (dfd < 0) {
    fprintf(log, "sceIoDopen flash0:/font failed 0x%08x\n", (unsigned)dfd);
    fclose(log);
    return 1;
  }
  SceIoDirent de;
  memset(&de, 0, sizeof(de));
  int count = 0;
  while (sceIoDread(dfd, &de) > 0) {
    const char* name = de.d_name;
    size_t len = strlen(name);
    if (len > 4 && strcmp(name + len - 4, ".pgf") == 0) {
      char src[256], dst[256];
      snprintf(src, sizeof(src), "flash0:/font/%s", name);
      snprintf(dst, sizeof(dst), "host0:/gtfont/fonts/%s", name);
      if (copy_flash_file(src, dst, log)) count++;
    }
    memset(&de, 0, sizeof(de));
  }
  sceIoDclose(dfd);
  fprintf(log, "done %d files\n", count);
  fclose(log);
  return 0;
}

/* ---------------- reference capture mode ---------------- */

static const unsigned short kChars[] = {
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c,
    0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
    0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46,
    0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53,
    0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60,
    0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d,
    0x6e, 0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a,
    0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x00, 0xa0, 0xe9, 0x3042, 0x3000, 0x4e00, 0xac00,
    0xff1f, 0x2603, 0xffff,
};
static const unsigned short kSpecialChars[] = {'A', 'g', 'W', '!', '_', 0xe9, 0x3042, 0x4e00};

struct AllocStat {
  char tag[40];
  unsigned size;
  unsigned allocs;
  unsigned frees;
};
static struct AllocStat g_stats[512];
static int g_nstats = 0;
static char g_tag[40] = "init";
static FILE* g_alloc_log = NULL;

static void set_tag(const char* t) {
  strncpy(g_tag, t, sizeof(g_tag) - 1);
  g_tag[sizeof(g_tag) - 1] = 0;
}

static void alloc_note(const char* kind, unsigned size) {
  for (int i = 0; i < g_nstats; ++i) {
    if (g_stats[i].size == size && strcmp(g_stats[i].tag, g_tag) == 0) {
      if (kind[0] == 'A') g_stats[i].allocs++; else g_stats[i].frees++;
      return;
    }
  }
  if (g_nstats < 512) {
    struct AllocStat* s = &g_stats[g_nstats++];
    memset(s, 0, sizeof(*s));
    strncpy(s->tag, g_tag, sizeof(s->tag) - 1);
    s->size = size;
    if (kind[0] == 'A') s->allocs++; else s->frees++;
  }
}

static void* probe_alloc(void* data, unsigned int size) {
  (void)data;
  alloc_note("A", size);
  if (size == 0) size = 16;
  return memalign(16, size);
}
static void probe_free(void* data, void* pointer) {
  (void)data;
  if (!pointer) return;
  alloc_note("F", 0);
  /* Size unknown here; record a generic free count under size 0. */
  free(pointer);
}

static FILE* g_out;

static void wu32(unsigned v) {
  unsigned char b[4] = {(unsigned char)v, (unsigned char)(v >> 8), (unsigned char)(v >> 16),
                        (unsigned char)(v >> 24)};
  fwrite(b, 1, 4, g_out);
}
static void wbytes(const void* p, unsigned n) {
  if (n) fwrite(p, 1, n, g_out);
}
static void begin_rec(unsigned kind) { wu32(kind); }
static void end_rec(unsigned a0, unsigned a1, unsigned a2, unsigned a3, unsigned ret,
                    unsigned err, const void* data, unsigned len) {
  wu32(a0);
  wu32(a1);
  wu32(a2);
  wu32(a3);
  wu32(ret);
  wu32(err);
  wu32(len);
  wbytes(data, len);
}

static void rec_find(unsigned id, const SceFontStyle* req, int ret, int err) {
  begin_rec(1);
  end_rec(id, req->family, req->style, req->language, (unsigned)ret, (unsigned)err, req,
          (unsigned)sizeof(SceFontStyle));
}

static void rec_open(unsigned index, unsigned mode, void* h, int err) {
  begin_rec(2);
  end_rec(index, mode, 0, 0, h ? 1 : 0, (unsigned)err, NULL, 0);
}

static void rec_font_info(unsigned index, unsigned mode, void* h) {
  SceFontInfo fi;
  memset(&fi, 0, sizeof(fi));
  set_tag("getfontinfo");
  int r = sceFontGetFontInfo(h, &fi);
  begin_rec(3);
  end_rec(index, mode, 0, 0, (unsigned)r, 0, &fi, (unsigned)sizeof(fi));
}

static void rec_char_info(unsigned index, void* h, unsigned short code, unsigned short alt) {
  SceFontCharacterInfo ci;
  memset(&ci, 0, sizeof(ci));
  set_tag("getcharinfo");
  int r = sceFontGetCharInfo(h, code, &ci);
  begin_rec(4);
  end_rec(index, code, alt, 0, (unsigned)r, 0, &ci, (unsigned)sizeof(ci));
}

struct GlyphReq {
  unsigned pixel_format;
  int x, y;
  unsigned buf_width, buf_height, bytes_per_line;
  unsigned clip_flag;
  int clip_x, clip_y;
  unsigned clip_width, clip_height;
  unsigned buffer_len;
};

static unsigned char g_glyph_buf[16384] __attribute__((aligned(64)));

static void fill_pattern(unsigned len) {
  for (unsigned i = 0; i < len; ++i) g_glyph_buf[i] = (unsigned char)(i * 37 + 11);
}

static void rec_glyph(unsigned index, void* h, unsigned short code, unsigned short alt,
                      unsigned pixel_format, int x, int y, unsigned bw, unsigned bh,
                      unsigned bpl, unsigned clip_flag, int cx, int cy, unsigned cw,
                      unsigned ch) {
  unsigned len = bpl * bh;
  if (len > sizeof(g_glyph_buf)) len = sizeof(g_glyph_buf);
  fill_pattern(len);
  SceFontImageBuffer img;
  memset(&img, 0, sizeof(img));
  img.pixelFormat = pixel_format;
  img.x = x;
  img.y = y;
  img.size.width = (unsigned short)bw;
  img.size.height = (unsigned short)bh;
  img.bytesPerLine = (unsigned short)bpl;
  img.unknown = 0;
  img.data = g_glyph_buf;
  set_tag("glyph");
  int r;
  if (clip_flag)
    r = sceFontGetCharGlyphImage_Clip(h, code, &img, cx, cy, cw, ch);
  else
    r = sceFontGetCharGlyphImage(h, code, &img);
  struct GlyphReq req;
  memset(&req, 0, sizeof(req));
  req.pixel_format = pixel_format;
  req.x = x;
  req.y = y;
  req.buf_width = bw;
  req.buf_height = bh;
  req.bytes_per_line = bpl;
  req.clip_flag = clip_flag;
  req.clip_x = cx;
  req.clip_y = cy;
  req.clip_width = cw;
  req.clip_height = ch;
  req.buffer_len = len;
  begin_rec(5);
  /* header data: GlyphReq followed by buffer */
  wu32(index);
  wu32(code);
  wu32(clip_flag);
  wu32(alt);
  wu32((unsigned)r);
  wu32(0);
  wu32((unsigned)(sizeof(struct GlyphReq) + len));
  wbytes(&req, sizeof(req));
  wbytes(g_glyph_buf, len);
}

static void build_style(SceFontStyle* s, int family, int style, float width, int language) {
  memset(s, 0, sizeof(*s));
  s->width = width;
  s->height = 0.0f;
  s->xResolution = 0.0f;
  s->yResolution = 0.0f;
  s->weight = 0.0f;
  s->family = (unsigned short)family;
  s->style = (unsigned short)style;
  s->subStyle = 0;
  s->language = (unsigned short)language;
  s->region = 0;
  s->country = 0;
}

static int do_ref(void) {
  g_alloc_log = fopen("host0:/gtfont/alloc.log", "w");
  g_out = fopen("host0:/gtfont/ref.bin", "wb");
  if (!g_out) return 1;

  /* Header: magic, version, nstyles, list_ret, list_err, then styles. */
  const char magic[4] = {'G', 'T', 'F', 'R'};
  fwrite(magic, 1, 4, g_out);
  wu32(1);

  SceFontLibData lib_data;
  memset(&lib_data, 0, sizeof(lib_data));
  lib_data.unknown = (void*)0x1234;
  lib_data.maxFonts = 8;
  lib_data.cache = NULL;
  lib_data.alloc = probe_alloc;
  lib_data.free = probe_free;
  int err = 0;
  set_tag("newlib");
  void* lib = sceFontNewLib(&lib_data, &err);
  if (!lib) {
    wu32(0);
    wu32(0);
    wu32((unsigned)err);
    fclose(g_out);
    if (g_alloc_log) fclose(g_alloc_log);
    return 1;
  }

  SceFontStyle styles[32];
  memset(styles, 0, sizeof(styles));
  set_tag("getnumfontlist");
  int n = sceFontGetNumFontList(lib, &err);
  if (n < 0) n = 0;
  if (n > 32) n = 32;
  int list_err = 0;
  int list_ret = 0;
  if (n > 0) {
    set_tag("getfontlist");
    list_ret = sceFontGetFontList(lib, styles, n);
    list_err = 0;
  }
  wu32((unsigned)n);
  wu32((unsigned)list_ret);
  wu32((unsigned)list_err);
  for (int i = 0; i < n; ++i) wbytes(&styles[i], (unsigned)sizeof(SceFontStyle));

  /* Per-index font info through GetFontInfoByIndexNumber. */
  for (int i = 0; i < n; ++i) {
    SceFontStyle st;
    memset(&st, 0, sizeof(st));
    set_tag("getfontinfobyidx");
    int r = sceFontGetFontInfoByIndexNumber(lib, &st, i);
    begin_rec(6);
    end_rec((unsigned)i, 0, 0, 0, (unsigned)r, 0, &st, (unsigned)sizeof(st));
  }

  /* Open attempts for indices 0..n in modes 0 and 1. */
  int openable[33];
  memset(openable, 0, sizeof(openable));
  for (int i = 0; i <= n; ++i) {
    char tag[40];
    snprintf(tag, sizeof(tag), "open_m0_i%d", i);
    set_tag(tag);
    int oerr = 0;
    void* h = sceFontOpen(lib, i, 0, &oerr);
    rec_open((unsigned)i, 0, h, oerr);
    if (h) {
      openable[i] = 1;
      rec_font_info((unsigned)i, 0, h);
      set_tag("close");
      sceFontClose(h);
    }
  }
  for (int i = 0; i <= n; ++i) {
    if (!openable[i]) continue;
    char tag[40];
    snprintf(tag, sizeof(tag), "open_m1_i%d", i);
    set_tag(tag);
    int oerr = 0;
    void* h = sceFontOpen(lib, i, 1, &oerr);
    rec_open((unsigned)i, 1, h, oerr);
    if (h) {
      set_tag("close");
      sceFontClose(h);
    }
  }

  /* Game style FindOptimumFont queries. */
  struct {
    int family, style;
    float width;
    int language;
  } game_styles[8] = {
      {1, 1, 10.0f, 2}, {1, 2, 10.0f, 2}, {1, 5, 10.0f, 2}, {1, 6, 10.0f, 2},
      {2, 1, 10.0f, 2}, {2, 2, 10.0f, 2}, {2, 5, 10.0f, 2}, {2, 6, 10.0f, 2},
  };
  int game_find_idx[8];
  for (int s = 0; s < 8; ++s) {
    SceFontStyle req;
    build_style(&req, game_styles[s].family, game_styles[s].style, game_styles[s].width,
                game_styles[s].language);
    set_tag("findopt");
    int fe = 0;
    int fi = sceFontFindOptimumFont(lib, &req, &fe);
    game_find_idx[s] = fi;
    rec_find((unsigned)s, &req, fi, fe);
  }

  /* Extra FindOptimumFont probes to pin the matching algorithm. */
  {
    struct {
      int id, family, style, language;
      float width;
    } extra[] = {
        {100, 0, 0, 0, 0.0f},   {101, 1, 1, 0, 0.0f},   {102, 2, 1, 0, 0.0f},
        {103, 1, 3, 2, 10.0f},  {104, 1, 7, 2, 10.0f},  {105, 1, 1, 2, 8.0f},
        {106, 1, 1, 2, 12.0f},  {107, 1, 1, 2, 14.0f},  {108, 1, 1, 2, 0.0f},
        {109, 0, 1, 2, 10.0f},  {110, 3, 1, 2, 10.0f},  {111, 1, 0, 2, 10.0f},
        {112, 1, 1, 1, 10.0f},  {113, 1, 1, 4, 10.0f},  {114, 2, 6, 2, 10.0f},
        {115, 1, 2, 2, 10.0f},  {116, 2, 2, 2, 10.0f},  {117, 1, 6, 2, 10.0f},
    };
    for (unsigned e = 0; e < sizeof(extra) / sizeof(extra[0]); ++e) {
      SceFontStyle req;
      build_style(&req, extra[e].family, extra[e].style, extra[e].width, extra[e].language);
      set_tag("findopt");
      int fe = 0;
      int fi = sceFontFindOptimumFont(lib, &req, &fe);
      rec_find((unsigned)extra[e].id, &req, fi, fe);
    }
  }

  /* Special-case formats/clips are captured for the game-selected fonts. */
  int is_game_font[34];
  memset(is_game_font, 0, sizeof(is_game_font));
  int any_game = 0;
  for (int s = 0; s < 8; ++s) {
    int idx = game_find_idx[s];
    if (idx >= 0 && idx <= n && openable[idx]) {
      is_game_font[idx] = 1;
      any_game = 1;
    }
  }
  if (!any_game) {
    for (int i = 0; i <= n; ++i) is_game_font[i] = openable[i];
  }

  /* Per-font captures for every openable index. */
  for (int i = 0; i <= n; ++i) {
    if (!openable[i]) continue;
    char tag[40];
    snprintf(tag, sizeof(tag), "open_cap_i%d", i);
    set_tag(tag);
    int oerr = 0;
    void* h = sceFontOpen(lib, i, 0, &oerr);
    if (!h) continue;
    SceFontInfo fi;
    memset(&fi, 0, sizeof(fi));
    set_tag("getfontinfo");
    sceFontGetFontInfo(h, &fi);

    /* Per-character Info + a game-like L4 clipped glyph image. */
    unsigned maxw = fi.maxWidth;
    if (maxw < 4) maxw = 4;
    if (maxw > 120) maxw = 120;
    unsigned bw = (maxw + 3) & ~3u;
    unsigned bh = (unsigned)fi.maxHeight + 2;
    if (bh < 4) bh = 4;
    if (bh > 120) bh = 120;
    unsigned bpl = bw / 2;
    for (unsigned ci = 0; ci < sizeof(kChars) / sizeof(kChars[0]); ++ci) {
      unsigned short code = kChars[ci];
      rec_char_info((unsigned)i, h, code, 0x5f);
      rec_glyph((unsigned)i, h, code, 0x5f, SCE_FONT_PIXEL_FORMAT_L4, 0, 0, bw, bh, bpl, 1, 0,
                0, bw, bh);
    }

    /* Special glyph cases: all formats, clips and pen positions. */
    if (is_game_font[i]) {
      for (unsigned sc = 0; sc < sizeof(kSpecialChars) / sizeof(kSpecialChars[0]); ++sc) {
        unsigned short code = kSpecialChars[sc];
        rec_glyph((unsigned)i, h, code, 0x5f, 0, 0, 0, 32, 24, 16, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 0, 0, 0, 32, 24, 16, 0, 0, 0, 0, 0);
        rec_glyph((unsigned)i, h, code, 0x5f, 0, 0, 0, 32, 24, 16, 1, 3, 2, 10, 8);
        rec_glyph((unsigned)i, h, code, 0x5f, 1, 0, 0, 32, 24, 16, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 1, 32, 0, 32, 24, 16, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 2, 0, 0, 32, 24, 32, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 2, 32, 0, 32, 24, 32, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 2, 3 * 64 + 32, 2 * 64 + 16, 32, 24, 32, 1, 0, 0,
                  32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 3, 0, 0, 32, 24, 96, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 3, 32, 32, 32, 24, 96, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 4, 0, 0, 32, 24, 128, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 4, 32, 32, 32, 24, 128, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 0, -96, -32, 32, 24, 16, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 2, -96, -32, 32, 24, 32, 1, 0, 0, 32, 24);
        rec_glyph((unsigned)i, h, code, 0x5f, 0, 4 * 64 + 32, 2 * 64 + 16, 32, 24, 16, 1, 0, 0,
                  32, 24);
      }
    }

    /* Alternate-character-code behaviour on the first openable font. */
    if (i == game_find_idx[0] || i == 1) {
      set_tag("setalt");
      sceFontSetAltCharacterCode(lib, 0x41);
      rec_char_info((unsigned)i, h, 0x7f, 0x41);
      rec_glyph((unsigned)i, h, 0x7f, 0x41, 0, 0, 0, 32, 24, 16, 1, 0, 0, 32, 24);
      rec_char_info((unsigned)i, h, 0xffff, 0x41);
      set_tag("setalt");
      sceFontSetAltCharacterCode(lib, 0x5f);
    }

    set_tag("close");
    sceFontClose(h);
  }

  /* End marker. */
  wu32(0xffffffffu);
  fclose(g_out);
  g_out = NULL;

  if (g_alloc_log) {
    for (int i = 0; i < g_nstats; ++i) {
      fprintf(g_alloc_log, "tag=%s size=%u alloc=%u free=%u\n", g_stats[i].tag, g_stats[i].size,
              g_stats[i].allocs, g_stats[i].frees);
    }
    fclose(g_alloc_log);
    g_alloc_log = NULL;
  }

  set_tag("donelib");
  sceFontDoneLib(lib);
  return 0;
}

int main(int argc, char** argv) {
  const char* mode = argc > 1 ? argv[1] : "dump";
  if (strcmp(mode, "dump") == 0) return do_dump();
  if (strcmp(mode, "ref") == 0) return do_ref();
  return 2;
}
