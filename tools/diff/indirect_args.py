#!/usr/bin/env python3
"""Indirect calls (jalr) where the EBOOT sets an argument register and our compiled C does not.

indirect_args.py OUT.tsv [JOBS]: compiles with psp-gcc every canonical function whose jalr sites set a1-a3/t0-t3,
pairs the sites in order (functions with another number of sites are listed as COUNT) and writes the missing registers.
STRONG: nothing else reads the register before the call. WEAK: something does, but not to find the call's target.
"""
import os
import re, struct, subprocess, sys, tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
GCC = os.path.expanduser("~/pspdev/bin/psp-gcc")
FLAGS = re.findall(r'"([^"]+)"', re.search(r"const FLAGS[^=]*=\s*&?\[(.*?)\];", (ROOT / "rust/r9/src/rewrite.rs").read_text(), re.S)[1])
ARGS = [5, 6, 7, 8, 9, 10, 11]; NAME = {4: "a0", 5: "a1", 6: "a2", 7: "a3", 8: "t0", 9: "t1", 10: "t2", 11: "t3"}

def rw(w):
    """(registers read, register written, is a load, base register)"""
    op, rs, rt, rd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w & 63
    if op == 0:
        if fn in (0, 2, 3): return [rt], rd, 0, 0
        if fn == 8: return [rs], 0, 0, 0
        if fn == 9: return [rs], rd, 0, 0
        if fn in (0x10, 0x12): return [], rd, 0, 0
        if fn in (0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x2e, 0x2f): return [rs, rt], 0, 0, 0
        if fn in (0x16, 0x17): return [rs], rd, 0, 0
        if fn in (0xa, 0xb): return [rs, rt, rd], rd, 0, 0
        return [rs, rt], rd, 0, 0
    if op == 1 or op in (6, 7, 22, 23): return [rs], 0, 0, 0
    if op in (2, 3): return [], 0, 0, 0
    if op in (4, 5, 20, 21): return [rs, rt], 0, 0, 0
    if 8 <= op <= 14: return [rs], rt, 0, 0
    if op == 15: return [], rt, 0, 0
    if 32 <= op <= 38: return [rs], rt, 1, rs
    if 40 <= op <= 46: return [rs, rt], 0, 0, rs
    if op == 17: return ([], rt, 0, 0) if rs in (0, 2) else ([rt], 0, 0, 0) if rs in (4, 6) else ([], 0, 0, 0)
    if op == 18: return ([], rt, 0, 0) if rs == 3 else ([rt], 0, 0, 0) if rs == 7 else ([], 0, 0, 0)
    if op == 31: return ([rt], rd, 0, 0) if fn == 0x20 else ([rs, rt], rt, 0, 0) if fn == 4 else ([rs], rt, 0, 0)
    if op in (49, 50, 53, 54, 57, 58, 61, 62): return [rs], 0, 0, rs
    return [], 0, 0, 0

def sites(ws, _):
    """one (kind per register) dict per jalr, in order"""
    n = len(ws); branch = lambda w: w >> 26 in (1, 2, 4, 5, 6, 7, 20, 21, 22, 23) or (w >> 26 == 0 and w & 63 == 8) or (w >> 26 == 17 and w >> 21 & 31 == 8)
    call = lambda w: w >> 26 == 3 or (w >> 26 == 0 and w & 63 == 9)
    lead = {0}
    for i, w in enumerate(ws):
        op = w >> 26
        if branch(w) and op != 2 and not (op == 0): lead.add(i + 1 + ((w & 0xffff) ^ 0x8000) - 0x8000)
        if branch(w): lead.add(i + 2)
    out = []
    for i, w in enumerate(ws):
        if not (w >> 26 == 0 and w & 63 == 9): continue
        seq = [i + 1] if i + 1 < n else []   # delay slot, then backwards
        j = i - 1
        while j >= 0:
            if j > 0 and call(ws[j - 1]): break          # j is another call's delay slot
            if j + 1 in lead and j + 1 <= i: break
            seq.append(j); j -= 1
        target, kinds, read = {w >> 21 & 31}, {}, set()
        for k in seq:
            r, d, load, base = rw(ws[k])
            if d in ARGS and d not in kinds: kinds[d] = "TARGET" if d in target else "WEAK" if d in read else "STRONG"
            if k != i + 1 and d in target and d: target.discard(d); target.update(r)
            read.update(r)
        out.append({r: k for r, k in kinds.items() if k != "TARGET"})
    return out

def valid(ws, base):
    """argument registers that can hold a value (own parameter or set, not lost to a call) at each jalr, in order"""
    n = len(ws); al = frozenset(ARGS); st = [None] * (n + 1); st[0] = al; work = [0]; at = {}
    def step(i, s):
        d = rw(ws[i])[1]
        return s | {d} if d in al else s
    def go(j, s):
        if 0 <= j < n and (st[j] is None or not s <= st[j]): st[j] = s | (st[j] or frozenset()); work.append(j)
    while work:
        i = work.pop(); w, s = ws[i], st[i]; op = w >> 26; t = i + 1 + ((w & 0xffff) ^ 0x8000) - 0x8000
        jr, jalr = op == 0 and w & 63 == 8, op == 0 and w & 63 == 9
        cond = op in (4, 5, 6, 7, 20, 21, 22, 23) or (op == 1) or (op in (17, 18) and w >> 21 & 31 == 8)
        if not (jr or jalr or cond or op in (2, 3)): go(i + 1, step(i, s)); continue
        a = step(i + 1, s) if i + 1 < n else s
        if jalr: at[i] = at.get(i, frozenset()) | a
        if jalr or op == 3: go(i + 2, frozenset()); continue
        if jr: continue
        if op == 2: go((w & 0x3ffffff) - base, a); continue   # an object's local jump: relocated against .text, target = addend
        always = op == 4 and w >> 16 & 1023 == 0
        go(t, a)
        if not always: go(i + 2, s if op in (20, 21, 22, 23) else a)
    return at

def obj(path):
    b = path.read_bytes(); so, = struct.unpack_from("<I", b, 32); sz, n, si = struct.unpack_from("<3H", b, 46)
    sh = [struct.unpack_from("<10I", b, so + sz * i) for i in range(n)]
    st = next(s for s in sh if s[1] == 2); strs = sh[st[6]]
    best = None
    for i in range(0, st[5], 16):
        _, v, size, info, _, sec = struct.unpack_from("<3I2BH", b, st[4] + i)
        if info & 15 == 2 and sec and (best is None or info >> 4 == 1): off = v; best = (b[sh[sec][4] + v:sh[sec][4] + v + size] if best is None or info >> 4 == 1 else best)
    return struct.unpack(f"<{len(best) // 4}I", best[:len(best) & ~3]), off // 4

b = (ROOT / "build/EBOOT.dec.BIN").read_bytes(); ph, = struct.unpack_from("<I", b, 28); pn, = struct.unpack_from("<H", b, 44)
seg = [struct.unpack_from("<8I", b, ph + 32 * i) for i in range(pn)]; seg = [s for s in seg if s[0] == 1]
rows = [l.rstrip("\n").split("\t") for l in open(ROOT / "config/link_manifest.tsv") if l.startswith("0x")]
addrs = sorted(int(r[0], 16) for r in rows); end = dict(zip(addrs, addrs[1:]))
def code(a):
    e = end.get(a, a + 64)
    for _, o, v, _, fs, *_ in seg:
        if v <= a < v + fs: return struct.unpack(f"<{(e - a) // 4}I", b[o + a - v:o + a - v + (e - a) // 4 * 4])
    return ()
def one(t):
    a, f, want, tmp = t; o = tmp / f"{a:08x}.o"; src = ROOT / f
    p = subprocess.run([GCC, *FLAGS, "-mpreferred-stack-boundary=4", "-fno-optimize-sibling-calls", "-w", "-I", str(src.parent.resolve()), "-I", str(ROOT / "rewrite/include"), "-c", str(src), "-o", str(o)], cwd=ROOT, capture_output=True, text=True)
    if p.returncode: return [(a, f, "NOCOMPILE", "")]
    try: ws, base = obj(o); at = valid(ws, base); have = [at.get(i, frozenset(ARGS)) for i, w in enumerate(ws) if w >> 26 == 0 and w & 63 == 9]
    finally: o.unlink()
    if len(have) != len(want): return [(a, f, "COUNT", f"{len(want)} EBOOT, {len(have)} ours")]
    res = []
    for i, (w, h) in enumerate(zip(want, have)):
        miss = {r: k for r, k in w.items() if r not in h}
        if miss: res.append((a, f, "STRONG" if "STRONG" in miss.values() else "WEAK", f"call {i}: " + " ".join(f"{NAME[r]}:{k}" for r, k in sorted(miss.items()))))
    return res

def main():
    with tempfile.TemporaryDirectory(dir=Path(sys.argv[1]).resolve().parent) as t:
        tmp = Path(t)
        todo = []
        for r in rows:
            a = int(r[0], 16); s = sites(code(a), False)
            if any(s): todo.append((a, r[1], s, tmp))
        print(len(rows), "functions,", len(todo), "with arguments at indirect calls", flush=True)
        with ThreadPoolExecutor(int(sys.argv[2]) if len(sys.argv) > 2 else 6) as p, open(sys.argv[1], "w") as out:
            c = Counter()
            for res in p.map(one, todo):
                for a, *rest in res: c[rest[1]] += 1; print(f"0x{a:08x}", *rest, sep="\t", file=out)
        print(dict(c))

if __name__ == "__main__":
    main()
