#!/usr/bin/env python3
"""Find EBOOT addresses kept as unrelocated ELF-VA integer literals in the canonical rewrites.

The original code builds addresses with lui/addiu (or lui + load/store) pairs that carry PSP HI16/LO16
relocations, so the loader adds the load base (0x08804000). A rewrite that spells such an address as an
integer literal (`(u32 *) 0x54c8a8`, `f(0x10c)`) matches the unrelocated EBOOT bytes but is wrong once
loaded: natively it points below the guest arena (crash #8 0x311b20, #10 0x2c2c60, user_main's 0x10c).

For every function of config/link_manifest.tsv it pairs each LO16 relocation with the closest preceding
HI16 relocation whose `lui` writes the LO16 instruction's base register, computes the ELF VA it builds
(segment base + (hi << 16) + sign-extended lo), and reports integer literals in the canonical rewrite file
equal to one of those values, or to one under a GE command byte (0x0a4dcda8, a call to 0x4dcda8: 0x34f258,
which left two cars undrawn). A literal equal to a small struct offset or count can match by accident:
review each hit against the disassembly.

Usage: find_elf_literals.py [--elf build/EBOOT.dec.BIN] [--min 0x100] [--out report.tsv]
"""
import argparse
import bisect
import json
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LIT_RE = re.compile(r"(?<![\w.])(0[xX][0-9a-fA-F]+|[1-9][0-9]*)[uUlL]*(?![\w.])")
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
# `#define NAME(addr) (sym_00497d9c + ((addr) - 0x00497d9c))`: a literal argument of NAME is rebased on a symbol
REBASE_RE = re.compile(r"^\s*#\s*define\s+(\w+)\s*\([^)]*\)[^\n]*_[0-9a-fA-F]{8}\b", re.M)


def load_elf(path):
    data = Path(path).read_bytes()
    phoff, shoff = struct.unpack_from("<II", data, 28)
    phentsize, phnum, shentsize, shnum = struct.unpack_from("<HHHH", data, 42)
    segs = []  # (vaddr, file offset, filesz) of PT_LOAD, in program header order (relocation bases)
    for i in range(phnum):
        ptype, off, vaddr, _pa, filesz, _memsz = struct.unpack_from("<IIIIII", data, phoff + i * phentsize)
        if ptype == 1:
            segs.append((vaddr, off, filesz))
    relocs = []  # (ELF VA of the relocated word, type, abase)
    for i in range(shnum):
        _name, stype, _fl, _addr, off, size, *_ = struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
        if stype == 0x700000A0:
            for j in range(size // 8):
                addr, info = struct.unpack_from("<II", data, off + j * 8)
                relocs.append((segs[(info >> 8) & 0xFF][0] + addr, info & 0xFF, (info >> 16) & 0xFF))
    relocs.sort()

    def word(va):
        for vaddr, off, filesz in segs:
            if vaddr <= va < vaddr + filesz:
                return struct.unpack_from("<I", data, off + va - vaddr)[0]
        return None
    return segs, relocs, word


def built_addresses(segs, relocs, word):
    """[(LO16 site, ELF VA)] for every HI16/LO16 pair."""
    out, his = [], []
    for va, rtype, abase in relocs:
        if rtype == 5:
            w = word(va)
            if w is not None and w >> 26 == 0x0F:  # lui rt, imm
                his.append((va, (w >> 16) & 31, w & 0xFFFF))
        elif rtype == 6:
            w = word(va)
            if w is None:
                continue
            rs, lo = (w >> 21) & 31, w & 0xFFFF
            lo -= 0x10000 if lo & 0x8000 else 0
            for hva, rt, hi in reversed(his[-16:]):
                if rt == rs and va - hva < 0x400:
                    out.append((va, (segs[abase][0] + (hi << 16) + lo) & 0xFFFFFFFF))
                    break
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--elf", default=str(ROOT / "build/EBOOT.dec.BIN"))
    ap.add_argument("--manifest", default=str(ROOT / "config/link_manifest.tsv"))
    ap.add_argument("--functions", default=str(ROOT / "decomp/functions.jsonl"))
    ap.add_argument("--min", type=lambda s: int(s, 0), default=0x100,
                    help="ignore built addresses below this ELF VA (default 0x100)")
    ap.add_argument("--out")
    a = ap.parse_args()
    segs, relocs, word = load_elf(a.elf)
    fns = {}
    for line in Path(a.functions).read_text().splitlines():
        rec = json.loads(line)
        fns[int(rec["addr"], 16)] = int(rec["size"])
    starts = sorted(fns)
    by_fn = defaultdict(set)
    for site, value in built_addresses(segs, relocs, word):
        i = bisect.bisect_right(starts, site) - 1
        if i >= 0 and site < starts[i] + fns[starts[i]] and value >= a.min:
            by_fn[starts[i]].add(value)
    rows = []
    for line in Path(a.manifest).read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        addr, src, *_ = line.split("\t")
        values = by_fn.get(int(addr, 16))
        under_command = {v for v in values or () if v >= 0x10000}
        path = ROOT / src
        if not values or not path.exists():
            continue
        text = COMMENT_RE.sub(lambda m: "\n" * m.group(0).count("\n"), path.read_text(errors="replace"))
        rebase = tuple(f"{name}(" for name in REBASE_RE.findall(text))
        for n, ln in enumerate(text.splitlines(), 1):
            for m in LIT_RE.finditer(ln):
                v = int(m.group(1), 0)
                if (v in values or v >> 24 and v & 0xFFFFFF in under_command) and not (rebase and ln[:m.start()].rstrip().endswith(rebase)) \
                        and f"_{v:08x}" not in ln.lower():  # `sym_00497d9c + (x - 0x497d9c)`
                    rows.append((addr, src, n, f"0x{v:x}", ln.strip()))
    lines = ["function\tfile\tline\telf_va\tsource"] + ["\t".join(map(str, r)) for r in rows]
    if a.out:
        Path(a.out).write_text("\n".join(lines) + "\n")
    print("\n".join(lines))
    print(f"{len(rows)} literal(s) in {len({r[1] for r in rows})} file(s)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
