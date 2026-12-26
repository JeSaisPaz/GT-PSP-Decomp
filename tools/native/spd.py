#!/usr/bin/env python3
"""spd.py RAM.bin...: the player's display data out of gt_native --dump-ram images of race_suzuka_east_native.

The race display object (0x122f4's first argument) holds at +4 a pointer to the manager of the display data;
0x8f730 picks the current one of its three buffers. Speed is also given as bits, so that a last-place
difference shows. --hud ADDR: another address of the race display object (another scenario)."""
import argparse
import struct

BASE = 0x08000000

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--hud', type=lambda x: int(x, 0), default=0x09CFFC00)
ap.add_argument('ram', nargs='+')
args = ap.parse_args()

for path in args.ram:
    try:
        with open(path, 'rb') as file:
            ram = file.read()
        word = lambda a: struct.unpack_from('<I', ram, a - BASE)[0]
        real = lambda a: struct.unpack_from('<f', ram, a - BASE)[0]
        half = lambda a: struct.unpack_from('<h', ram, a - BASE)[0]
        data = word(word(args.hud + 4))
        current = data + 0x38 + ram[data + 1 - BASE] * 0x14C
        print('%s speed %.4f (%08x) revs %.0f shift %d limit %d gear? %x pos %s' % (
            path, real(current + 0x10), word(current + 0x10), real(current + 8), half(current + 0xC),
            half(current + 0xE), word(current + 0x138), ' '.join('%.3f' % real(current + o) for o in (0x24, 0x28, 0x2C, 0x30))))
    except (OSError, struct.error, IndexError) as error:
        print('%s: %s' % (path, error))
