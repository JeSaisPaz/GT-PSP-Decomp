#!/usr/bin/env python3
"""Build work/diff/thunks.txt: thunk runtime VA -> final target runtime VA (from EBOOT j instructions)."""
import json, struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
LOAD = 0x08804000
def main():
    d = (ROOT / "build/EBOOT.dec.BIN").read_bytes()
    # load segments (from ELF32 program headers)
    phoff, phes, phnum = struct.unpack_from("<I", d, 28)[0], struct.unpack_from("<H", d, 42)[0], struct.unpack_from("<H", d, 44)[0]
    segs = []
    for i in range(phnum):
        p = struct.unpack_from("<IIIIIIII", d, phoff + i * phes)
        if p[0] == 1:
            segs.append((p[2], p[1], p[4], p[6]))  # vaddr, offset, filesz, flags
    def read(elfva, n):
        for vaddr, off, filesz, _flags in segs:
            if vaddr <= elfva < vaddr + filesz and elfva + n <= vaddr + filesz:
                return d[off + (elfva - vaddr): off + (elfva - vaddr) + n]
        return None
    names = json.loads((ROOT / "decomp/names.json").read_text())
    sizes = {}
    for line in (ROOT / "decomp/functions.jsonl").open():
        j = json.loads(line)
        sizes[int(j["addr"], 16)] = int(j["size"])
    out = {}
    for addr_hex, v in names.items():
        name = v.get("name", "")
        if not name.startswith("thunk_"):
            continue
        try:
            va = int(addr_hex, 16)
        except ValueError:
            continue
        size = sizes.get(va, 8)
        if size > 16:
            continue
        b = read(va, 4)
        if not b or len(b) < 4:
            continue
        instr = struct.unpack_from("<I", b, 0)[0]
        op = instr >> 26
        if op == 2:  # j target
            target = ((va + 4) & 0xF0000000) | ((instr & 0x03FFFFFF) << 2)
            out[LOAD + va] = LOAD + target
    # follow chains
    def canon(a):
        seen = {a}
        while a in out:
            n = out[a]
            if n in seen:
                break
            seen.add(n)
            a = n
        return a
    with (ROOT / "work/diff/thunks.txt").open("w") as f:
        for k in sorted(out):
            f.write(f"0x{k:08x} 0x{canon(k):08x}\n")
    print(f"thunks: {len(out)} entries -> work/diff/thunks.txt")

    # Tail-return stubs: entries whose first instruction is `jr ra` followed by
    # a non-control delay slot (empty `jr ra; nop`, getters `jr ra; lw v0,off(a0)`).
    stubs = set()
    for vaddr, off, filesz, flags in segs:
        if not (flags & 1):
            continue
        data = d[off:off + filesz]
        for i in range(0, max(0, len(data) - 8) + 1, 4):
            w0, w1 = struct.unpack_from("<II", data, i)
            if w0 != 0x03E00008:  # jr ra
                continue
            op = w1 >> 26
            fn = w1 & 0x3F
            if op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23):
                continue
            if op == 0 and fn in (8, 9, 12, 13):
                continue
            stubs.add(LOAD + vaddr + i)
    with (ROOT / "work/diff/tail_stubs.txt").open("w") as f:
        for a in sorted(stubs):
            f.write(f"0x{a:08x}\n")
    print(f"tail_stubs: {len(stubs)} entries -> work/diff/tail_stubs.txt")
if __name__ == "__main__":
    main()
