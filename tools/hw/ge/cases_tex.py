"""GE hardware-truth cases: textures, sampling, sprites, texture functions, fog (GEExact, MIT).

All cases draw into a 480x272 8888 framebuffer cleared to 0xFF000000. Cells are
16x16 screen pixels (30 columns, 17 rows). Texture cases map a texture 1:1
across a cell (1 texel = 1 pixel) with a through-mode sprite, so pixel (x,y)
of a cell samples texel (x,y) with nearest filtering unless noted.

Families (all family='tex'): tex_formats, tex_clut_modes, tex_layout,
tex_sampling, tex_sprite_edge, tex_func, tex_alpha_colour, tex_perspective,
tex_fog.
"""
import struct

import gehw
from gehw import (FMT_8888, TC_U16, TC_F32, COL_8888, POS_S16, POS_F32,
                  vtype, f24)
from cases_core import ndc

COLS = 30
VT_THR_U16 = vtype(tc=TC_U16, col=COL_8888, pos=POS_S16, through=True)
VT_THR_F32UV = vtype(tc=TC_F32, col=COL_8888, pos=POS_S16, through=True)
VT_THR_F32POS = vtype(tc=TC_U16, col=COL_8888, pos=POS_F32, through=True)
VT_THR_F32POS_F32UV = vtype(tc=TC_F32, col=COL_8888, pos=POS_F32, through=True)
VT_3D_COL = vtype(col=COL_8888, pos=POS_F32)
VT_3D_TEX = vtype(tc=TC_F32, col=COL_8888, pos=POS_F32)

WHITE = 0xFFFFFFFF
BLACK_CLEAR = 0xFF000000


def cell_xy(i):
    return (i % COLS) * 16, (i // COLS) * 16


def palette():
    out = bytearray(1024)
    for i in range(256):
        r = (i * 37 + 11) & 255
        g = (i * 53 + 23) & 255
        b = (i * 71 + 5) & 255
        a = (i * 97 + 7) & 255
        struct.pack_into('<I', out, 4 * i, r | (g << 8) | (b << 16) | (a << 24))
    return bytes(out)


def swizzle(linear, row_bytes, height):
    pitch = max(row_bytes, 16)
    blocks = pitch // 16
    out = bytearray(blocks * ((height + 7) // 8) * 128)
    for y in range(height):
        for bx in range(blocks):
            src = linear[y * pitch + bx * 16:y * pitch + bx * 16 + 16]
            dst = ((y // 8) * blocks + bx) * 128 + (y % 8) * 16
            out[dst:dst + 16] = src
    return bytes(out)


def raw_tex(fmt, w=16, h=16, bufw=None, seed=0):
    """Deterministic raw texture bytes in the layout of our decoder."""
    if bufw is None:
        bufw = 32 if fmt == 4 else 16
    if fmt in (0, 1, 2):
        row_bytes = bufw * 2
        out = bytearray()
        for y in range(h):
            row = bytearray(row_bytes)
            for x in range(w):
                i = y * w + x
                if fmt == 0:
                    v = ((i * 197 + 37) & 31) | (((i * 53 + 11) & 63) << 5) | (((i * 29 + 7) & 31) << 11)
                elif fmt == 1:
                    v = ((i * 211 + 3) & 31) | (((i * 67 + 5) & 31) << 5) | (((i * 13 + 9) & 31) << 10) | ((1 if i % 3 else 0) << 15)
                else:
                    v = ((i * 43 + 1) & 15) | (((i * 71 + 2) & 15) << 4) | (((i * 23 + 3) & 15) << 8) | (((i * 89 + 4) & 15) << 12)
                struct.pack_into('<H', row, 2 * x, v)
            out += row
        return bytes(out)
    if fmt == 3:
        row_bytes = bufw * 4
        out = bytearray()
        for y in range(h):
            row = bytearray(row_bytes)
            for x in range(w):
                i = y * w + x
                r = (i * 17 + 3) & 255
                g = (i * 31 + 5) & 255
                b = (i * 47 + 7) & 255
                a = (i * 61 + 9) & 255
                struct.pack_into('<I', row, 4 * x, r | (g << 8) | (b << 16) | (a << 24))
            out += row
        return bytes(out)
    if fmt == 4:
        row_bytes = max(bufw // 2, (w + 1) // 2)
        out = bytearray()
        for y in range(h):
            row = bytearray(row_bytes)
            for x in range(w):
                idx = (y * 7 + x * 3 + seed) & 15
                if x & 1:
                    row[x // 2] |= idx << 4
                else:
                    row[x // 2] |= idx
            out += row
        return bytes(out)
    if fmt == 5:
        row_bytes = bufw
        out = bytearray()
        for y in range(h):
            row = bytearray(row_bytes)
            for x in range(w):
                row[x] = (y * 29 + x * 11 + seed) & 255
            out += row
        return bytes(out)
    if fmt == 6:
        row_bytes = bufw * 2
        out = bytearray()
        for y in range(h):
            row = bytearray(row_bytes)
            for x in range(w):
                v = (y * 251 + x * 47 + seed * 17) & 0xFFFF
                struct.pack_into('<H', row, 2 * x, v)
            out += row
        return bytes(out)
    if fmt == 7:
        row_bytes = bufw * 4
        out = bytearray()
        for y in range(h):
            row = bytearray(row_bytes)
            for x in range(w):
                v = (y * 1009 + x * 131 + seed * 7) & 0xFFFFFFFF
                struct.pack_into('<I', row, 4 * x, v)
            out += row
        return bytes(out)
    if fmt in (8, 9, 10):
        bpc = 8 if fmt == 8 else 16
        blocks_x = max(bufw // 4, 1)
        blocks_y = (h + 3) // 4
        out = bytearray()
        for by in range(blocks_y):
            for bx in range(blocks_x):
                bi = by * blocks_x + bx
                idx = bytes(((bi * 17 + 3) & 0xFF, (bi * 29 + 5) & 0xFF,
                             (bi * 43 + 7) & 0xFF, (bi * 59 + 9) & 0xFF))
                if bi & 1:
                    c1 = ((bi * 13 + 4) & 31) << 11 | ((bi * 7 + 9) & 63) << 5 | ((bi * 5 + 1) & 31)
                    c2 = ((bi * 3 + 2) & 31) << 11 | ((bi * 11 + 3) & 63) << 5 | ((bi * 9 + 6) & 31)
                else:
                    c1 = ((bi * 3 + 2) & 31) << 11 | ((bi * 11 + 3) & 63) << 5 | ((bi * 9 + 6) & 31)
                    c2 = ((bi * 13 + 4) & 31) << 11 | ((bi * 7 + 9) & 63) << 5 | ((bi * 5 + 1) & 31)
                block = bytearray(idx) + bytearray(struct.pack('<HH', c1, c2))
                if fmt == 9:
                    for yy in range(4):
                        word = 0
                        for xx in range(4):
                            word |= ((bi * 3 + yy * 5 + xx * 7) & 15) << (4 * xx)
                        block += struct.pack('<H', word)
                elif fmt == 10:
                    # PSP order: 6 index bytes at 8..13, endpoints at 14..15.
                    a0 = (bi * 37 + 17) & 0xFF
                    a1 = (bi * 71 + 29) & 0xFF
                    block += bytes(((bi * 3 + 1) & 255, (bi * 5 + 2) & 255, (bi * 7 + 3) & 255,
                                    (bi * 11 + 4) & 255, (bi * 13 + 5) & 255, (bi * 17 + 6) & 255,
                                    a0, a1))
                assert len(block) == bpc
                out += block
        return bytes(out)
    # invalid formats 11..15: give the sampler deterministic bytes anyway
    return bytes((i * 37 + seed) & 0xFF for i in range(max(bufw * 2, w * 2) * h))


def set_tex(s, addr, wlog, hlog, fmt, bufw, mode=0, filt=0, wrap=0, func=0x103,
            level=0, clut=0):
    s.cmd(0xC2, mode)
    s.cmd(0xC3, fmt)
    s.cmd(0xC5, clut)
    s.cmd(0xB8, wlog | (hlog << 8))
    s.cmd(0xA0, addr & 0xFFFFF0)
    s.cmd(0xA8, ((addr >> 8) & 0x0F0000) | (bufw & 0x7FF))
    s.cmd(0xC6, filt)
    s.cmd(0xC7, wrap)
    s.cmd(0xC8, level)
    s.cmd(0xC9, func)
    s.cmd(0x1E, 1)
    s.cmd(0xCB, 0)


def load_clut(s, addr):
    s.cmd(0xB1, (addr >> 8) & 0x0F0000)
    s.cmd(0xB0, addr & 0x00FFFFF0)
    s.cmd(0xC4, 32)  # 1024 bytes


def tex_rect(c, s, x0, y0, w, h, u0=0.0, v0=0.0, u1=16.0, v1=16.0,
             color=WHITE, vt=VT_THR_U16):
    vs = [dict(u=u0, v=v0, x=x0, y=y0, c=color),
          dict(u=u1, v=v1, x=x0 + w, y=y0 + h, c=color)]
    c.draw(vt, 6, vs, s)


def cell_frame(suite, name, desc):
    c = suite.case(name, 'tex', desc, fmt=FMT_8888)
    s = c.init()
    c.clear(BLACK_CLEAR)
    return c, s


# --------------------------------------------------------------------------
def tex_formats(suite):
    c, s = cell_frame(suite, 'tex_formats',
                      'decoded 16x16 texture per valid format 0..10 (565,5551,4444,8888,CLUT4/8/16/32,DXT1/3/5); '
                      'formats 11..15 hang the GE and are unit-test only')
    pal_addr = c.put_data(palette())
    load_clut(s, pal_addr)
    for fmt in range(11):
        bufw = 32 if fmt == 4 else 16
        addr = c.put_data(raw_tex(fmt, 16, 16, bufw, seed=fmt))
        clfmt = 0
        mask = 0
        if fmt == 4:
            clfmt, mask = 1, 0x0F
        elif fmt in (5, 6):
            clfmt, mask = 1, 0xFF
        elif fmt == 7:
            clfmt, mask = 3, 0xFF
        clut_word = clfmt | (mask << 8)
        set_tex(s, addr, 4, 4, fmt, bufw, clut=clut_word)
        x0, y0 = cell_xy(fmt)
        tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16)
        c.cells.append('format %d' % fmt)
    c.finish()


def tex_clut_modes(suite):
    c, s = cell_frame(suite, 'tex_clut_modes',
                      'CLUT index shift/mask/start, palette 5551 vs 8888, wrap, CLUT4/8/16/32')
    pal_addr = c.put_data(palette())
    load_clut(s, pal_addr)
    configs = [
        (5, 3, 0, 0xFF, 0, 'CLUT8 8888'),
        (5, 1, 0, 0xFF, 0, 'CLUT8 5551'),
        (5, 3, 4, 0x0F, 2, 'CLUT8 shift4 mask0F start2'),
        (5, 1, 0, 0xFF, 0x1F, 'CLUT8 5551 start1F wrap'),
        (5, 3, 2, 0x3F, 3, 'CLUT8 shift2 mask3F start3'),
        (4, 3, 0, 0x0F, 0, 'CLUT4 nibble 8888'),
        (4, 1, 0, 0x0F, 3, 'CLUT4 nibble 5551 start3'),
        (4, 3, 1, 0x07, 1, 'CLUT4 shift1 mask7 start1'),
        (6, 3, 0, 0xFF, 0, 'CLUT16 low byte 8888'),
        (6, 1, 8, 0xFF, 0, 'CLUT16 high byte 5551'),
        (7, 3, 0, 0xFF, 0, 'CLUT32 mask FF start0'),
        (7, 3, 16, 0xFF, 5, 'CLUT32 shift16 maskFF start5'),
    ]
    for i, (fmt, clfmt, shift, mask, start, desc) in enumerate(configs):
        bufw = 32 if fmt == 4 else 16
        addr = c.put_data(raw_tex(fmt, 16, 16, bufw, seed=i + 3))
        clut_word = clfmt | (shift << 2) | (mask << 8) | (start << 16)
        set_tex(s, addr, 4, 4, fmt, bufw, clut=clut_word)
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16)
        c.cells.append(desc)
    c.finish()


def tex_layout(suite):
    c, s = cell_frame(suite, 'tex_layout',
                      'TEXMODE swizzle pairs, TEXBUFWIDTH padding/alignment, scaled 8x8->16x16')
    pal_addr = c.put_data(palette())
    load_clut(s, pal_addr)
    i = 0
    # Swizzle pairs (linear vs swizzled), 16x16.
    for fmt, bufw in ((3, 16), (0, 16), (2, 16), (5, 16)):
        row_bytes = bufw * 4 if fmt == 3 else (bufw * 2 if fmt in (0, 1, 2) else bufw)
        lin = raw_tex(fmt, 16, 16, bufw, seed=fmt + 5)
        pitch = max(row_bytes, 16)
        if pitch != row_bytes:
            padded = bytearray()
            for y in range(16):
                padded += lin[y * row_bytes:(y + 1) * row_bytes].ljust(pitch, b'\0')
            lin = bytes(padded)
        swz = swizzle(lin, row_bytes, 16)
        clfmt, mask = (1, 0xFF) if fmt == 5 else (0, 0)
        clut_word = clfmt | (mask << 8)
        for mode, data, label in ((0, lin, 'linear'), (1, swz, 'swizzled')):
            addr = c.put_data(data)
            set_tex(s, addr, 4, 4, fmt, bufw, mode=mode, clut=clut_word)
            x0, y0 = cell_xy(i)
            tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16)
            c.cells.append('fmt%d %s' % (fmt, label))
            i += 1
    # Bufw padding/alignment and 8x8 textures stretched to 16x16.
    bufw_cases = [
        (3, 8, 16, 8, 16, '8888 w8 bufw16'),
        (3, 8, 8, 8, 10, '8888 w8 rawbufw10->8'),
        (0, 8, 16, 8, 16, '565 w8 bufw16'),
        (0, 8, 8, 8, 11, '565 w8 rawbufw11->8'),
        (4, 8, 32, 8, 32, 'CLUT4 w8 bufw32'),
        (8, 8, 8, 8, 8, 'DXT1 w8 bufw8'),
    ]
    for fmt, w, data_bufw, h, reg_bufw, desc in bufw_cases:
        data = raw_tex(fmt, w, h, data_bufw, seed=i + 11)
        addr = c.put_data(data)
        clfmt, mask = (3, 0x0F) if fmt == 4 else (0, 0)
        set_tex(s, addr, 3, 3, fmt, reg_bufw, clut=clfmt | (mask << 8))
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, 0, 0, w, h)
        c.cells.append(desc)
        i += 1
    c.finish()


def tex_sampling(suite):
    c, s = cell_frame(suite, 'tex_sampling',
                      'nearest/linear x wrap/clamp at fractional and scaled UV; constant-LOD min/mag select')
    tex_data = raw_tex(3, 16, 16, 16, seed=1)
    addr = c.put_data(tex_data)
    i = 0
    for filt, fl in ((0, 'near'), (0x100, 'lin')):
        for wrap, wl in ((0, 'rep'), (1, 'clU'), (0x100, 'clV'), (0x101, 'clUV')):
            set_tex(s, addr, 4, 4, 3, 16, filt=filt, wrap=wrap)
            x0, y0 = cell_xy(i)
            tex_rect(c, s, x0, y0, 16, 16, -1.5, -1.5, 17.5, 17.5, vt=VT_THR_F32UV)
            c.cells.append('%s %s fractional' % (fl, wl))
            i += 1
    # Scaled 2 texels/pixel, constant-LOD min/mag filter selection.
    lod_cases = [
        (0, 0x001, 'min filt LIN bias+1'),
        (0, 0x000, 'min filt NEAR bias+1'),
        ((0xF0 << 16) | 1, 0x100, 'mag filt LIN bias-1'),
        ((0xF0 << 16) | 1, 0x000, 'mag filt NEAR bias-1'),
        ((0x10 << 16) | 1, 0x001, 'bias+1 LIN mode1'),
        ((0x10 << 16) | 1, 0x101, 'bias+1 both LIN mode1'),
    ]
    for level, filt, desc in lod_cases:
        set_tex(s, addr, 4, 4, 3, 16, filt=filt, wrap=0, level=level)
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, -8.0, -8.0, 24.0, 24.0, vt=VT_THR_F32UV)
        c.cells.append(desc)
        i += 1
    c.finish()


def tex_sprite_edge(suite):
    c, s = cell_frame(suite, 'tex_sprite_edge',
                      '16 1x1-px sprites at left-edge frac k/16 (k=0..15) with 2-texel stripe; '
                      'k=9 first-column (+6 vs +7), k=0 centre (+8 vs +7)')
    # 2x1 stripe: texel 0 red, texel 1 green; pad row to 16 bytes for bufw=4.
    data = struct.pack('<II', 0xFF0000FF, 0xFF00FF00) + b'\0' * 8
    addr = c.put_data(data)
    set_tex(s, addr, 1, 0, 3, 4, filt=0, wrap=0)
    for k in range(16):
        x0, y0 = cell_xy(k)
        left = x0 + 4 + k / 16.0
        top = y0 + 4.0
        vs = [dict(u=0, v=0, x=left, y=top, c=0xFFFFFFFF),
              dict(u=2, v=1, x=left + 1.0, y=top + 1.0, c=0xFFFFFFFF)]
        c.draw(VT_THR_F32POS, 6, vs)
        c.cells.append('k=%d' % k)
    c.finish()


def tex_func(suite):
    c, s = cell_frame(suite, 'tex_func',
                      'TEXFUNC 0..7 x tex_use_alpha x double colour with env colour')
    tex_data = raw_tex(3, 16, 16, 16, seed=2)
    addr = c.put_data(tex_data)
    i = 0
    for func in range(8):
        for use_alpha in (0, 1):
            for double in (0, 1):
                word = func | (use_alpha << 8) | (double << 16)
                set_tex(s, addr, 4, 4, 3, 16, func=word)
                s.cmd(0xCA, 0x00A06020)
                x0, y0 = cell_xy(i)
                tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16,
                         color=0xC04080FF, vt=VT_THR_U16)
                c.cells.append('f%d a%d d%d' % (func, use_alpha, double))
                i += 1
    c.finish()


def tex_alpha_colour(suite):
    c, s = cell_frame(suite, 'tex_alpha_colour',
                      'alpha test funcs/ref/mask and colour test funcs/ref/mask on textured sprites')
    tex_data = raw_tex(3, 16, 16, 16, seed=4)
    addr = c.put_data(tex_data)
    set_tex(s, addr, 4, 4, 3, 16, func=0x103)
    i = 0
    for func in range(8):
        s.cmd(0x22, 1).cmd(0xDB, func | (0x80 << 8) | (0xFF << 16))
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16)
        c.cells.append('atest f%d' % func)
        i += 1
    for func, ref, mask in ((2, 0x80, 0x0F), (2, 0x80, 0xF0), (4, 0x80, 0x0F), (6, 0x80, 0xF0)):
        s.cmd(0x22, 1).cmd(0xDB, func | (ref << 8) | (mask << 16))
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16)
        c.cells.append('atest f%d ref%02x m%02x' % (func, ref, mask))
        i += 1
    s.cmd(0x22, 0).cmd(0xDB, 0xFF0001)
    for func in range(4):
        for mask, ref in ((0x00FFFF, 0x004080), (0x000F0F, 0x000507)):
            s.cmd(0x27, 1).cmd(0xD8, func).cmd(0xD9, ref & 0xFFFFFF).cmd(0xDA, mask & 0xFFFFFF)
            x0, y0 = cell_xy(i)
            tex_rect(c, s, x0, y0, 16, 16, 0, 0, 16, 16)
            c.cells.append('ctest f%d ref%06x m%06x' % (func, ref, mask))
            i += 1
    s.cmd(0x27, 0)
    c.finish()


def set_perspective_w(s):
    s.cmd(0x3E, 0)
    for v in (1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0):
        s.cmd(0x3F, f24(float(v)))


def tex_perspective(suite):
    c, s = cell_frame(suite, 'tex_perspective',
                      'perspective-correct UV planes: 3D quads with clip.w from corner z (1/2/4 etc)')
    tex_data = raw_tex(3, 16, 16, 16, seed=6)
    addr = c.put_data(tex_data)
    set_perspective_w(s)
    configs = [
        ((1.0, 1.0, 1.0, 1.0), 0, 'w=1 nearest'),
        ((1.0, 2.0, 4.0, 1.0), 0, 'w TL1 TR2 BR4 BL1 nearest'),
        ((4.0, 1.0, 1.0, 4.0), 0, 'w TL4 TR1 BR1 BL4 nearest'),
        ((0.5, 2.0, 0.5, 2.0), 0, 'w .5/2/.5/2 nearest'),
        ((1.0, 2.0, 4.0, 1.0), 0x100, 'w TL1 TR2 BR4 BL1 linear'),
        ((4.0, 1.0, 1.0, 4.0), 0x100, 'w TL4 TR1 BR1 BL4 linear'),
        ((0.25, 4.0, 2.0, 0.25), 0x100, 'w .25/4/2/.25 linear'),
        ((1.0, 3.0, 1.0, 3.0), 0x100, 'w TL1 TR3 BR1 BL3 linear'),
    ]
    for i, (ws, filt, desc) in enumerate(configs):
        set_tex(s, addr, 4, 4, 3, 16, filt=filt, wrap=0)
        x0, y0 = cell_xy(i)
        corners = [(x0, y0), (x0 + 16, y0), (x0 + 16, y0 + 16), (x0, y0 + 16)]
        uvs = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)]
        vs = []
        for (sx, sy), (u, v), w in zip(corners, uvs, ws):
            nx, ny = ndc(sx, sy)
            vs.append(dict(u=u, v=v, x=nx * w, y=ny * w, z=w, c=WHITE))
        c.draw(VT_3D_TEX, 3, [vs[0], vs[1], vs[2], vs[0], vs[2], vs[3]])
        c.cells.append(desc)
    c.finish()


def quad3d(c, x0, y0, z_top, z_bottom, u0=0.0, v0=0.0, u1=1.0, v1=1.0,
           vt=VT_3D_COL, color=WHITE):
    pts = [(x0, y0, z_top), (x0 + 16, y0, z_top), (x0 + 16, y0 + 16, z_bottom), (x0, y0 + 16, z_bottom)]
    uvs = [(u0, v0), (u1, v0), (u1, v1), (u0, v1)]
    vs = []
    for (sx, sy, z), (u, v) in zip(pts, uvs):
        nx, ny = ndc(sx, sy)
        vs.append(dict(u=u, v=v, x=nx, y=ny, z=z, c=color))
    c.draw(vt, 3, [vs[0], vs[1], vs[2], vs[0], vs[2], vs[3]])


def tex_fog(suite):
    c, s = cell_frame(suite, 'tex_fog',
                      'fog FOG1/FOG2/FOGCOLOR on 3D quads, untextured and textured')
    tex_data = raw_tex(3, 16, 16, 16, seed=7)
    addr = c.put_data(tex_data)
    s.cmd(0x1F, 1)
    s.cmd(0xCF, 0x8040FF)
    configs = [
        (0.0, 1.0, 0.0, 1.0, False),
        (0.0, 2.0, 0.0, 1.0, False),
        (-1.0, 1.0, 0.0, 1.0, False),
        (0.5, 0.25, 0.0, 1.0, False),
        (-0.5, 2.0, 0.0, 1.0, False),
        (0.0, 0.0, 0.0, 1.0, False),
        (0.25, 4.0, 0.0, 1.0, False),
        (0.0, 1.0, 0.25, 0.75, False),
    ]
    i = 0
    for fog1, fog2, z0, z1, textured in configs:
        s.cmd(0xCD, f24(fog1)).cmd(0xCE, f24(fog2)).cmd(0xCF, 0x8040FF)
        set_tex(s, addr, 4, 4, 3, 16, func=0x103)
        x0, y0 = cell_xy(i)
        if textured:
            s.cmd(0x1E, 1)
            quad3d(c, x0, y0, z0, z1, 0.0, 0.0, 1.0, 1.0, VT_3D_TEX)
        else:
            s.cmd(0x1E, 0)
            quad3d(c, x0, y0, z0, z1)
        c.cells.append('fog1=%g fog2=%g z%g..%g %s' % (fog1, fog2, z0, z1, 'tex' if textured else 'col'))
        i += 1
    # Textured fog cells (reuse the same quad list above only for the last entry:
    # add more explicit textured configs).
    for fog1, fog2 in ((0.0, 1.0), (-0.5, 2.0), (0.5, 0.25), (0.0, 2.0)):
        s.cmd(0xCD, f24(fog1)).cmd(0xCE, f24(fog2)).cmd(0xCF, 0x8040FF)
        set_tex(s, addr, 4, 4, 3, 16, func=0x103)
        s.cmd(0x1E, 1)
        x0, y0 = cell_xy(i)
        quad3d(c, x0, y0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0, VT_3D_TEX)
        c.cells.append('fog1=%g fog2=%g textured' % (fog1, fog2))
        i += 1
    s.cmd(0x1F, 0)
    c.finish()


def register(suite):
    tex_formats(suite)
    tex_clut_modes(suite)
    tex_layout(suite)
    tex_sampling(suite)
    tex_sprite_edge(suite)
    tex_func(suite)
    tex_alpha_colour(suite)
    tex_perspective(suite)
    tex_fog(suite)
