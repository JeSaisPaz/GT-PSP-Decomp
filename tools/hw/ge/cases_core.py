"""GE hardware-truth cases: list semantics and raster pixel pipeline (GECoreOpus, MIT).

Pixel cases share one layout: the framebuffer starts as a random pattern
(block transfer from RAM, so every pixel is a different destination value),
every 16x16 cell is one state setting, and the source fragment of each pixel
is a texel of a random 512x512 8888 texture sampled 1:1 (through-mode sprite,
nearest, REPLACE with texture alpha), so every pixel is a distinct
(source, destination) pair.
"""
import gehw
from gehw import (FMT_565, FMT_5551, FMT_4444, FMT_8888, BPP, FB, ZB, vtype, f24,
                  TC_U16, COL_8888, POS_S16, POS_F32)

FMT_NAMES = {FMT_565: '565', FMT_5551: '5551', FMT_4444: '4444', FMT_8888: '8888'}
REGS = [0xCA, 0xCF, 0xD9, 0xE0, 0xE1, 0xD6, 0xD7, 0x10, 0x13]

VT_TEX_THROUGH = vtype(tc=TC_U16, pos=POS_S16, through=True)
VT_COL_THROUGH = vtype(col=COL_8888, pos=POS_S16, through=True)
VT_COLF_THROUGH = vtype(col=COL_8888, pos=POS_F32, through=True)
VT_COL_3D = vtype(col=COL_8888, pos=POS_F32)

SCE_DITHER = [-4, 0, -3, 1, 2, -2, 3, -1, -3, 1, -4, 0, 3, -1, 2, -2]


def ndc(sx, sy):
    """Screen pixel (standard viewport/offset of Case.init) -> GE clip coords."""
    return sx / 240.0 - 1.0, 1.0 - sy / 136.0


class G:
    src = None      # 512x512 8888 random texture
    dst = None      # 512x272x4 random bytes (also read as 16-bit colour / depth)


def globals_(suite):
    if G.src is None:
        G.src = suite.add_global(suite.random_bytes(512 * 512 * 4))
        G.dst = suite.add_global(suite.random_bytes(512 * 272 * 4))


def cell_xy(i):
    return (i % 30) * 16, (i // 30) * 16


def pixel_case(suite, name, family, desc, fmt, depth=False):
    c = suite.case(name, family, desc, fmt=fmt, depth=depth)
    c.needs_globals = True
    s = c.init()
    c.transfer(G.dst, 512, FB, 512, 480, 272, BPP[fmt] == 4)
    if depth:
        c.transfer(G.dst, 512, ZB, 512, 480, 272, False)
    c.texture(G.src, 512, 9, 9, fmt=3, filt=0, wrap=0, func=0x103)
    return c, s


def src_cell(c, i, s=None):
    x0, y0 = cell_xy(i)
    c.draw(VT_TEX_THROUGH, 6, [dict(u=x0, v=y0, x=x0, y=y0), dict(u=x0 + 16, v=y0 + 16, x=x0 + 16, y=y0 + 16)], s)


def add_cells(c, s, settings):
    """settings: list of (description, [(cmd, data), ...]); one cell each."""
    for i, (desc, cmds) in enumerate(settings):
        for cmd, data in cmds:
            s.cmd(cmd, data)
        src_cell(c, i)
        c.cells.append(desc)
    c.finish()


# ---- pixel families ----------------------------------------------------------
def blend_settings(full_eq=(0, 1, 2)):
    st = []
    base = [(0x21, 1), (0xE0, 0x3F80C1), (0xE1, 0xC27F3E)]
    for eq in full_eq:
        for sf in range(11):
            for df in range(11):
                st.append(('eq%d sf%d df%d' % (eq, sf, df), base + [(0xDF, sf | (df << 4) | (eq << 8))]))
    for eq in (3, 4, 5):
        for sf, df in ((2, 3), (10, 10)):
            st.append(('eq%d sf%d df%d' % (eq, sf, df), base + [(0xDF, sf | (df << 4) | (eq << 8))]))
    for f in range(11, 16):
        st.append(('eq0 sf%d df3' % f, base + [(0xDF, f | (3 << 4))]))
        st.append(('eq0 sf2 df%d' % f, base + [(0xDF, 2 | (f << 4))]))
    return st


def blend_fix_settings():
    st = []
    for fa, fb in ((0x000000, 0xFFFFFF), (0xFFFFFF, 0x000000), (0x010203, 0xFEFDFC), (0x808080, 0x7F7F7F)):
        for eq in range(6):
            st.append(('fix %06x/%06x eq%d' % (fa, fb, eq),
                       [(0x21, 1), (0xE0, fa), (0xE1, fb), (0xDF, 10 | (10 << 4) | (eq << 8))]))
    return st


def logic_settings():
    st = [('logic%d' % op, [(0x21, 0), (0x28, 1), (0xE6, op)]) for op in range(16)]
    st += [('logic%d+blend eq0 2/3' % op, [(0x21, 1), (0xDF, 2 | (3 << 4)), (0x28, 1), (0xE6, op)]) for op in range(16)]
    return st


MASKS_RGB = [0, 0xFFFFFF, 0x0F0F0F, 0xF0F0F0, 0x808080, 0x7F7F7F, 0x00FF00, 0xFF00FF, 0x123456, 0xA5A55A]
MASKS_A = [0, 0xFF, 0x0F, 0xF0, 0x80]


def mask_settings():
    st = []
    for m in MASKS_RGB:
        for a in MASKS_A:
            st.append(('mask %06x a%02x' % (m, a), [(0xE8, m), (0xE9, a), (0x21, 0)]))
    for m in MASKS_RGB:
        st.append(('mask %06x a0f blend' % m, [(0xE8, m), (0xE9, 0x0F), (0x21, 1), (0xDF, 2 | (3 << 4))]))
    return st


def dither_rows(mat):
    return [sum(((mat[y * 4 + x]) & 0xF) << (4 * x) for x in range(4)) for y in range(4)]


def dither_settings():
    mats = {'sce': SCE_DITHER, 'p7': [7] * 16, 'm8': [-8] * 16, 'ramp': list(range(-8, 8))}
    st = [('dither off', [(0x20, 0), (0x21, 0)])]
    for name, m in mats.items():
        rows = dither_rows(m)
        cmds = [(0xE2 + i, rows[i]) for i in range(4)]
        st.append(('dither %s' % name, cmds + [(0x20, 1), (0x21, 0)]))
        st.append(('dither %s blend eq0 2/3' % name, cmds + [(0x20, 1), (0x21, 1), (0xDF, 2 | (3 << 4))]))
        st.append(('dither %s blend eq5' % name, cmds + [(0x20, 1), (0x21, 1), (0xDF, 5 << 8)]))
    return st


def stencil_settings():
    off = [(0x24, 0), (0x23, 0), (0x21, 0), (0x22, 0)]
    st = [('stencil off', off), ('stencil off blend', off[:2] + [(0x21, 1), (0xDF, 2 | (3 << 4))])]
    for op in range(6):
        st.append(('zpass op%d' % op, off + [(0x24, 1), (0xDC, 1 | (0x5A << 8) | (0xFF << 16)), (0xDD, op << 16)]))
    for op in range(6):
        st.append(('sfail op%d' % op, off + [(0x24, 1), (0xDC, 0 | (0x5A << 8) | (0xFF << 16)), (0xDD, op)]))
    for op in range(6):
        st.append(('zfail op%d' % op, off + [(0x24, 1), (0xDC, 1 | (0x5A << 8) | (0xFF << 16)), (0xDD, op << 8),
                                             (0x23, 1), (0xDE, 0)]))
    for fn in range(8):
        st.append(('func%d ref80' % fn, off + [(0x24, 1), (0xDC, fn | (0x80 << 8) | (0xFF << 16)), (0xDD, 2 << 16)]))
    for fn, mask in ((2, 0x0F), (4, 0x0F), (2, 0xF0), (6, 0xF0)):
        st.append(('func%d ref80 mask%02x' % (fn, mask),
                   off + [(0x24, 1), (0xDC, fn | (0x80 << 8) | (mask << 16)), (0xDD, 2 << 16)]))
    for am, op in ((0x0F, 2), (0xF0, 2), (0x0F, 3), (0xF0, 4)):
        st.append(('maskalpha%02x op%d' % (am, op),
                   off + [(0x24, 1), (0xDC, 1 | (0x5A << 8) | (0xFF << 16)), (0xDD, op << 16), (0xE9, am)]))
    st.append(('alphatest gt80 + replace', off + [(0x22, 1), (0xDB, 6 | (0x80 << 8) | (0xFF << 16)), (0x24, 1),
                                                    (0xDC, 1 | (0x5A << 8) | (0xFF << 16)), (0xDD, 2 << 16)]))
    return st


def register_pixel(suite):
    globals_(suite)
    c, s = pixel_case(suite, 'blend_8888', 'blend', 'blend eq 0-2 x 11x11 factors, eq3-5, factors 11-15', FMT_8888)
    add_cells(c, s, blend_settings())
    c, s = pixel_case(suite, 'blend_fix_8888', 'blend', 'FIX colour pairs x eq 0-5', FMT_8888)
    add_cells(c, s, blend_fix_settings())
    for fmt in (FMT_565, FMT_5551, FMT_4444):
        n = FMT_NAMES[fmt]
        c, s = pixel_case(suite, 'blend_' + n, 'blend', 'blend eq 0-1 x 11x11, eq3-5 into %s' % n, fmt)
        add_cells(c, s, blend_settings(full_eq=(0, 1)))
    for fmt in (FMT_8888, FMT_565, FMT_5551, FMT_4444):
        n = FMT_NAMES[fmt]
        c, s = pixel_case(suite, 'logic_' + n, 'logic', 'logic ops 0-15, alone and after blending', fmt)
        add_cells(c, s, logic_settings())
        c, s = pixel_case(suite, 'mask_' + n, 'mask', 'MASKRGB x MASKALPHA, plus with blending', fmt)
        add_cells(c, s, mask_settings())
        c, s = pixel_case(suite, 'dither_' + n, 'dither', 'dither matrices on/off, with blend', fmt)
        add_cells(c, s, dither_settings())
        c, s = pixel_case(suite, 'stencil_' + n, 'stencil', 'stencil funcs/ops, alpha byte coupling', fmt, depth=True)
        add_cells(c, s, stencil_settings())
    register_depth(suite)
    register_depthrange(suite)
    register_fill(suite)


def register_depth(suite):
    c, s = pixel_case(suite, 'depth_8888', 'depth', 'depth funcs, write disable, MINZ/MAXZ, clamp, z interpolation',
                      FMT_8888, depth=True)
    i = 0

    def sprite(z, desc, cmds):
        nonlocal i
        for cmd, d in cmds:
            s.cmd(cmd, d)
        x0, y0 = cell_xy(i)
        c.draw(vtype(tc=TC_U16, pos=POS_S16, through=True), 6,
               [dict(u=x0, v=y0, x=x0, y=y0, z=z), dict(u=x0 + 16, v=y0 + 16, x=x0 + 16, y=y0 + 16, z=z)])
        c.cells.append(desc)
        i += 1

    for fn in range(8):
        sprite(0x8000, 'ztest func%d z8000' % fn, [(0x23, 1), (0xDE, fn), (0xE7, 0)])
    sprite(0x8000, 'ztest always zwrite disabled', [(0x23, 1), (0xDE, 1), (0xE7, 1)])
    sprite(0x8000, 'ztest off (no z write)', [(0x23, 0), (0xE7, 0)])
    for z in (0x3FFF, 0x4000, 0xC000, 0xC001):
        sprite(z, 'minz4000 maxzc000 z%04x ztest always' % z, [(0xD6, 0x4000), (0xD7, 0xC000), (0x23, 1), (0xDE, 1), (0xE7, 0)])
        sprite(z, 'minz4000 maxzc000 z%04x ztest off' % z, [(0xD6, 0x4000), (0xD7, 0xC000), (0x23, 0)])
    s.cmd(0xD6, 0).cmd(0xD7, 0xFFFF)
    for z in (0, 1, 0xFFFE, 0xFFFF):
        sprite(z, 'z%04x ztest always write' % z, [(0x23, 1), (0xDE, 1), (0xE7, 0)])
    # Transformed triangles: z interpolation, and depth clamp off/on with z beyond the range.
    s.cmd(0x1E, 0).cmd(0x23, 1).cmd(0xDE, 1).cmd(0xE7, 0)
    for clamp, zs in ((1, (-0.9, 0.3, 0.9)), (1, (-1.6, 0.0, 1.7)), (0, (-1.6, 0.0, 1.7)), (0, (-0.4, 0.2, -0.7))):
        s.cmd(0x1C, clamp)
        x0, y0 = cell_xy(i)
        pts = [(x0 + 0.5, y0 + 0.5), (x0 + 15.5, y0 + 1.25), (x0 + 3.25, y0 + 15.75)]
        verts = []
        for (sx, sy), z in zip(pts, zs):
            nx, ny = ndc(sx, sy)
            verts.append(dict(x=nx, y=ny, z=z, c=0xFF00FF00))
        c.draw(VT_COL_3D, 3, verts)
        c.cells.append('3d tri clamp%d z %s' % (clamp, zs))
        i += 1
    s.cmd(0x1C, 1)
    # Clear-mode depth only.
    x0, y0 = cell_xy(i)
    s.cmd(0xD3, 0x401)
    c.draw(VT_COL_THROUGH, 6, [dict(x=x0, y=y0, z=0x1234, c=0), dict(x=x0 + 16, y=y0 + 16, z=0x1234, c=0)])
    s.cmd(0xD3, 0)
    c.cells.append('clear depth only 1234')
    c.finish()


def register_depthrange(suite):
    c = suite.case('depthrange_8888', 'depth', 'MINZ/MAXZ on 3D tris (viewport -16384*z+32768): z=-0.25(36864 inside),0.25(28672 below 0x8000),-0.5(40960=max),-0.75(45056 above); rows ztest off/always',
                   fmt=FMT_8888, depth=True)
    s = c.init()
    c.clear(0xFF000000)
    s.cmd(0x21, 0)
    s.cmd(0xD6, 0x8000).cmd(0xD7, 0xA000)
    i = 0
    for ztest in (0, 1):
        s.cmd(0x23, ztest).cmd(0xDE, 1).cmd(0xE7, 0)
        for zv in (-0.25, 0.25, -0.5, -0.75, 0.0, 0.5):
            x0, y0 = cell_xy(i)
            pts = [(x0 + 2.5, y0 + 2.5), (x0 + 13.5, y0 + 3.5), (x0 + 3.5, y0 + 13.5)]
            vs = []
            for sx, sy in pts:
                nx, ny = ndc(sx, sy)
                vs.append(dict(x=nx, y=ny, z=zv, c=0xFFFFFFFF))
            c.draw(vtype(col=COL_8888, pos=POS_F32), 3, vs)
            depth = int(round(zv * -16384 + 32768))
            c.cells.append('ztest%d z%.2f depth%d' % (ztest, zv, depth))
            i += 1
    c.finish()


def register_fill(suite):
    c = suite.case('fill_8888', 'fill', 'coverage of fractional sprites/triangles/lines/points (additive count)',
                   fmt=FMT_8888)
    s = c.init()
    c.clear(0xFF000000)
    s.cmd(0x21, 1).cmd(0xDF, 10 | (10 << 4)).cmd(0xE0, 0x404040).cmd(0xE1, 0xFFFFFF)
    white = 0xFFFFFFFF
    i = 0

    def nxt(desc):
        nonlocal i
        c.cells.append(desc)
        x0, y0 = cell_xy(i)
        i += 1
        return x0, y0

    for k in range(16):
        x0, y0 = nxt('sprite frac %d/16' % k)
        c.draw(VT_COLF_THROUGH, 6, [dict(x=x0 + 2 + k / 16, y=y0 + 2 + k / 16, c=white),
                                    dict(x=x0 + 10 + k / 16, y=y0 + 10 + ((k * 7) % 16) / 16, c=white)])
    for k in range(16):
        x0, y0 = nxt('through quad 2 tris frac %d/16' % k)
        a = (x0 + 2 + k / 16, y0 + 2 + ((k * 3) % 16) / 16)
        b = (x0 + 13 - k / 16, y0 + 3)
        d = (x0 + 3, y0 + 13 - ((k * 5) % 16) / 16)
        e = (x0 + 12 + k / 32, y0 + 12 + k / 32)
        vs = [dict(x=p[0], y=p[1], c=white) for p in (a, b, d, b, e, d)]
        c.draw(VT_COLF_THROUGH, 3, vs)
    for k in range(16):
        x0, y0 = nxt('3d quad 2 tris frac %d/16' % k)
        pts = [(x0 + 2 + k / 16, y0 + 2.5), (x0 + 13.75, y0 + 2 + k / 16), (x0 + 2.25, y0 + 13 - k / 16),
               (x0 + 13.75, y0 + 2 + k / 16), (x0 + 12 + k / 16, y0 + 13.5), (x0 + 2.25, y0 + 13 - k / 16)]
        vs = []
        for sx, sy in pts:
            nx, ny = ndc(sx, sy)
            vs.append(dict(x=nx, y=ny, z=0.0, c=white))
        c.draw(VT_COL_3D, 3, vs)
    import math
    for k in range(8):
        x0, y0 = nxt('through fan 8 around frac centre %d' % k)
        cx, cy = x0 + 8 + k / 8, y0 + 8 - k / 16
        vs = [dict(x=cx, y=cy, c=white)]
        for j in range(9):
            a = 2 * math.pi * j / 8 + 0.1 * k
            vs.append(dict(x=cx + 6.3 * math.cos(a), y=cy + 6.3 * math.sin(a), c=white))
        c.draw(VT_COLF_THROUGH, 5, vs)
    for k in range(8):
        x0, y0 = nxt('lines frac %d' % k)
        vs = []
        for j in range(4):
            vs += [dict(x=x0 + 1 + j * 0.3 + k / 16, y=y0 + 1 + j * 3.5, c=white),
                   dict(x=x0 + 14 - j * 2.7, y=y0 + 2 + j * 3 + k / 16, c=white)]
        c.draw(VT_COLF_THROUGH, 1, vs)
    for k in range(8):
        x0, y0 = nxt('points frac %d' % k)
        vs = [dict(x=x0 + 1 + (j % 4) * 3.5 + k / 16, y=y0 + 1 + (j // 4) * 3.5 + k / 32, c=white) for j in range(16)]
        c.draw(VT_COLF_THROUGH, 0, vs)
    c.finish()


# ---- behaviour (list semantics) ----------------------------------------------
def register_behaviour(suite):
    register_cull(suite)
    register_offset(suite)
    register_callret(suite)
    register_bbox(suite)
    register_signals(suite)


def register_cull(suite):
    c = suite.case('cull', 'cull', 'rows: cull off/CULL0, on/CULL0, on/CULL1, off/CULL1; '
                   'cols: thr CW, thr CCW, 3d CW, 3d CCW, thr sprite reversed, thr strip, 3d fan, 3d strip',
                   fmt=FMT_8888, w=128, h=64)
    s = c.init()
    c.clear(0xFF000000)
    for row, (en, mode) in enumerate(((0, 0), (1, 0), (1, 1), (0, 1))):
        s.cmd(0x1D, en).cmd(0x9B, mode)
        for col in range(8):
            x0, y0 = col * 16 + 1, row * 16 + 1
            colr = 0xFF000000 | ((row * 60 + 40) << 16) | ((col * 30 + 20) << 8) | 0x80
            cw = [(x0, y0), (x0 + 14, y0), (x0, y0 + 14)]
            ccw = [(x0, y0), (x0, y0 + 14), (x0 + 14, y0)]
            quad = [(x0, y0), (x0, y0 + 14), (x0 + 14, y0), (x0 + 14, y0 + 14)]
            fan = [(x0 + 7, y0 + 7), (x0, y0), (x0 + 14, y0), (x0 + 14, y0 + 14), (x0, y0 + 14)]

            def thr(pts):
                return [dict(x=x, y=y, c=colr) for x, y in pts]

            def d3(pts):
                return [dict(x=ndc(x, y)[0], y=ndc(x, y)[1], z=0.0, c=colr) for x, y in pts]
            if col == 0:
                c.draw(VT_COL_THROUGH, 3, thr(cw))
            elif col == 1:
                c.draw(VT_COL_THROUGH, 3, thr(ccw))
            elif col == 2:
                c.draw(VT_COL_3D, 3, d3(cw))
            elif col == 3:
                c.draw(VT_COL_3D, 3, d3(ccw))
            elif col == 4:
                c.draw(VT_COL_THROUGH, 6, thr([(x0 + 14, y0 + 14), (x0, y0)]))
            elif col == 5:
                c.draw(VT_COL_THROUGH, 4, thr(quad))
            elif col == 6:
                c.draw(VT_COL_3D, 5, d3(fan))
            else:
                c.draw(VT_COL_3D, 4, d3(quad))
    c.finish()


def register_offset(suite):
    for name, dx16, dy16 in (('through_offset', 16 * 16, 8 * 16), ('through_offset_frac', 8, 4)):
        c = suite.case(name, 'offset', 'OFFSETX/Y moved by (%d,%d)/16 px: through sprite+tri at (20..30), '
                       '3d sprite+tri at standard (60..70)' % (dx16, dy16), fmt=FMT_8888, w=128, h=64)
        s = c.init()
        c.clear(0xFF000000)
        s.cmd(0x4C, ((2048 - 240) << 4) - dx16).cmd(0x4D, ((2048 - 136) << 4) - dy16)
        c.draw(VT_COL_THROUGH, 6, [dict(x=20, y=20, c=0xFF0000FF), dict(x=30, y=30, c=0xFF0000FF)])
        c.draw(VT_COL_THROUGH, 3, [dict(x=20, y=40, c=0xFF00FFFF), dict(x=30, y=40, c=0xFF00FFFF),
                                   dict(x=20, y=50, c=0xFF00FFFF)])
        a, b = ndc(60, 20), ndc(70, 30)
        c.draw(VT_COL_3D, 6, [dict(x=a[0], y=a[1], z=0.0, c=0xFF00FF00), dict(x=b[0], y=b[1], z=0.0, c=0xFF00FF00)])
        p = [ndc(60.25, 40.5), ndc(70.5, 40.25), ndc(60.75, 50.5)]
        c.draw(VT_COL_3D, 3, [dict(x=x, y=y, z=0.0, c=0xFFFF0000) for x, y in p])
        c.finish()


def jump_back(seg, target):
    seg.cmd(0x08, target & 0xFFFFFC)


def register_callret(suite):
    lo, hi = gehw.BLOCK_LO[0], gehw.BLOCK_HI[0]
    L = gehw.LOCAL_BASE
    c = suite.case('callret', 'callret', 'A: RET restores OFFSETADDR? (E0 11=yes 22=no); B: plain RET restores BASE? '
                   '(E1 a9=yes a8=no); C: third nested CALL skipped? (CF 333333=executed); '
                   'D: SIGNAL RET restores BASE? (D9 a9=yes a8=no)', w=0, h=0, regs=REGS)
    m = c.init()
    for r in (0xCA, 0xCF, 0xD9, 0xE0, 0xE1, 0xD6, 0xD7):
        m.cmd(r, 0)
    # A
    sa, sb, sb2 = c.seg(L + 0x1000), c.seg(L + 0x2000), c.seg(L + 0x12000)
    sa.cmd(0x13, 0x100).cmd(0x0B)
    sb.cmd(0xE0, 0x111111).cmd(0x0B)
    sb2.cmd(0xE0, 0x222222).cmd(0x0B)
    m.cmd(0x0A, sa.addr).cmd(0x0A, sb.addr).cmd(0x13, 0)
    # B
    sc = c.seg(L + 0x3000)
    sc.cmd(0x10, 0x080000).cmd(0x0B)
    t9, t8 = c.seg(hi + 0x100), c.seg(lo + 0x100)
    t9.cmd(0xE1, 0xA9).cmd(0x0B)
    t8.cmd(0xE1, 0xA8).cmd(0x0B)
    m.cmd(0x10, 0x090000).cmd(0x0A, sc.addr).cmd(0x0A, (hi + 0x100) & 0xFFFFFF).cmd(0x10, 0x090000)
    # C
    s1, s2, s3 = c.seg(L + 0x4000), c.seg(L + 0x4100), c.seg(L + 0x4200)
    s1.cmd(0x0A, s2.addr).cmd(0xD7, 1).cmd(0x0B)
    s2.cmd(0x0A, s3.addr).cmd(0xD6, 2).cmd(0x0B)
    s3.cmd(0xCF, 0x333333).cmd(0x0B)
    m.cmd(0x0A, s1.addr).cmd(0xCA, 0xABCDEF)
    # D
    sd = c.seg(L + 0x5000)
    sd.cmd(0x10, 0x080000).cmd(0x0E, 0x120000).cmd(0x0C, 0)
    u9, u8 = c.seg(hi + 0x200), c.seg(lo + 0x200)
    u9.cmd(0xD9, 0xA9).cmd(0x0B)
    u8.cmd(0xD9, 0xA8).cmd(0x0B)
    m.cmd(0x10, 0x090000).cmd(0x0E, 0x110000 | (sd.addr >> 16)).cmd(0x0C, sd.addr & 0xFFFF)
    m.cmd(0x0A, (hi + 0x200) & 0xFFFFFF).cmd(0x10, 0x090000)
    c.finish()

    c = suite.case('ret_empty', 'callret', 'RET with an empty stack at list level, then CA=5', w=0, h=0, regs=REGS)
    m = c.init()
    m.cmd(0xCA, 0).cmd(0x0B).cmd(0xCA, 5)
    c.finish()

    c = suite.case('signal_jumps', 'callret', 'SIGNAL JUMP (CA=1), RJUMP (CF=1), OJUMP with OFFSETADDR (D9=1)',
                   w=0, h=0, regs=REGS)
    m = c.init()
    m.cmd(0xCA, 0).cmd(0xCF, 0).cmd(0xD9, 0)
    j1, j2, j3 = c.seg(L + 0x1000), c.seg(L + 0x2000), c.seg(L + 0x3000)
    m.cmd(0x0E, 0x100000 | (j1.addr >> 16)).cmd(0x0C, j1.addr & 0xFFFF)
    back1 = m.here()
    j1.cmd(0xCA, 1)
    jump_back(j1, back1)
    sig = m.here()
    rel = j2.addr - sig
    m.cmd(0x0E, 0x130000 | ((rel >> 16) & 0xFFFF)).cmd(0x0C, rel & 0xFFFF)
    back2 = m.here()
    j2.cmd(0xCF, 1)
    jump_back(j2, back2)
    m.cmd(0x13, (L + 0x2000) >> 8)
    rel3 = j3.addr - (L + 0x2000)
    m.cmd(0x0E, 0x150000 | ((rel3 >> 16) & 0xFFFF)).cmd(0x0C, rel3 & 0xFFFF)
    back3 = m.here()
    j3.cmd(0x13, 0).cmd(0xD9, 1)
    jump_back(j3, back3)
    c.finish()


def register_bbox(suite):
    L = gehw.LOCAL_BASE
    c = suite.case('bbox', 'bbox', '1 all-left box: BJUMP taken? (CA 2=taken); 2 left+right: (CF 1=not taken); '
                   '3 count 0: (D9 2=taken); 4 inside: (E0 1=not taken); 5 VADDR advance: red tri left=no, green right=yes',
                   fmt=FMT_8888, w=128, h=64, regs=REGS)
    m = c.init()
    c.clear(0xFF000000)
    for r in (0xCA, 0xCF, 0xD9, 0xE0):
        m.cmd(r, 0)

    def v3(sx, sy, colr=0xFFFFFFFF):
        x, y = ndc(sx, sy)
        return dict(x=x, y=y, z=0.0, c=colr)
    left = [dict(x=-3.0, y=0.0, z=0.0, c=0), dict(x=-2.0, y=0.5, z=0.0, c=0)]
    lr = [dict(x=-3.0, y=0.0, z=0.0, c=0), dict(x=3.0, y=0.0, z=0.0, c=0)]
    inside = [v3(10, 10), v3(20, 20)]
    tris = [v3(10, 10, 0xFF0000FF), v3(30, 10, 0xFF0000FF), v3(10, 30, 0xFF0000FF),
            v3(70, 10, 0xFF00FF00), v3(90, 10, 0xFF00FF00), v3(70, 30, 0xFF00FF00)]
    m.cmd(0x12, VT_COL_3D)
    targets = []

    def test(verts, count, reg, taken_val, fall_val, seg_off):
        a = c.put_data(gehw.pack_vertices(VT_COL_3D, verts), 4) if verts else None
        if a is not None:
            c.vaddr(a)
        tgt = c.seg(L + seg_off)
        m.cmd(0x07, count).cmd(0x09, tgt.addr & 0xFFFFFC).cmd(reg, fall_val)
        tgt.cmd(reg, taken_val)
        jump_back(tgt, m.here())
    test(left, 2, 0xCA, 2, 1, 0x1000)
    test(lr, 2, 0xCF, 2, 1, 0x2000)
    test(None, 0, 0xD9, 2, 1, 0x3000)
    test(inside, 2, 0xE0, 2, 1, 0x4000)
    a = c.put_data(gehw.pack_vertices(VT_COL_3D, tris), 4)
    c.vaddr(a)
    m.cmd(0x07, 3).cmd(0x04, (3 << 16) | 3)
    c.finish()


def register_signals(suite):
    c = suite.case('pause', 'signal', 'SIGNAL SUSPEND 0x11, SIGNAL PAUSE 0x42, CA=2, FINISH 0x10, CA=3, FINISH 0x20; '
                   'runner continues once when PAUSED', w=0, h=0, flags=1, regs=[0xCA])
    m = c.init()
    m.cmd(0xCA, 0).cmd(0x0E, 0x010011).cmd(0x0C, 0).cmd(0xCA, 1).cmd(0x0E, 0x030042).cmd(0x0C, 0)
    m.cmd(0xCA, 2).cmd(0x0F, 0x10).cmd(0x0C, 0).cmd(0xCA, 3).cmd(0x0F, 0x20).cmd(0x0C, 0)
    c = suite.case('signal_sync', 'signal', 'SIGNAL SYNC, FINISH 0x30, CA=4, FINISH 0x31', w=0, h=0, regs=[0xCA])
    m = c.init()
    m.cmd(0xCA, 0).cmd(0x0E, 0x080000).cmd(0x0C, 0).cmd(0x0F, 0x30).cmd(0x0C, 0).cmd(0xCA, 4)
    m.cmd(0x0F, 0x31).cmd(0x0C, 0)
    c = suite.case('signal_args', 'signal', 'SIGNAL SUSPEND 0xBEEF with END data 0x1234, FINISH 0xCAFE: callback args',
                   w=0, h=0, regs=[0xCA])
    m = c.init()
    m.cmd(0x0E, 0x01BEEF).cmd(0x0C, 0x1234).cmd(0x0F, 0xCAFE).cmd(0x0C, 0x5678)


def register(suite):
    register_behaviour(suite)
    register_pixel(suite)
