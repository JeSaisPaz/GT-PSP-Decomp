#!/usr/bin/env python3
"""Lists rewrites whose C converts between int and float although the EBOOT function has no such instruction.

Those are values with a wrong C type: 1.0f reaches an integer as 1 instead of 0x3f800000. Each file is compiled
for x86-64 without optimisation and its cvtt/cvtsi2ss are compared with trunc/round/ceil/floor/cvt.w.s and
cvt.s.w in the EBOOT. Expected rows: VFPU functions (vi2f/vf2i), 0xcede0 (converts in the code it jumps to) and
`x = GenBitsF32(0)` stored to an integer (0 either way).

Usage: tools/native/float_conv.py [--jobs N] [file.c ...]
Prints reached mark, address, conversions in C (to int/to float), in the bytes, file.
"""
import argparse
import re
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import mips_abi as mips

ROOT = Path(__file__).resolve().parents[2]


def in_bytes(eb, a, size):
    to_int = to_float = 0
    for w in eb.words(a, a + size):
        if w >> 26 == 17:
            fmt, fn = (w >> 21) & 31, w & 63
            to_int += fmt == 16 and fn in (12, 13, 14, 15, 36)
            to_float += fmt == 20 and fn == 32
    return to_int, to_float


def in_c(file):
    with tempfile.NamedTemporaryFile(suffix=".o", dir=ROOT / "work/lanes") as o:
        subprocess.run(["gcc", "-m64", "-std=gnu89", "-O0", "-Irewrite/include", "-w", "-c", file, "-o", o.name], cwd=ROOT, check=True)
        text = subprocess.run(["objdump", "-dr", "--no-show-raw-insn", o.name], capture_output=True, text=True, check=True).stdout
    to_int = to_float = 0
    for body in re.split(r"\n(?=[0-9a-f]{16} <)", text):
        if re.match(r"[0-9a-f]{16} <(?!gt_)", body):  # not the inline helpers of gt_fpu.h, their calls count instead
            to_int += len(re.findall(r"\tcvtt?s[sd]2si|<gt_fpu_(?:trunc|cvt_w|round|floor|ceil)\w*>", body))
            to_float += len(re.findall(r"\tcvtsi2s|<gt_fpu_cvt_s_w\w*>", body))
    return to_int, to_float


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--jobs", type=int, default=4)
    args = ap.parse_args()
    eb, sizes = mips.Eboot(), mips.load()["sizes"]
    reached = {int(l.split()[0], 16) for n in ("g0sweep_r26.txt", "oracle_reached_race_suzuka_east.txt")
               for l in open(ROOT / "work/diff/lists" / n) if l.startswith("0x")}
    todo = {}
    for line in open(ROOT / "config/link_manifest.tsv"):
        p = line.rstrip("\n").split("\t")
        if p[0].startswith("0x") and int(p[0], 16) in sizes and (not args.files or p[1] in args.files):
            todo[p[1]] = int(p[0], 16)
    with ThreadPoolExecutor(args.jobs) as ex:
        for (file, a), c in zip(todo.items(), ex.map(in_c, todo)):
            b = in_bytes(eb, a, sizes[a])
            if c[0] and not b[0] or c[1] and not b[1]:
                print("R" if a in reached else "-", f"{a:#x}", f"C {c[0]}/{c[1]}", f"bytes {b[0]}/{b[1]}", file, sep="\t")


if __name__ == "__main__":
    main()
