#!/usr/bin/env python3
"""PSNR + diff image between two PNGs (e.g. softraster output vs a PPSSPP screenshot).

Usage: compare_image.py ours.png reference.png [--diff diff.png] [--gain 4] [--json]
Stdlib only (8-bit RGB/RGBA/grey PNGs, non-interlaced). MIT licensed.
"""
import argparse
import json
import math
import struct
import sys
import zlib


def read_png(path):
    data = open(path, 'rb').read()
    if data[:8] != b'\x89PNG\r\n\x1a\n':
        raise ValueError(f'{path}: not a PNG')
    off, idat, hdr, palette = 8, b'', None, None
    while off < len(data):
        (n,) = struct.unpack_from('>I', data, off)
        kind = data[off + 4:off + 8]
        body = data[off + 8:off + 8 + n]
        off += 12 + n
        if kind == b'IHDR':
            hdr = struct.unpack('>IIBBBBB', body)
        elif kind == b'PLTE':
            palette = body
        elif kind == b'IDAT':
            idat += body
        elif kind == b'IEND':
            break
    w, h, depth, ctype, _, _, interlace = hdr
    if depth != 8 or interlace or ctype not in (0, 2, 3, 4, 6):
        raise ValueError(f'{path}: unsupported PNG (depth {depth}, type {ctype}, interlace {interlace})')
    bpp = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    raw = zlib.decompress(idat)
    stride = w * bpp
    prev = bytearray(stride)
    rgb = bytearray(w * h * 3)
    pos = 0
    for y in range(h):
        ft = raw[pos]
        line = bytearray(raw[pos + 1:pos + 1 + stride])
        pos += 1 + stride
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if ft == 1:
                line[i] = (line[i] + a) & 255
            elif ft == 2:
                line[i] = (line[i] + b) & 255
            elif ft == 3:
                line[i] = (line[i] + ((a + b) >> 1)) & 255
            elif ft == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else (b if pb <= pc else c))) & 255
        prev = line
        for x in range(w):
            o = (y * w + x) * 3
            if ctype in (2, 6):
                rgb[o:o + 3] = line[x * bpp:x * bpp + 3]
            elif ctype == 3:
                k = line[x] * 3
                rgb[o:o + 3] = palette[k:k + 3]
            else:
                rgb[o:o + 3] = bytes([line[x * bpp]]) * 3
    return w, h, rgb


def write_png(path, w, h, rgb):
    raw = b''.join(b'\x00' + bytes(rgb[y * w * 3:(y + 1) * w * 3]) for y in range(h))

    def chunk(kind, body):
        return struct.pack('>I', len(body)) + kind + body + struct.pack('>I', zlib.crc32(kind + body) & 0xFFFFFFFF)

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
                + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def compare(a_path, b_path, diff_path=None, gain=4):
    wa, ha, a = read_png(a_path)
    wb, hb, b = read_png(b_path)
    if (wa, ha) != (wb, hb):
        raise ValueError(f'size mismatch {wa}x{ha} vs {wb}x{hb}')
    sq = 0
    peak = 0
    differing = 0
    diff = bytearray(len(a))
    for p in range(0, len(a), 3):
        dmax = 0
        for i in range(3):
            d = abs(a[p + i] - b[p + i])
            sq += d * d
            dmax = max(dmax, d)
            diff[p + i] = min(255, d * gain)
        peak = max(peak, dmax)
        differing += dmax > 8
    mse = sq / len(a)
    psnr = float('inf') if mse == 0 else 10 * math.log10(255 * 255 / mse)
    if diff_path:
        write_png(diff_path, wa, ha, diff)
    return {'width': wa, 'height': ha, 'psnr_db': psnr, 'mse': mse, 'max_diff': peak,
            'pixels_over_8': differing, 'pixels_over_8_pct': 100.0 * differing / (wa * ha)}


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('ours')
    ap.add_argument('reference')
    ap.add_argument('--diff', help='write |ours-reference|*gain as PNG')
    ap.add_argument('--gain', type=int, default=4)
    ap.add_argument('--json', action='store_true')
    args = ap.parse_args()
    r = compare(args.ours, args.reference, args.diff, args.gain)
    if args.json:
        print(json.dumps(r))
    else:
        print(f"PSNR {r['psnr_db']:.2f} dB  MSE {r['mse']:.2f}  max diff {r['max_diff']}  "
              f"pixels >8: {r['pixels_over_8']} ({r['pixels_over_8_pct']:.2f}%)")
    return 0


if __name__ == '__main__':
    sys.exit(main())
