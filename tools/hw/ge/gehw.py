#!/usr/bin/env python3
"""GE hardware-truth case library (GT Beyond, MIT).

Builds `cases.bin` for the PSP runner (tools/hw/ge/psp/main.c) and a
`manifest.json` describing every case. A case is a hand-built GE list plus
the memory it needs, at fixed guest addresses, so the same bytes run on the
PSP and in GeEngine/softraster/Vulkan (tools/hw/ge/hwcompare.cpp).

cases.bin (u32 little-endian stream):
  'GEHW' version
  nblocks {addr size}                     fixed user-memory blocks (PSP_SMEM_Addr)
  nglobal {addr len bytes(pad 4)}         loaded once before the first case
  ncases  { name[32] flags list_addr
            fb_addr fb_stride fb_bpp fb_w fb_h  z_addr z_stride
            nregs regs[]                  sceGeGetCmd after the list
            nchunks {addr len bytes} }
  flags bit0: after a HANDLER_PAUSE (list reads PAUSED) record and sceGeContinue once.
  flags bit1: do not dump the colour buffer (depth only).
Result host0:/gehw/out/<name>.bin:
  'GERS' status(0 ok,1 timeout,2 enqueue error) list_id nevents
  events {kind(0 signal,1 finish) a0 a1 a2}
  nsync {tag value}   tags: 1 final listsync, 2 listsync at pause, 3 drawsync(1) at pause,
                      4 events at pause, 0x100+cmd GetCmd at pause, 5 sceGeContinue result
  nregs {cmd value}
  fb_row_bytes fb_h z_row_bytes, fb rows, z rows

Every case must initialise all state it relies on and the whole dumped
fb/depth region (the GE and VRAM keep earlier contents on hardware).
Cases are registered by modules: cases_core.py (GECoreOpus), cases_tex.py
(GETexOpus); `gen.py` collects them.
"""
import json
import random
import struct

VRAM = 0x04000000
FB = VRAM                      # 480x272 colour buffer, stride 512
ZB = VRAM + 0x110000           # 16-bit depth buffer, stride 512
# The GE stores depth swizzled at ZBUFPTR; the 0x04600000 VRAM mirror shows it
# linear (measured, zdiag_m3). Depth dumps read through that mirror.
ZB_LINEAR = ZB + 0x600000
BLOCK_A = (0x09400000, 0x600000)   # global data (0x09400000..) + case-local area
BLOCK_LO = (0x08E00000, 0x10000)   # twin blocks with equal low 24 bits (BASE tests)
BLOCK_HI = (0x09E00000, 0x10000)
GLOBAL_BASE, GLOBAL_END = 0x09400000, 0x09800000
LOCAL_BASE, LOCAL_END = 0x09800000, 0x09A00000

FMT_565, FMT_5551, FMT_4444, FMT_8888 = 0, 1, 2, 3
BPP = {0: 2, 1: 2, 2: 2, 3: 4}


def f24(x):
    return struct.unpack('<I', struct.pack('<f', x))[0] >> 8


def w(cmd, data=0):
    return ((cmd & 0xFF) << 24) | (data & 0xFFFFFF)


# ---- vertex packing (same layout rules as runtime/ge/vertex.cpp) -----------
TC_SZ = {0: 0, 1: 2, 2: 4, 3: 8}
TC_AL = {0: 1, 1: 1, 2: 2, 3: 4}
COL_SZ = {0: 0, 4: 2, 5: 2, 6: 2, 7: 4}
COL_AL = {0: 1, 4: 2, 5: 2, 6: 2, 7: 4}
V3_SZ = {0: 0, 1: 3, 2: 6, 3: 12}
V3_AL = {0: 1, 1: 1, 2: 2, 3: 4}

TC_U8, TC_U16, TC_F32 = 1, 2, 3
COL_565, COL_5551, COL_4444, COL_8888 = 4, 5, 6, 7
POS_S8, POS_S16, POS_F32 = 1, 2, 3
THROUGH = 1 << 23


def vtype(tc=0, col=0, pos=POS_F32, nrm=0, through=False, idx=0):
    return tc | (col << 2) | (nrm << 5) | (pos << 7) | (idx << 11) | (THROUGH if through else 0)


def _al(off, a):
    return (off + a - 1) & ~(a - 1)


def pack_vertices(vt, verts):
    """verts: dicts with optional u,v (texture), c (u32 colour, R low), x,y,z."""
    tc, col, nrm, pos = vt & 3, (vt >> 2) & 7, (vt >> 5) & 3, (vt >> 7) & 3
    assert nrm == 0 and pos
    off = 0
    tco = off = _al(off, TC_AL[tc]); off += TC_SZ[tc]
    co = off = _al(off, COL_AL[col]); off += COL_SZ[col]
    po = off = _al(off, V3_AL[pos]); off += V3_SZ[pos]
    stride = _al(off, max(TC_AL[tc], COL_AL[col], V3_AL[pos]))
    out = bytearray()
    for v in verts:
        b = bytearray(stride)
        if tc == TC_U8:
            struct.pack_into('<BB', b, tco, int(v['u']), int(v['v']))
        elif tc == TC_U16:
            struct.pack_into('<HH', b, tco, int(v['u']), int(v['v']))
        elif tc == TC_F32:
            struct.pack_into('<ff', b, tco, v['u'], v['v'])
        if col == COL_8888:
            struct.pack_into('<I', b, co, v.get('c', 0xFFFFFFFF))
        elif col:
            struct.pack_into('<H', b, co, v.get('c', 0xFFFF))
        if pos == POS_F32:
            struct.pack_into('<fff', b, po, v['x'], v['y'], v.get('z', 0.0))
        elif pos == POS_S16:
            struct.pack_into('<hhH' if vt & THROUGH else '<hhh', b, po, int(v['x']), int(v['y']), int(v.get('z', 0)))
        else:
            struct.pack_into('<bbB' if vt & THROUGH else '<bbb', b, po, int(v['x']), int(v['y']), int(v.get('z', 0)))
        out += b
    return bytes(out)


# ---- suite / case ------------------------------------------------------------
class Suite:
    def __init__(self):
        self.globals = []          # (addr, bytes)
        self.gnext = GLOBAL_BASE
        self.cases = []
        self.rng = random.Random(0x6E5EED)

    def add_global(self, data, align=16):
        addr = _al(self.gnext, align)
        assert addr + len(data) <= GLOBAL_END, 'global area full'
        self.globals.append((addr, bytes(data)))
        self.gnext = addr + len(data)
        return addr

    def random_bytes(self, n):
        return bytes(self.rng.getrandbits(8) for _ in range(n))

    def case(self, name, family, desc, fmt=FMT_8888, w=480, h=272, depth=False, flags=0, regs=()):
        c = Case(self, name, family, desc, fmt, w, h, depth, flags, list(regs))
        assert len(name) <= 32 and all(x.name != name for x in self.cases), name
        self.cases.append(c)
        return c

    def write(self, bin_path, manifest_path):
        u = []

        def put(*vals):
            u.extend(v & 0xFFFFFFFF for v in vals)

        def blob(b):
            b = bytes(b) + b'\0' * (-len(b) % 4)
            u.extend(struct.unpack('<%dI' % (len(b) // 4), b))

        put(0x57484547, 1)
        blocks = [BLOCK_A, BLOCK_LO, BLOCK_HI]
        put(len(blocks))
        for a, s in blocks:
            put(a, s)
        globs = self.globals if any(c.needs_globals for c in self.cases) else []
        put(len(globs))
        for a, d in globs:
            put(a, len(d)); blob(d)
        put(len(self.cases))
        man = {'version': 1, 'blocks': blocks, 'fb': FB, 'zb': ZB, 'cases': []}
        for c in self.cases:
            chunks = c.chunks()
            blob(c.name.encode().ljust(32, b'\0'))
            put(c.flags, c.list_addr, FB, 512, BPP[c.fmt], c.w, c.h, (c.z_dump or ZB_LINEAR) if c.depth else 0, 512)
            put(len(c.regs), *c.regs)
            put(len(chunks))
            for a, d in chunks:
                put(a, len(d)); blob(d)
            man['cases'].append({'name': c.name, 'family': c.family, 'desc': c.desc, 'fmt': c.fmt,
                                 'w': c.w, 'h': c.h, 'depth': c.depth, 'flags': c.flags,
                                 'regs': c.regs, 'cells': c.cells})
        with open(bin_path, 'wb') as f:
            f.write(struct.pack('<%dI' % len(u), *u))
        with open(manifest_path, 'w') as f:
            json.dump(man, f, indent=1)
        return len(u) * 4


class Seg:
    """A run of command words at a fixed address."""
    def __init__(self, addr):
        self.addr = addr
        self.words = []

    def cmd(self, c, d=0):
        self.words.append(w(c, d))
        return self

    def here(self):
        return self.addr + 4 * len(self.words)


class Case:
    def __init__(self, suite, name, family, desc, fmt, w_, h, depth, flags, regs):
        self.suite, self.name, self.family, self.desc = suite, name, family, desc
        self.fmt, self.w, self.h, self.depth, self.flags, self.regs = fmt, w_, h, depth, flags, regs
        self.segs = []
        self.data = []             # (addr, bytes)
        self.dnext = LOCAL_BASE + 0x80000
        self.cells = []            # optional per-cell descriptions for the manifest
        self.needs_globals = False # set by cases that read Suite globals
        self.z_dump = None         # depth dump address (default ZB)
        self.main = self.seg(LOCAL_BASE)
        self.list_addr = LOCAL_BASE

    def seg(self, addr):
        s = Seg(addr)
        self.segs.append(s)
        return s

    def put_data(self, data, align=16):
        addr = _al(self.dnext, align)
        assert addr + len(data) <= LOCAL_END
        self.data.append((addr, bytes(data)))
        self.dnext = addr + len(data)
        return addr

    def chunks(self):
        out = [(s.addr, struct.pack('<%dI' % len(s.words), *s.words)) for s in self.segs if s.words]
        return out + self.data

    # ---- common list pieces (on the main segment unless given) --------------
    def init(self, s=None):
        s = s or self.main
        s.cmd(0x10, 0x090000).cmd(0x13, 0)
        s.cmd(0x9C, FB & 0xFFFFFF).cmd(0x9D, 512).cmd(0xD2, self.fmt)
        s.cmd(0x9E, ZB & 0xFFFFFF).cmd(0x9F, 512)
        s.cmd(0x15, 0).cmd(0x16, (271 << 10) | 479)
        s.cmd(0xD4, 0).cmd(0xD5, (271 << 10) | 479)
        s.cmd(0x4C, (2048 - 240) << 4).cmd(0x4D, (2048 - 136) << 4)
        for c, v in ((0x42, 240.0), (0x43, -136.0), (0x44, -16384.0), (0x45, 2048.0), (0x46, 2048.0), (0x47, 32768.0),
                     (0x48, 1.0), (0x49, 1.0), (0x4A, 0.0), (0x4B, 0.0)):
            s.cmd(c, f24(v))
        for c in range(0x17, 0x29):
            s.cmd(c, 0)
        s.cmd(0x1C, 1)                     # depth clip/clamp as sceGu default
        s.cmd(0xD3, 0).cmd(0xE7, 0).cmd(0xE8, 0).cmd(0xE9, 0)
        s.cmd(0xD6, 0).cmd(0xD7, 0xFFFF).cmd(0x9B, 0).cmd(0x50, 1).cmd(0x51, 0)
        s.cmd(0x53, 0).cmd(0x55, 0xFFFFFF).cmd(0x58, 0xFF).cmd(0xC0, 0)
        s.cmd(0xDF, 0).cmd(0xE0, 0).cmd(0xE1, 0).cmd(0xE6, 3)
        s.cmd(0xDB, 0xFF0001).cmd(0xDC, 0xFF0001).cmd(0xDD, 0).cmd(0xDE, 7)
        s.cmd(0xD8, 1).cmd(0xD9, 0).cmd(0xDA, 0)
        for c in (0xE2, 0xE3, 0xE4, 0xE5):
            s.cmd(c, 0)
        s.cmd(0xC9, 0).cmd(0xCA, 0).cmd(0xC2, 0).cmd(0xC6, 0).cmd(0xC7, 0).cmd(0xC8, 0)
        self.identity(s)
        return s

    def identity(self, s=None):
        s = s or self.main
        for num, n in ((0x3A, 12), (0x3C, 12), (0x3E, 16), (0x40, 12)):
            s.cmd(num, 0)
            for i in range(n):
                diag = (i % 4 == i // 4) if n == 16 else (i in (0, 4, 8))
                s.cmd(num + 1, f24(1.0 if diag else 0.0))

    def vaddr(self, addr, s=None):
        s = s or self.main
        assert (addr >> 24) == 0x09
        s.cmd(0x01, addr)

    def draw(self, vt, prim, verts, s=None):
        s = s or self.main
        data = pack_vertices(vt, verts)
        a = self.put_data(data, 4)
        s.cmd(0x12, vt)
        self.vaddr(a, s)
        s.cmd(0x04, (prim << 16) | len(verts))
        return a

    def clear(self, color=0, z=0, bits=0x700, s=None):
        s = s or self.main
        s.cmd(0xD3, 1 | bits)
        self.draw(vtype(col=COL_8888, pos=POS_S16, through=True), 6,
                  [dict(x=0, y=0, z=z, c=color), dict(x=480, y=272, z=z, c=color)], s)
        s.cmd(0xD3, 0)

    def transfer(self, src, src_stride, dst, dst_stride, w_, h, bpp4, sx=0, sy=0, dx=0, dy=0, s=None):
        s = s or self.main
        s.cmd(0xB2, src & 0xFFFFFF).cmd(0xB3, ((src >> 8) & 0xFF0000) | src_stride)
        s.cmd(0xB4, dst & 0xFFFFFF).cmd(0xB5, ((dst >> 8) & 0xFF0000) | dst_stride)
        s.cmd(0xEB, sx | (sy << 10)).cmd(0xEC, dx | (dy << 10)).cmd(0xEE, (w_ - 1) | ((h - 1) << 10))
        s.cmd(0xEA, 1 if bpp4 else 0).cmd(0xCC, 0)

    def texture(self, addr, bufw, log2w, log2h, fmt=3, filt=0, wrap=0, func=0x103, s=None):
        s = s or self.main
        s.cmd(0xA0, addr & 0xFFFFF0).cmd(0xA8, ((addr >> 8) & 0x0F0000) | bufw)
        s.cmd(0xB8, log2w | (log2h << 8)).cmd(0xC2, 0).cmd(0xC3, fmt)
        s.cmd(0xC6, filt).cmd(0xC7, wrap).cmd(0xC9, func).cmd(0x1E, 1).cmd(0xCB, 0)

    def finish(self, s=None):
        s = s or self.main
        s.cmd(0x0F, 0).cmd(0x0C, 0)
