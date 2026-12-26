"""GE reciprocal-table measurement cases (GECoreOpus, MIT).

recip_f24_*: GERecip (float24 reciprocal). One 1-pixel transformed sprite per
  15-bit float24 mantissa i of w = 2^e * (1 + i/32768); clip_z = 1, projection
  w = vertex z, viewport z scale 2^(16+e), centre -1, so the depth written is
  q - 1 where q is the GE's reciprocal significand (65536 for i = 0).
  Pixel (x, y) of the 256-wide block holds mantissa i = y*256 + x (step > 1:
  i = (y*256 + x) * step).
recip_setup_*: GESetupRecip (triangle-setup reciprocal of |det|). Through-mode
  triangles with 12.4 corners (0,0), (a,c), (1,256) relative to a cell, so
  det = 256a - c = 65536 + idx exactly; depth plane values 1000/64000/30000.
  The depth pixels pin q per triangle (tools/hw/ge/recip_solve.py).
"""
import gehw
from gehw import FMT_8888, vtype, f24, COL_8888, POS_F32
from cases_core import ndc

VT_3D = vtype(col=COL_8888, pos=POS_F32)
VT_THR = vtype(col=COL_8888, pos=POS_F32, through=True)

SETUP_J = tuple(range(256))   # every index: the table is fully determined by measurement
CELL_W, CELL_H = 33, 17
COLS, ROWS = 480 // CELL_W, 272 // CELL_H
SETUP_V = (1000, 64000, 30000)


def recip_case(suite, name, e, step):
    n = 32768 // step
    rows = (n + 255) // 256
    c = suite.case(name, 'recip', 'GERecip: w = 2^%d * (1 + i/32768), i = (y*256+x)*%d; depth = q - 1' % (e, step),
                   fmt=FMT_8888, w=256, h=rows, depth=True, flags=2)
    s = c.init()
    c.clear(0xFF000000, 0)
    s.cmd(0x3E, 0)
    for v in (1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0):
        s.cmd(0x3F, f24(float(v)))
    s.cmd(0x44, f24(float(2 ** (16 + e)))).cmd(0x47, f24(-1.0))
    s.cmd(0x23, 1).cmd(0xDE, 1).cmd(0xE7, 0)
    verts = []
    for k in range(n):
        i = k * step
        w = (2.0 ** e) * (1.0 + i / 32768.0)
        px, py = k % 256, k // 256
        for sx, sy in ((px + 0.05, py + 0.05), (px + 0.95, py + 0.95)):
            nx, ny = ndc(sx, sy)
            verts.append(dict(x=nx * w, y=ny * w, z=w, c=0xFFFFFFFF))
    per = 32768
    for o in range(0, len(verts), per):
        c.draw(VT_3D, 6, verts[o:o + per])
    c.finish()


def setup_indices():
    return [seg * 256 + j for seg in range(256) for j in SETUP_J]


def setup_geometry(idx):
    a = 256 + (idx + 255) // 256
    cc = 256 * a - 65536 - idx
    assert 0 <= cc <= 255 and 256 * a - cc == 65536 + idx
    return a, cc


def setup_cases(suite, indices, prefix='recip_setup'):
    per = COLS * ROWS
    for n0 in range(0, len(indices), per):
        chunk = indices[n0:n0 + per]
        c = suite.case('%s_%03d' % (prefix, n0 // per), 'recip_setup',
                       'GESetupRecip: det = 65536 + idx, indices %d..%d of the list' % (n0, n0 + len(chunk) - 1),
                       fmt=FMT_8888, w=480, h=272, depth=True, flags=2)
        s = c.init()
        c.clear(0xFF000000, 0)
        s.cmd(0x23, 1).cmd(0xDE, 1).cmd(0xE7, 0)
        verts = []
        for k, idx in enumerate(chunk):
            a, cc = setup_geometry(idx)
            x0, y0 = (k % COLS) * CELL_W, (k // COLS) * CELL_H
            pts = ((0, 0), (a, cc), (1, 256))
            for (dx, dy), z in zip(pts, SETUP_V):
                verts.append(dict(x=x0 + dx / 16.0, y=y0 + dy / 16.0, z=float(z), c=0xFFFFFFFF))
            c.cells.append(idx)
        c.draw(VT_THR, 3, verts)
        c.finish()


def register(suite):
    recip_case(suite, 'recip_f24_e0', 0, 1)
    recip_case(suite, 'recip_f24_e1', 1, 8)
    recip_case(suite, 'recip_f24_em1', -1, 8)
    setup_cases(suite, setup_indices())


def diag_cases(suite, name='zdiag', z_dump=None):
    """Depth pipeline probes: identity projection, w = 1, various z scale/centre."""
    c = suite.case(name, 'recip', 'z pipeline probe: cell k = (S, C, z) from cells list', fmt=FMT_8888, w=480,
                   h=32, depth=True, flags=2)
    c.z_dump = z_dump
    s = c.init()
    c.clear(0xFF000000, 0)
    s.cmd(0x23, 1).cmd(0xDE, 1).cmd(0xE7, 0)
    k = 0
    for S in (16384.0, 32768.0, 65536.0, -16384.0):
        for C in (0.0, 32768.0, -1.0, 16384.0):
            for z in (0.0, 0.25, 0.5, -0.5):
                s.cmd(0x44, f24(S)).cmd(0x47, f24(C))
                px, py = (k % 60) * 8, (k // 60) * 8
                a, b = ndc(px + 1, py + 1), ndc(px + 7, py + 7)
                c.draw(VT_3D, 6, [dict(x=a[0], y=a[1], z=z, c=0xFFFFFFFF), dict(x=b[0], y=b[1], z=z, c=0xFFFFFFFF)])
                c.cells.append((S, C, z))
                k += 1
    # w via projection: w = vertex z (m11), clip_z = 1 (m14), S 65536, C -1.
    s.cmd(0x3E, 0)
    for v in (1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0):
        s.cmd(0x3F, f24(float(v)))
    s.cmd(0x44, f24(65536.0)).cmd(0x47, f24(-1.0))
    for wv in (1.0, 1.5, 2.0, 3.0, 0.75):
        px, py = (k % 60) * 8, (k // 60) * 8
        a, b = ndc(px + 1, py + 1), ndc(px + 7, py + 7)
        c.draw(VT_3D, 6, [dict(x=a[0] * wv, y=a[1] * wv, z=wv, c=0xFFFFFFFF), dict(x=b[0] * wv, y=b[1] * wv, z=wv, c=0xFFFFFFFF)])
        c.cells.append(('proj w', wv))
        k += 1
    c.finish()
