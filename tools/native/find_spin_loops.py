#!/usr/bin/env python3
"""Candidate spin-wait loops for GT_POLL().

Natively, guest time and interrupts advance only at imports, so a loop polling a flag that a vblank or
alarm handler sets never exits. This lists candidates from the original EBOOT code: backward branches
inside one Ghidra function whose loop body (target .. delay slot) makes no call (jal/jalr/bal/syscall)
and loads from a writable global (an address built by lui/addiu/move chains in straight-line code back
to the function start, or a field of an object whose pointer is loaded from such a global; inside
.data/.bss). Instruction words come from the loader's relocated image (gt_native --dump-image): PRX
immediates in the file are relative to their segment. Each loop is mapped to the canonical rewrite file of its function
(config/link_manifest.tsv) and to the lines there that reference the global's symbol (a name ending in
the nearest lower address of a data symbol of that file), and joined with the function's latest r9
ledger flags (work/diff/results: original_proven_loop / original_no_return / verdict_flags).

It never edits rewrite files. Output: TSV (--out, default work/g2/spin_loops.tsv) and a summary.
"""
import argparse
import bisect
import json
import re
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOAD_BASE = 0x08804000
sys.path.insert(0, str(Path(__file__).resolve().parent))
from unify_protos import decode_regs  # noqa: E402

LOADS = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x31, 0x32, 0x36}  # lb lh lwl lw lbu lhu lwr lwc1 lv.s lv.q
STORES = {0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x39, 0x3A, 0x3E}  # sb sh swl sw swr swc1 sv.s sv.q
BRANCH_OPS = {0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17}
SYM_RE = re.compile(r"\b([A-Za-z_]\w*?_([0-9a-fA-F]{8}))\b")


def simm(w):
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


class Elf:
    def __init__(self, path, image):
        self.data = Path(path).read_bytes()
        self.image = Path(image).read_bytes()  # [LOAD_BASE, image end) as relocated by the loader
        shoff, = struct.unpack_from("<I", self.data, 32)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", self.data, 46)
        secs = [struct.unpack_from("<10I", self.data, shoff + i * shentsize) for i in range(shnum)]
        stroff = secs[shstrndx][4]
        self.code, self.writable = [], []
        for s in secs:
            name = self.data[stroff + s[0]: self.data.index(b"\0", stroff + s[0])].decode()
            if not (s[2] & 0x2) or not s[5]:
                continue
            if s[2] & 0x4:
                self.code.append((s[3], s[3] + s[5], s[4]))
            elif s[2] & 0x1:
                self.writable.append((s[3], s[3] + s[5], name))

    def word(self, va):
        for lo, hi, _off in self.code:
            if lo <= va < hi and va + 4 <= len(self.image):
                return struct.unpack_from("<I", self.image, va)[0]
        return None

    def section_of_global(self, guest):
        va = guest - LOAD_BASE
        for lo, hi, name in self.writable:
            if lo <= va < hi:
                return name
        return None


def branch_target(w, pc):
    """Target of a conditional branch at pc, or None."""
    op = w >> 26
    rt = (w >> 16) & 31
    if op in BRANCH_OPS or (op == 1 and rt in (0, 1, 2, 3)) or (op == 0x11 and ((w >> 21) & 31) == 8) or \
            (op == 0x12 and ((w >> 21) & 31) == 8):
        return pc + 4 + (simm(w) << 2)
    return None


def is_call(w):
    op, rt, fn = w >> 26, (w >> 16) & 31, w & 63
    return op == 3 or (op == 0 and fn in (9, 12)) or (op == 1 and rt in (0x10, 0x11, 0x12, 0x13))


def base_value(elf, load_pc, base, floor, depth=0):
    """Value of register `base` just before load_pc, scanning straight-line code back to floor:
    ('addr', A) when lui/addiu/move chains build the constant A, ('ptr', A) when it was loaded from
    the global word at A (a struct pointer kept in a global), else None. Paths merging into the loop
    are not followed: the result is a candidate, not a proof."""
    pc = load_pc - 4
    addend = 0
    while pc >= floor:
        w = elf.word(pc)
        if w is None:
            return None
        op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
        if op == 0x0F and rt == base:  # lui
            return ("addr", (((w & 0xFFFF) << 16) + addend) & 0xFFFFFFFF)
        if op == 0x09 and rt == base:  # addiu base, src, imm
            addend += simm(w)
            if rs != base:
                base = rs
        elif op == 0 and fn in (0x21, 0x25) and rd == base and 0 in (rs, rt):  # move (addu/or with $zero)
            base = rs or rt
        elif op == 0x23 and rt == base and depth < 2:  # lw base, off(src): pointer loaded from a global
            src = base_value(elf, pc, rs, floor, depth + 1) if rs else None
            if src is not None and src[0] == "addr":
                return ("ptr", (src[1] + simm(w)) & 0xFFFFFFFF) if addend == 0 else None
            return None
        else:
            dec = decode_regs(w)
            if dec is None or f"r{base}" in dec[1]:
                return None
        if base == 0:
            return None
        pc -= 4
    return None


def loops_in(elf, start, end, max_body, runup):
    for pc in range(start, end, 4):
        w = elf.word(pc)
        if w is None:
            continue
        tgt = branch_target(w, pc)
        if tgt is None or tgt > pc or tgt < start:
            continue
        body_end = pc + 8  # include the delay slot
        if (body_end - tgt) // 4 > max_body:
            continue
        globals_, calls, stores = [], False, 0
        # Registers the body steps (addiu r, r, imm / addu|subu|or r, r, x): a load based on one walks
        # an array or list, it does not poll a fixed flag.
        stepped = set()
        for q in range(tgt, body_end, 4):
            x = elf.word(q)
            if x is None:
                continue
            op, rs, rt, rd, fn = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31, x & 63
            if op == 0x09 and rs == rt:
                stepped.add(rt)
            elif op == 0 and fn in (0x21, 0x23, 0x25) and rd in (rs, rt) and rd != 0:
                stepped.add(rd)
        for q in range(tgt, body_end, 4):
            x = elf.word(q)
            if x is None:
                break
            if is_call(x):
                calls = True
                break
            if (x >> 26) in STORES:
                stores += 1
            if (x >> 26) in LOADS:
                base = (x >> 21) & 31
                if base == 0 or base in stepped:
                    continue
                b = base_value(elf, q, base, max(start, tgt - 4 * runup) if runup else start)
                if b is None:
                    continue
                kind, value = b
                # A field read through a pointer kept in a global polls that object: report the global.
                addr = (value + simm(x)) & 0xFFFFFFFF if kind == "addr" else value
                sec = elf.section_of_global(addr)
                if sec:
                    globals_.append((addr - LOAD_BASE, sec if kind == "addr" else f"*{sec}", q))
        if globals_ and not calls:
            # A wait loop reads its flag and stores nothing; loops that store copy or fill memory.
            kind = "spin" if stores == 0 else "loop-with-stores"
            yield tgt, pc, (body_end - tgt) // 4, globals_, kind


def load_ledger(results_dir):
    best = {}
    for path in sorted(Path(results_dir).glob("*.jsonl"), key=lambda p: p.stat().st_mtime):
        for line in path.read_text(errors="replace").splitlines():
            try:
                rec = json.loads(line)
            except ValueError:
                continue
            if "addr" not in rec:
                continue
            flags = list(rec.get("verdict_flags") or [])
            for key in ("original_proven_loop", "original_no_return"):
                if rec.get(key):
                    flags.append(key)
            best[int(rec["addr"], 16)] = (rec.get("status", ""), ",".join(sorted(set(flags))))
    return best


def rewrite_lines(path, addrs, cache={}):
    """Lines of the rewrite file naming the data symbol that covers each address (nearest lower symbol
    address within 0x1000), with 'loop' marked when the line or the 6 lines before it hold a loop."""
    if path not in cache:
        try:
            lines = (ROOT / path).read_text(errors="replace").splitlines()
        except OSError:
            lines = []
        syms = {}
        for i, text in enumerate(lines, 1):
            for m in SYM_RE.finditer(text):
                syms.setdefault(int(m.group(2), 16), []).append((i, m.group(1)))
        cache[path] = (lines, syms, sorted(syms))
    lines, syms, keys = cache[path]
    out = []
    for addr in addrs:
        i = bisect.bisect_right(keys, addr) - 1
        if i < 0 or addr - keys[i] >= 0x1000:
            continue
        for lno, name in syms[keys[i]][:4]:
            window = " ".join(lines[max(0, lno - 7): lno])
            loop = bool(re.search(r"\b(while|for|do)\b|goto\s+\w+", window))
            out.append(f"{lno}{'(loop)' if loop else ''}:{name}+0x{addr - keys[i]:x}")
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--elf", default=str(ROOT / "build/EBOOT.dec.BIN"))
    ap.add_argument("--image", default=str(ROOT / "work/g2/missing/eboot_image.bin"),
                    help="gt_native --dump-image output (written with --gt-native when missing)")
    ap.add_argument("--gt-native", default=str(ROOT / "build/native-g2/gt_native"))
    ap.add_argument("--ghidra", default=str(ROOT / "decomp/functions.jsonl"))
    ap.add_argument("--manifest", default=str(ROOT / "config/link_manifest.tsv"))
    ap.add_argument("--results", default=str(ROOT / "work/diff/results"))
    ap.add_argument("--max-body", type=int, default=48, help="instructions in the loop body")
    ap.add_argument("--runup", type=int, default=0,
                    help="instructions before the loop searched for the base register (0: back to the function start)")
    ap.add_argument("--out", default=str(ROOT / "work/g2/spin_loops.tsv"))
    args = ap.parse_args()
    image = Path(args.image)
    if not image.exists():
        image.parent.mkdir(parents=True, exist_ok=True)
        subprocess.check_call([args.gt_native, "--elf", args.elf, "--log", str(image.parent / "dump.log"),
                               "--ms0", str(image.parent / "ms0"), "--dump-image", str(image)])
    elf = Elf(args.elf, image)
    fns = [json.loads(l) for l in Path(args.ghidra).read_text().splitlines()]
    canon = {}
    for line in Path(args.manifest).read_text().splitlines():
        if line.startswith("0x"):
            a, src, *_ = line.split("\t")
            canon[int(a, 16)] = src
    ledger = load_ledger(args.results)
    rows = []
    for fn in fns:
        start = int(fn["addr"], 16)
        for tgt, pc, size, globals_, kind in loops_in(elf, start, start + fn["size"], args.max_body, args.runup):
            src = canon.get(start, "")
            addrs = sorted({a for a, _s, _q in globals_})
            status, flags = ledger.get(start, ("", ""))
            rows.append((kind, start, fn["name"], tgt, pc, size, addrs, sorted({s for _a, s, _q in globals_}), src,
                         rewrite_lines(src, addrs) if src else [], status, flags))
    # Functions the r9 ledger flags as looping forever on the original (no event can arrive in the
    # harness) without a static candidate: listed so they are reviewed too.
    names = {int(fn["addr"], 16): fn["name"] for fn in fns}
    found = {r[1] for r in rows}
    for addr, (status, flags) in sorted(ledger.items()):
        if ("loop" in flags or "no_return" in flags) and addr not in found:
            rows.append(("r9-ledger-only", addr, names.get(addr, ""), 0, 0, 0, [], [], canon.get(addr, ""), [],
                         status, flags))
    order = {"spin": 0, "r9-ledger-only": 1, "loop-with-stores": 2}
    rows.sort(key=lambda r: (order[r[0]], r[1], r[3]))
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    with open(out, "w") as f:
        f.write("kind\tfunction\tghidra name\tloop head\tback-edge\tbody insns\tglobals loaded\tsections\t"
                "rewrite file\trewrite lines (symbol+offset)\tr9 status\tr9 flags\n")
        for kind, start, name, tgt, pc, size, addrs, secs, src, lines, status, flags in rows:
            f.write(f"{kind}\t0x{start:08x}\t{name}\t0x{tgt:08x}\t0x{pc:08x}\t{size}\t{' '.join(f'0x{a:08x}' for a in addrs)}\t"
                    f"{','.join(secs)}\t{src}\t{' '.join(lines)}\t{status}\t{flags}\n")
    summary = {
        "rows": len(rows),
        "by_kind": dict(Counter(r[0] for r in rows).most_common()),
        "functions": len({r[1] for r in rows}),
        "without_rewrite": sum(1 for r in rows if not r[8]),
        "mapped_to_lines": sum(1 for r in rows if r[9]),
        "mapped_to_loop_lines": sum(1 for r in rows if any("(loop)" in x for x in r[9])),
        "with_r9_loop_flags": sum(1 for r in rows if "loop" in r[11] or "no_return" in r[11]),
        "spin_by_r9_status": dict(Counter(r[10] or "none" for r in rows if r[0] == "spin").most_common()),
        "out": str(out),
    }
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    main()
