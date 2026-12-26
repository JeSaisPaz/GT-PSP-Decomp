#!/usr/bin/env python3
"""Compare the memory stick a native run and a recompiled run wrote: savecmp.py NATIVE_MS0 RECOMP_MS0.

Every file must be byte equal. GAME.DAT may differ, after decryption and inflation, only in the two fields
where the original writes leftover stack bytes and the native build writes 0:

  unused gear slots     0x0012ad70 copies 12 gear values into the car, 0x001454d4 writes reverse and the car's
                        gears only; the slots after the last gear are the frame of 0x0012ad70.
  garage event padding  0x000143d4 builds the calendar event on the stack and never writes +6..+8, +0x0d..+0x10.

A byte is excused only if it lies in such a field and the native byte is 0.
Prints one line; exit status 0 for "equal" and "equal except ...", 1 for "differ".
"""
import binascii
import random
import re
import struct
import sys
import zlib
from pathlib import Path

GEARS = "unused gear slots"
EVENT = "garage event padding"
EVENT_SIZE = 0x94


def lcg(state):
    """One step of MCipher's second keystream (0x0044bf60)."""
    state = (state * 0x11 + 0x11) & 0xFFFFFFFF
    v = state
    for shift, mask in ((1, 0x55555555), (2, 0x33333333), (4, 0x0F0F0F0F)):
        v = (((v >> shift) & mask) | ((v & mask) << shift)) & 0xFFFFFFFF
    w = (((v >> 8) & 0x00FF00FF) | ((v & 0x00FF00FF) << 8)) & 0xFFFFFFFF
    v = (v & 0x00FF0000) | (((w & 0xFFFF) | (((v >> 8) & 0xFF) << 16)) >> 8)
    w = (((w >> 16) << 24) | v) & 0xFFFFFFFF
    v = (v * 0x100 + w + 0x101) & 0xFFFFFFFF
    return state, w ^ (((v >> 16) + v * 0x10000) & 0xFFFFFFFF)


def mt19937(seed):
    """The reference MT19937 seeding (init_genrand), run by Python's generator."""
    mt = [seed]
    for i in range(1, 624):
        mt.append((0x6C078965 * (mt[-1] ^ (mt[-1] >> 30)) + i) & 0xFFFFFFFF)
    r = random.Random()
    r.setstate((3, (*mt, 624), None))
    return r


def payload(data):
    """GAME.DAT -> the serialised save: MCipher (obsidian/27), then raw deflate behind an 8 byte header."""
    b = bytearray(data)
    n = len(b)
    s1, s2 = (struct.unpack("<f", struct.pack("<I", x))[0] for x in (0x3EA770CA, 0x3F5BC524))
    f32 = lambda x: struct.unpack("<f", struct.pack("<f", x))[0]
    for i, j in ((0, int(f32(f32(n - 4) * s2))), (4, 4 + int(f32(f32(n - 8) * s1)))):
        b[i : i + 4], b[j : j + 4] = b[j : j + 4], b[i : i + 4]
    time, crc_key = struct.unpack_from(">2I", b)
    mt, state = mt19937((crc_key + time) & 0xFFFFFFFF), crc_key ^ time
    words = (n - 8) // 4
    for p in range(8, 8 + 4 * words, 4):
        state, x = lcg(state)
        struct.pack_into(">I", b, p, mt.getrandbits(32) ^ ((x + struct.unpack_from(">I", b, p)[0]) & 0xFFFFFFFF))
    for p in range(8 + 4 * words, n):
        state, x = lcg(state)
        b[p] = ((x + b[p]) ^ mt.getrandbits(32)) & 0xFF
    body = bytes(b[8:])
    if binascii.crc32(body) != crc_key ^ 0x3039 or body[:4] != bytes.fromhex("c5eef7ff"):
        raise ValueError("not a GAME.DAT of this game (CRC or deflate header)")
    return zlib.decompress(body[8:], -15)


def gear_slots(a):
    """Offsets after the last gear of every car's gear list in the native payload `a`."""
    out = set()
    # A car's gear list follows 16 bytes of 0xff: reverse, then falling ratios, then zeros up to 12 slots.
    for m in re.finditer(rb"(?<=\xff{16})", a):
        at = m.start()
        if at + 24 > len(a):
            break
        g = struct.unpack_from("<12H", a, at)
        used = next((i for i, v in enumerate(g) if v == 0), 12)
        if 2 <= used < 12 and all(x > y for x, y in zip(g[1:used], g[2:used])) and not any(g[used:]):
            out.update(range(at + 2 * used, at + 24))
    return out


def event_padding(a):
    """Padding offsets of the calendar's garage events. The calendar is u32 date, u32 count, count records of
    0x94 bytes; +4 of a record is its type, 1 for the garage event of 0x000143d4 (other types use +6, +7)."""
    best = (0, 0)
    for at in range(0, len(a) - 8 - EVENT_SIZE):
        # The dates are Julian day numbers (0x0025xxxx).
        if a[at + 2] != 0x25 or a[at + 3]:
            continue
        count = struct.unpack_from("<I", a, at + 4)[0]
        if not best[0] < count <= 100 or at + 8 + count * EVENT_SIZE > len(a):
            continue
        first = at + 8
        if all(a[e + 2] == 0x25 and not a[e + 3] and 1 <= a[e + 4] <= 3 for e in range(first, first + count * EVENT_SIZE, EVENT_SIZE)):
            best = (count, first)
    count, first = best
    return {
        e + pad
        for e in range(first, first + count * EVENT_SIZE, EVENT_SIZE)
        if a[e + 4] == 1
        for pad in (6, 7, 0x0D, 0x0E, 0x0F)
    }


def compare_payloads(native, recomp):
    """(bytes excused per field, offsets of differences nothing excuses)."""
    if len(native) != len(recomp):
        return {}, [min(len(native), len(recomp))]
    diff = [i for i, (x, y) in enumerate(zip(native, recomp)) if x != y]
    fields = {GEARS: gear_slots(native), EVENT: event_padding(native)} if diff else {}
    found, rest = {}, []
    for i in diff:
        name = next((k for k, v in fields.items() if i in v), None) if native[i] == 0 else None
        if name:
            found[name] = found.get(name, 0) + 1
        else:
            rest.append(i)
    return found, rest


def compare_trees(native, recomp):
    """(excused bytes per field, what differs)."""
    native, recomp = Path(native), Path(recomp)
    files = [{p.relative_to(r) for p in r.rglob("*") if p.is_file()} for r in (native, recomp)]
    found, bad = {}, [f"{p} only on one side" for p in sorted(files[0] ^ files[1])]
    for p in sorted(files[0] & files[1]):
        a, b = (native / p).read_bytes(), (recomp / p).read_bytes()
        if a == b:
            continue
        if p.name != "GAME.DAT":
            bad.append(str(p))
            continue
        excused, rest = compare_payloads(payload(a), payload(b))
        for k, v in excused.items():
            found[k] = found.get(k, 0) + v
        if rest:
            bad.append(f"{p} ({len(rest)} payload bytes, first at {rest[0]:#x})")
    return found, bad


def main():
    found, bad = compare_trees(*sys.argv[1:3])
    if bad:
        print("differ: " + ", ".join(bad))
        sys.exit(1)
    print("equal except " + ", ".join(f"{k} ({v} B)" for k, v in sorted(found.items())) if found else "equal")


if __name__ == "__main__":
    main()
