"""GE hardware-truth cases, batch 2 (GEExact, MIT): mip/trilinear LOD,
linear CLUT/TEXFUNC combos, near-plane clipping + guard band, plane interpolation.

Families:
  mip     - tex_mip (level selection, auto/slope/const, bias, nearest/trilinear, max level)
  texlin  - tex_linear_combo (8888), tex_linear_5551 (5551; blend+dither)
  clip    - clip_near_one/two/all_behind/on_plane/on_plane_out/guard/guard_in/disabled,
            clip_interp, clip_tex, clip_rect_front/behind
  interp  - interp_color (Gouraud planes, subpixel, perspective w, through)
"""
import struct

import gehw
from gehw import (FMT_5551, FMT_8888, TC_F32, TC_U16, COL_8888, POS_F32, POS_S16,
                  vtype, f24)

COLS = 30
VT_THR_F32UV = vtype(tc=TC_F32, col=COL_8888, pos=POS_S16, through=True)
VT_THR_COL = vtype(col=COL_8888, pos=POS_S16, through=True)
VT_THR_F32COL = vtype(col=COL_8888, pos=POS_F32, through=True)
VT_3D_COL = vtype(col=COL_8888, pos=POS_F32)
VT_3D_TEX = vtype(tc=TC_F32, col=COL_8888, pos=POS_F32)
VT_3D_TEX2 = vtype(tc=TC_F32, col=COL_8888, pos=POS_F32)
WHITE = 0xFFFFFFFF
BLACK_CLEAR = 0xFF000000


def cell_xy(i):
    return (i % COLS) * 16, (i // COLS) * 16


def ndc(sx, sy):
    return sx / 240.0 - 1.0, 1.0 - sy / 136.0


def load_clut(s, addr, blocks=32):
    s.cmd(0xB1, (addr >> 8) & 0x0F0000)
    s.cmd(0xB0, addr & 0x00FFFFF0)
    s.cmd(0xC4, blocks)


def set_tex(s, addr, wlog, hlog, fmt, bufw, mode=0, filt=0, wrap=0, func=0x103,
            level=0, clut=0, slope=0.0):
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
    s.cmd(0xD0, f24(slope))
    s.cmd(0x1E, 1)
    s.cmd(0xCB, 0)


def set_tex_levels(s, levels, fmt, mode=0, filt=0, wrap=0, func=0x103,
                   level=0, clut=0, slope=0.0):
    """levels: [(addr, wlog, hlog, bufw), ...]; TEXMODE gets max-level count."""
    assert levels and len(levels) <= 8
    for n, (addr, wl, hl, bufw) in enumerate(levels):
        s.cmd(0xA0 + n, addr & 0xFFFFF0)
        s.cmd(0xA8 + n, ((addr >> 8) & 0x0F0000) | (bufw & 0x7FF))
        s.cmd(0xB8 + n, wl | (hl << 8))
    s.cmd(0xC2, (mode & ~0x70000) | ((len(levels) - 1) << 16))
    s.cmd(0xC3, fmt)
    s.cmd(0xC5, clut)
    s.cmd(0xC6, filt)
    s.cmd(0xC7, wrap)
    s.cmd(0xC8, level)
    s.cmd(0xC9, func)
    s.cmd(0xD0, f24(slope))
    s.cmd(0x1E, 1)
    s.cmd(0xCB, 0)


def tex_rect(c, s, x0, y0, w, h, u0=0.0, v0=0.0, u1=16.0, v1=16.0, color=WHITE, vt=VT_THR_F32UV):
    vs = [dict(u=u0, v=v0, x=x0, y=y0, c=color),
          dict(u=u1, v=v1, x=x0 + w, y=y0 + h, c=color)]
    c.draw(vt, 6, vs, s)


# --------------------------------------------------------------------------
def solid_rgba(w, h, r, g, b, a):
    return bytes((r, g, b, a)) * (w * h)


def tex_mip(suite):
    c, s = cell_frame(suite, 'tex_mip',
                      'mip chain solid-colour levels 32/16/8/4 (red/green/blue/yellow): auto/slope/const, '
                      'bias, nearest vs trilinear, max level, TEXFILTER mip bit, 3D perspective')
    levels = []
    colors = [(255, 0, 0, 255), (0, 255, 0, 255), (0, 0, 255, 255), (255, 255, 0, 255)]
    for n, (sz, col) in enumerate(zip((32, 16, 8, 4), colors)):
        addr = c.put_data(solid_rgba(sz, sz, *col))
        wl = {32: 5, 16: 4, 8: 3, 4: 2}[sz]
        levels.append((addr, wl, wl, sz))
    all_levels = levels
    two_levels = levels[:2]
    i = 0
    # (texlevels, texmode_max override, filt, levelword, slope, uv span, desc)
    configs = [
        (all_levels, 0x4, 0x00, 0.0, 32.0, 'auto bias0 -> lvl1'),
        (all_levels, 0x4, 0x100000, 0.0, 32.0, 'auto bias+16 -> lvl2'),
        (all_levels, 0x4, 0xF00000, 0.0, 32.0, 'auto bias-16 -> lvl0'),
        (all_levels, 0x4, 0x080000, 0.0, 32.0, 'auto bias+8 nearest mip -> lvl2'),
        (all_levels, 0x6, 0x080000, 0.0, 32.0, 'auto bias+8 trilinear -> lvl1/2'),
        (all_levels, 0x6, 0x040000, 0.0, 32.0, 'auto bias+4 trilinear -> lvl1+4'),
        (all_levels, 0x0, 0x00, 0.0, 32.0, 'auto bias0 filt mip bit off'),
        (two_levels, 0x4, 0x300000, 0.0, 32.0, 'auto bias+48 max1 -> lvl1'),
        (all_levels, 0x4, 0x010000, 0.0, 32.0, 'const +bias1 nearest -> lvl0'),
        (all_levels, 0x4, 0x00, 0.0, 32.0, 'const bias0 -> lvl0'),
        (all_levels, 0x4, 0x00, 2.0, 32.0, 'slope 2.0 -> lvl2'),
        (all_levels, 0x4, 0x00, 1.0, 32.0, 'slope 1.0 -> lvl1'),
        (all_levels, 0x4, 0x00, 4.0, 32.0, 'slope 4.0 -> lvl3'),
        (all_levels, 0x4, 0x00, 0.0, 64.0, 'auto 4 tex/px -> lvl2'),
        (all_levels, 0x4, 0x00, 0.0, 16.0, 'auto 1 tex/px -> lvl0'),
    ]
    for lv, filt, lword, slope, span, desc in configs:
        if 'const' in desc:
            lword |= 1
        elif 'slope' in desc:
            lword |= 2
        set_tex_levels(s, lv, fmt=3, filt=filt, wrap=0, func=0x103, level=lword, slope=slope)
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, 0, 0, span, span)
        c.cells.append(desc)
        i += 1
    # 3D perspective cells (texture w varies per corner; identity matrices + w=z projection)
    set_perspective_w(s)
    for ws, desc in (((1.0, 2.0, 4.0, 1.0), '3D w TL1 TR2 BR4 BL1'),
                     ((1.0, 4.0, 1.0, 4.0), '3D w TL1 TR4 BR1 BL4')):
        set_tex_levels(s, all_levels, fmt=3, filt=0x4, wrap=1, func=0x103, level=0)
        x0, y0 = cell_xy(i)
        corners = [(x0, y0), (x0 + 16, y0), (x0 + 16, y0 + 16), (x0, y0 + 16)]
        uvs = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)]
        vs = []
        for (sx, sy), (u, v), wv in zip(corners, uvs, ws):
            nx, ny = ndc(sx, sy)
            vs.append(dict(u=u, v=v, x=nx * wv, y=ny * wv, z=wv, c=WHITE))
        c.draw(VT_3D_TEX, 4, [vs[0], vs[1], vs[2], vs[0], vs[2], vs[3]], s)
        c.cells.append(desc)
        i += 1
    c.finish()


def set_perspective_w(s):
    s.cmd(0x3E, 0)
    for v in (1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0):
        s.cmd(0x3F, f24(float(v)))


def palette_alpha():
    out = bytearray(1024)
    alphas = (0, 64, 128, 192, 255)
    for i in range(256):
        r = (i * 37 + 11) & 255
        g = (i * 53 + 23) & 255
        b = (i * 71 + 5) & 255
        a = alphas[i % len(alphas)]
        struct.pack_into('<I', out, 4 * i, r | (g << 8) | (b << 16) | (a << 24))
    return bytes(out)


def clut4_tex(w=32, h=32, bufw=32, seed=0):
    out = bytearray()
    rb = bufw // 2
    for y in range(h):
        row = bytearray(rb)
        for x in range(w):
            idx = ((x * 3 + y * 5 + seed) ^ (x >> 2)) & 15
            if x & 1:
                row[x // 2] |= idx << 4
            else:
                row[x // 2] |= idx
        out += row
    return bytes(out)


def clut8_tex(w=32, h=32, bufw=32, seed=0):
    out = bytearray()
    for y in range(h):
        row = bytearray(bufw)
        for x in range(w):
            row[x] = (x * 7 + y * 11 + seed) & 255
        out += row
    return bytes(out)


def dither_rows(mat):
    return [sum(((mat[y * 4 + x]) & 0xF) << (4 * x) for x in range(4)) for y in range(4)]


SCE_DITHER = [-4, 0, -3, 1, 2, -2, 3, -1, -3, 1, -4, 0, 3, -1, 2, -2]


def linear_combo(suite, name, fmt):
    c, s = cell_frame_fmt(suite, name,
                          'linear filter on CLUT4/CLUT8 + TEXFUNC modulate/decal/replace x use_alpha x double, '
                          'alpha test, blend, dither (%s framebuffer)' % ('8888' if fmt == FMT_8888 else '5551'), fmt)
    pal_addr = c.put_data(palette_alpha())
    load_clut(s, pal_addr)
    t4 = c.put_data(clut4_tex(seed=1))
    t8 = c.put_data(clut8_tex(seed=3))
    rgba = [((x * 17 + y * 31 + 7) & 255, (x * 23 + y * 13 + 5) & 255, (x * 11 + y * 29 + 3) & 255,
             [0, 96, 160, 255][((x + 2 * y) & 3)]) for y in range(32) for x in range(32)]
    t3 = c.put_data(b''.join(bytes(v) for v in rgba))
    cells = [
        (3, t3, 0, 0x100, 0xFF0C0C0C, [], '8888 lin func0 useA'),
        (4, t4, 0x0, 0x100, 0xFF0C0C0C, [], 'clut4 lin func0 useA'),
        (5, t8, 0x0, 0x100, 0xFF0C0C0C, [], 'clut8 lin func0 useA'),
        (4, t4, 0x0, 0x101, 0xFFFFFFFF, [], 'clut4 lin decal useA'),
        (4, t4, 0x0, 0x000, 0x8040C0FF, [], 'clut4 lin func0 noA'),
        (4, t4, 0x0, 0x103, 0xFFFFFFFF, [], 'clut4 lin replace useA'),
        (4, t4, 0x0, 0x10100, 0xFF0C0C0C, [], 'clut4 lin func0 useA double'),
        (4, t4, 0x0, 0x100, 0xFF0C0C0C, [(0x22, 1), (0xDB, 6 | (0x60 << 8) | (0xF0 << 16)),
                                          (0x21, 1), (0xDF, 2 | (3 << 4))], 'clut4 lin func0 atest+blend'),
        (4, t4, 0x0, 0x100, 0xFF0C0C0C, [(0x20, 1)] + [(0xE2 + k, dither_rows(SCE_DITHER)[k]) for k in range(4)]
            + [(0x21, 1), (0xDF, 2 | (3 << 4))], 'clut4 lin func0 dither+blend'),
        (4, t4, 0x0, 0x100, 0xFF0C0C0C, [], 'clut4 lin clamp func0 useA'),
    ]
    for i, (tf, addr, mode, func, color, extra, desc) in enumerate(cells):
        # reset per-cell state before applying overrides
        s.cmd(0x22, 0).cmd(0x21, 0).cmd(0x20, 0).cmd(0x1F, 0)
        for cmd, data in extra:
            s.cmd(cmd, data)
        set_tex(s, addr, 5, 5, tf, 32 if tf in (4, 5) else 32, mode=mode, filt=0x101, wrap=0x101,
                func=func, clut=(3 | (0x0F << 8)) if tf == 4 else (3 | (0xFF << 8)))
        x0, y0 = cell_xy(i)
        tex_rect(c, s, x0, y0, 16, 16, 0.7, 0.7, 8.7, 8.7, color=color)
        c.cells.append(desc)
    c.finish()


def tex_linear_combo(suite):
    linear_combo(suite, 'tex_linear_combo', FMT_8888)


def tex_linear_5551(suite):
    linear_combo(suite, 'tex_linear_5551', FMT_5551)


def cell_frame_fmt(suite, name, desc, fmt):
    c = suite.case(name, 'texlin', desc, fmt=fmt)
    s = c.init()
    c.clear(0xFF808080)
    return c, s


# --------------------------------------------------------------------------
def set_proj(s, m):
    s.cmd(0x3E, 0)
    for v in m:
        s.cmd(0x3F, f24(float(v)))


PERSP_NEAR1_FAR2 = [
    1, 0, 0, 0,        # column 0 (x -> x)
    0, 1, 0, 0,        # column 1 (y -> y)
    0, 0, -3, -1,      # column 2 (z -> -3z, w += -z)
    0, 0, -4, 0,       # column 3 (translation: z -4)
]


def clip_case(suite, name, desc, setup=None, draw_fn=None, color=WHITE, fmt=FMT_8888):
    c = suite.case(name, 'clip', desc, fmt=fmt)
    s = c.init()
    c.clear(BLACK_CLEAR)
    set_proj(s, PERSP_NEAR1_FAR2)
    if setup:
        setup(s)
    draw_fn(c, s)
    c.finish()


def clip_near_one(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),   # screen 120,34 (w=2)
             dict(x=1.0, y=1.5, z=-2.0, c=WHITE),    # screen 360,34
             dict(x=0.0, y=-3.0, z=1.0, c=WHITE)]    # behind camera w=-1
    clip_case(suite, 'clip_near_one', 'one vertex behind near plane -> clipped trapezoid visible',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_near_two(suite):
    verts = [dict(x=0.0, y=0.0, z=-2.0, c=WHITE),    # front (w=2)
             dict(x=2.0, y=2.0, z=1.0, c=WHITE),     # behind
             dict(x=-2.0, y=2.0, z=1.0, c=WHITE)]    # behind
    clip_case(suite, 'clip_near_two', 'two vertices behind near plane -> clipped triangle near front vertex',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_near_all_behind(suite):
    verts = [dict(x=-1.0, y=-1.0, z=1.0, c=WHITE),
             dict(x=1.0, y=-1.0, z=1.0, c=WHITE),
             dict(x=0.0, y=1.0, z=1.0, c=WHITE)]
    clip_case(suite, 'clip_near_all_behind', 'all vertices behind camera -> nothing',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_near_on_plane(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=0.0, y=0.0, z=-1.0, c=WHITE)]     # exactly on near plane d=0
    clip_case(suite, 'clip_near_on_plane', 'vertex exactly on near plane not clipped; finite screen XY',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_near_on_plane_out(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=-10.0, y=0.0, z=-1.0, c=WHITE)]   # on plane, screen XY outside guard
    clip_case(suite, 'clip_near_on_plane_out', 'on-plane vertex outside 0..4096 XY -> triangle discarded',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_guard_out(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=20.0, y=-3.0, z=-2.0, c=WHITE)]   # ndc x=10 -> pre screen x=4448 > 4096
    clip_case(suite, 'clip_guard_out', 'vertex screen XY pre-offset outside 0..4096 -> primitive discarded',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_guard_in(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=-12.0, y=-3.0, z=-2.0, c=WHITE)]  # ndc x=-6 -> pre 608, drawing -1200
    clip_case(suite, 'clip_guard_in', 'far off-screen drawing XY still inside guard band -> rendered clipped by fb/scissor',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_disabled(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=0.0, y=-3.0, z=1.0, c=WHITE)]
    clip_case(suite, 'clip_disabled', 'Z clip disabled: vertex behind camera (w<0) -> triangle discarded',
              setup=lambda s: s.cmd(0x1C, 0),
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_interp(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=0xFF0000FF),   # R low: red
             dict(x=1.0, y=1.5, z=-2.0, c=0xFF00FF00),    # green
             dict(x=0.0, y=-3.0, z=1.0, c=0xFFFF0000)]    # blue
    clip_case(suite, 'clip_interp', 'near-plane clipped triangle with 8-bit colour gradient (clip t8 rule)',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 4, verts, s))


def clip_tex(suite):
    c = suite.case('clip_tex', 'clip', 'near-plane clipped textured triangle (UV interpolation)', fmt=FMT_8888)
    s = c.init()
    c.clear(BLACK_CLEAR)
    set_proj(s, PERSP_NEAR1_FAR2)
    data = b''.join(bytes((x * 16 & 255, y * 16 & 255, (x + y) * 8 & 255, 255))
                    for y in range(16) for x in range(16))
    addr = c.put_data(data)
    set_tex(s, addr, 4, 4, 3, 16, filt=0, wrap=0x101, func=0x103)
    verts = [dict(x=-1.0, y=1.5, z=-2.0, u=0.0, v=0.0, c=WHITE),
             dict(x=1.0, y=1.5, z=-2.0, u=1.0, v=0.0, c=WHITE),
             dict(x=0.0, y=-3.0, z=1.0, u=0.5, v=1.0, c=WHITE)]
    c.draw(VT_3D_TEX2, 4, verts, s)
    c.finish()


def clip_rect_front(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),   # screen 120,34
             dict(x=1.0, y=-1.5, z=-2.0, c=WHITE)]    # screen 360,238
    clip_case(suite, 'clip_rect_front', 'transform-mode sprite both vertices in front (w>0)',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 6, verts, s))


def clip_rect_behind(suite):
    verts = [dict(x=-1.0, y=1.5, z=-2.0, c=WHITE),
             dict(x=1.0, y=-1.5, z=1.0, c=WHITE)]     # w=-1
    clip_case(suite, 'clip_rect_behind', 'RECT with one vertex behind camera (w<0) -> discarded',
              draw_fn=lambda c, s: c.draw(VT_3D_COL, 6, verts, s))


# --------------------------------------------------------------------------
def interp_color(suite):
    c = suite.case('interp_color', 'interp',
                   'Gouraud colour integer planes: subpixel triangles, boundary colours, perspective w, through',
                   fmt=FMT_8888)
    s = c.init()
    c.clear(BLACK_CLEAR)
    cell = 0
    # 1) plain 3D triangle at integer pixels, RGB corners
    for offs, cols, scale, desc in (
            ((1.0, 1.0), (0xFF0000FF, 0xFF00FF00, 0xFFFF0000), 16.0, '3D int rgb'),
            ((1.3, 0.7), (0xFF0000FF, 0xFF00FF00, 0xFFFF0000), 15.0, '3D subpixel rgb'),
            ((2.0, 2.0), (0xFF010202, 0xFF7E8182, 0xFFFDFEFF), 14.0, '3D near-boundary rgb'),
    ):
        x0, y0 = cell_xy(cell)
        ox, oy = offs
        pts = [(x0 + ox, y0 + oy), (x0 + ox + scale, y0 + oy + 0.3),
               (x0 + ox + 0.4, y0 + oy + scale)]
        vs = []
        for (sx, sy), col in zip(pts, cols):
            nx, ny = ndc(sx, sy)
            vs.append(dict(x=nx, y=ny, z=0.0, c=col))
        c.draw(VT_3D_COL, 4, vs, s)
        c.cells.append(desc)
        cell += 1
    # 2) through-mode triangle (12.4 position from s16 pixel ints)
    for offs, cols, desc in (((2.0, 2.0), (0xFF0000FF, 0xFF00FF00, 0xFFFF0000), 'through int rgb'),
                             ((1.5, 1.5), (0xFF102030, 0xFF8090A0, 0xFFF0E0D0), 'through frac rgb')):
        x0, y0 = cell_xy(cell)
        ox, oy = offs
        pts = [(x0 + ox, y0 + oy), (x0 + ox + 13.0, y0 + oy + 0.5),
               (x0 + ox + 0.5, y0 + oy + 13.0)]
        vs = []
        for (sx, sy), col in zip(pts, cols):
            vs.append(dict(x=sx, y=sy, z=0, c=col))
        c.draw(VT_THR_F32COL if 'frac' in desc else VT_THR_COL, 4, vs, s)
        c.cells.append(desc)
        cell += 1
    # 3) perspective colour quad (w varies; colour planes are screen-linear)
    set_perspective_w(s)
    for ws, desc in (((1.0, 2.0, 4.0, 1.0), '3D persp w TL1 TR2 BR4 BL1'),
                     ((0.5, 3.0, 1.5, 2.0), '3D persp w .5/3/1.5/2')):
        x0, y0 = cell_xy(cell)
        corners = [(x0, y0), (x0 + 16, y0), (x0 + 16, y0 + 16), (x0, y0 + 16)]
        uvs = [(0, 0), (1, 0), (1, 1), (0, 1)]
        cols = (0xFF0000FF, 0xFF00FF00, 0xFFFF0000, 0xFF00FFFF)
        vs = []
        for (sx, sy), wv, col in zip(corners, ws, cols):
            nx, ny = ndc(sx, sy)
            vs.append(dict(x=nx * wv, y=ny * wv, z=wv, c=col))
        c.draw(VT_3D_COL, 4, [vs[0], vs[1], vs[2], vs[0], vs[2], vs[3]], s)
        c.cells.append(desc)
        cell += 1
    c.finish()


def cell_frame(suite, name, desc, fmt=FMT_8888):
    c = suite.case(name, 'mip', desc, fmt=fmt)
    s = c.init()
    c.clear(BLACK_CLEAR)
    return c, s


def register(suite):
    tex_mip(suite)
    tex_linear_combo(suite)
    tex_linear_5551(suite)
    clip_near_one(suite)
    clip_near_two(suite)
    clip_near_all_behind(suite)
    clip_near_on_plane(suite)
    clip_near_on_plane_out(suite)
    clip_guard_out(suite)
    clip_guard_in(suite)
    clip_disabled(suite)
    clip_interp(suite)
    clip_tex(suite)
    clip_rect_front(suite)
    clip_rect_behind(suite)
    interp_color(suite)
