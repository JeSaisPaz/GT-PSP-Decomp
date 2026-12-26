"""Reader for PSP runner result files (format in gehw.py)."""
import struct


def read(path):
    d = open(path, 'rb').read()
    magic, status, lid, nev = struct.unpack_from('<4I', d, 0)
    assert magic == 0x53524547
    o = 16
    ev = [struct.unpack_from('<4I', d, o + 16 * i) for i in range(nev)]
    o += 16 * nev
    ns, = struct.unpack_from('<I', d, o); o += 4
    sync = [struct.unpack_from('<2I', d, o + 8 * i) for i in range(ns)]; o += 8 * ns
    nr, = struct.unpack_from('<I', d, o); o += 4
    regs = [struct.unpack_from('<2I', d, o + 8 * i) for i in range(nr)]; o += 8 * nr
    fbrow, h, zrow = struct.unpack_from('<3I', d, o); o += 12
    fb = d[o:o + fbrow * h]; o += fbrow * h
    z = d[o:o + zrow * h]
    zw = zrow // 2
    zv = [list(struct.unpack_from('<%dH' % zw, z, y * zrow)) for y in range(h)] if zrow else []
    return dict(status=status, id=lid, events=ev, sync=sync, regs=dict(regs), fbrow=fbrow, h=h, fb=fb, z=zv)
