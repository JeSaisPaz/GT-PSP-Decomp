#!/usr/bin/env python3
"""Build work/diff/retmask.txt: return-register live masks per function.

Bits: 0=v0, 1=v1, 2=f0. A bit is set when some caller reads that register after
the call before overwriting it (or through tail calls / wrappers). Unknown or
indirect callers mark all bits live. v0 is therefore compared only when live or
when callers are unknown; v1/f0 are compared only when live.
"""
import bisect
import json
import re
import sys
from collections import defaultdict, deque
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from build_argmask import parse_disassembly, load_functions, LOAD  # noqa: E402

ROOT = HERE.parents[1]
OUT = ROOT / "work/diff/retmask.txt"
ALL = 0x7

CAND = {"v0": 0, "v1": 1, "f0": 2}
RE_REG = re.compile(r"(?<![A-Za-z0-9_])\$?(v0|v1|f0)(?![A-Za-z0-9_])")
HEX_RE = re.compile(r"0x([0-9a-fA-F]+)")
BRANCH_RE = re.compile(r"^(beq|bne|bge|bgt|ble|blt|bc1|bvf|bvt|bal|beqz|bnez|bgezal|bltzal)")
CONTROL = {"j", "jal", "jr", "jalr", "break", "syscall"}
STORES = {"sw", "sb", "sh", "swl", "swr", "swc1", "sv.s", "sv.q", "svl.q", "svr.q"}
LOADS = {"lw", "lb", "lbu", "lh", "lhu", "ll", "lwl", "lwr", "lwc1"}
VFPU_LOADS = {"lv.s", "lv.q"}
MF_DEST = {"mfc1", "mfhi", "mflo", "mfv", "mfvc", "mfc0"}
MT_SPECIAL = {"mtc1", "mtv", "mtvc", "mtc0", "mtlo", "mthi"}
CTRL_FPU = {"ctc1", "cfc1"}
COMPARE = {"c.lt.s", "c.le.s", "c.eq.s"}
FPU_DEST = {"abs.s", "add.s", "sub.s", "mul.s", "div.s", "mov.s", "neg.s",
            "sqrt.s", "cvt.s.w", "trunc.w.s", "round.w.s", "ceil.w.s", "floor.w.s"}
ALU_DEST = {"move", "li", "lui", "addi", "addiu", "addu", "add", "subu", "sub",
            "and", "andi", "or", "ori", "xor", "xori", "nor", "slt", "slti",
            "sltiu", "sltu", "sll", "srl", "sra", "sllv", "srlv", "srav",
            "ins", "ext", "movz", "movn", "negu", "seb", "seh", "wsbw",
            "wsbh", "bitrev", "clz", "min", "max", "ror"}
MULT_DIV = {"mult", "multu", "madd", "msub", "div", "divu"}
NO_USE = {"nop", "sync", "vflush"}
USE_ALL_REGS = {"cache"}


def mask_regs(s):
    m = 0
    for r in RE_REG.findall(s):
        m |= 1 << CAND[r]
    return m


def split_ops(rest):
    ops, cur, depth = [], [], 0
    for ch in rest:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            ops.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    t = "".join(cur).strip()
    if t:
        ops.append(t)
    return ops


def op_bit(op):
    tok = op.strip().lstrip("$")
    return CAND.get(tok)


def target_hex(rest):
    hs = HEX_RE.findall(rest)
    return int(hs[-1], 16) if hs else None


def sem(mnem, rest):
    """Return (uses, defs, kind, target)."""
    if mnem in CONTROL or BRANCH_RE.match(mnem):
        if mnem == "j":
            return 0, 0, "j", target_hex(rest)
        if mnem == "jal":
            return 0, 0, "jal", target_hex(rest)
        if mnem == "jr":
            ops = split_ops(rest)
            src = ops[0].strip().lstrip("$") if ops else ""
            if src == "ra":
                return 0, 0, "ret", None
            return mask_regs(rest), 0, "indirect_tail", None
        if mnem == "jalr":
            return mask_regs(rest), ALL, "jalr", None
        if mnem in ("break", "syscall"):
            return 0, 0, "trap", None
        return mask_regs(rest), 0, "branch", target_hex(rest)
    if mnem in NO_USE:
        return 0, 0, "normal", None
    if mnem in USE_ALL_REGS:
        return mask_regs(rest), 0, "normal", None
    if mnem in ("sc",):
        ops = split_ops(rest)
        return mask_regs(rest), (mask_regs(ops[0]) if ops else 0), "normal", None
    if mnem in STORES:
        return mask_regs(rest), 0, "normal", None
    if mnem in LOADS:
        ops = split_ops(rest)
        d = op_bit(ops[0]) if ops else None
        defs = (1 << d) if d is not None else 0
        uses = mask_regs(",".join(ops[1:])) if ops else 0
        return uses, defs, "normal", None
    if mnem in VFPU_LOADS:
        return mask_regs(rest), 0, "normal", None
    if mnem in MF_DEST:
        ops = split_ops(rest)
        d = op_bit(ops[0]) if ops else None
        defs = (1 << d) if d is not None else 0
        uses = mask_regs(",".join(ops[1:])) if ops else 0
        return uses, defs, "normal", None
    if mnem in MT_SPECIAL:
        ops = split_ops(rest)
        if mnem == "mtc1" and len(ops) >= 2:
            d = op_bit(ops[1])
            defs = (1 << d) if d is not None else 0
            uses = mask_regs(ops[0])
            return uses, defs, "normal", None
        return mask_regs(rest), 0, "normal", None
    if mnem in CTRL_FPU:
        return mask_regs(rest), 0, "normal", None
    if mnem in COMPARE:
        return mask_regs(rest), 0, "normal", None
    if mnem in MULT_DIV:
        return mask_regs(rest), 0, "normal", None
    if mnem in FPU_DEST or mnem in ALU_DEST:
        ops = split_ops(rest)
        d = op_bit(ops[0]) if ops else None
        defs = (1 << d) if d is not None else 0
        uses = mask_regs(",".join(ops[1:])) if ops else 0
        return uses, defs, "normal", None
    if mnem.startswith("v"):
        return mask_regs(rest), 0, "normal", None
    return None


def load_callers_count():
    out = {}
    for line in open(ROOT / "decomp/functions.jsonl"):
        d = json.loads(line)
        out[int(d["addr"], 16)] = int(d.get("callers_count", 0) or 0)
    return out


def address_taken(functions):
    # Any literal function address in the image is potentially an indirect caller.
    p = ROOT / "build/EBOOT.dec.BIN"
    data = p.read_bytes()
    import struct
    phoff = struct.unpack_from("<I", data, 0x1C)[0]
    phentsize = struct.unpack_from("<H", data, 0x2A)[0]
    phnum = struct.unpack_from("<H", data, 0x2C)[0]
    want = set(functions)
    want_rt = {LOAD + a for a in functions}
    taken = set()
    for i in range(phnum):
        ph = struct.unpack_from("<IIIIIIII", data, phoff + i * phentsize)
        if ph[0] != 1 or ph[4] <= 0:
            continue
        seg = data[ph[1]:ph[1] + ph[4]]
        for off in range(0, len(seg) - 3, 4):
            v = struct.unpack_from("<I", seg, off)[0]
            if v in want:
                taken.add(v)
            elif v in want_rt:
                taken.add(v - LOAD)
    return taken


def load_all_functions():
    import csv
    funcs = load_functions()
    p = ROOT / "work/recomp/logs/baseline_report_functions_auto.csv"
    if p.exists():
        for row in csv.DictReader(p.open()):
            try:
                runtime = int(row["address"], 16)
                instrs = int(row["instructions"])
            except (KeyError, ValueError):
                continue
            elf = runtime - LOAD
            if elf > 0 and instrs > 0 and elf not in funcs:
                funcs[elf] = instrs * 4
    return funcs


class RetAnalyzer:
    def __init__(self):
        self.funcs = load_all_functions()
        self.instrs = parse_disassembly()
        self.addrs = [x[0] for x in self.instrs]
        self.callers_count = load_callers_count()
        self.taken = address_taken(self.funcs)
        self.sym_cache = {}

    def units_for(self, start, size):
        lo = bisect.bisect_left(self.addrs, start)
        hi = bisect.bisect_left(self.addrs, start + size)
        items = self.instrs[lo:hi]
        units = []
        i = 0
        while i < len(items):
            pc, mnem, rest = items[i]
            s = sem(mnem, rest)
            if s is None:
                return None
            uses, defs, kind, target = s
            if kind in ("branch", "j", "jal", "jalr", "indirect_tail", "ret", "trap"):
                if i + 1 < len(items) and items[i + 1][0] == pc + 4:
                    _, dm, dr = items[i + 1]
                    ds = sem(dm, dr)
                    if ds is None:
                        return None
                    du, dd, _, _ = ds
                    uses |= du
                    defs |= dd
                    nxt = pc + 8
                    i += 2
                else:
                    nxt = pc + 4
                    i += 1
                if kind in ("jal", "jalr"):
                    defs |= ALL  # call clobbers return registers
                units.append({"pc": pc, "uses": uses, "defs": defs,
                              "kind": kind, "target": target, "next": nxt})
            else:
                units.append({"pc": pc, "uses": uses, "defs": defs,
                              "kind": "normal", "target": None, "next": pc + 4})
                i += 1
        return units

    def analyze(self, addr, size):
        if addr in self.sym_cache:
            return self.sym_cache[addr]
        units = self.units_for(addr, size)
        if not units or units[0]["pc"] != addr:
            self.sym_cache[addr] = None
            return None
        index = {u["pc"]: i for i, u in enumerate(units)}
        n = len(units)
        succ = [[] for _ in range(n)]
        extra_b = [0] * n
        extra_p = [0] * n
        call_edges = []  # (target, unit_index_next)
        tail_edges = []
        for idx, u in enumerate(units):
            kind = u["kind"]
            tgt = u["target"]
            nxt = u["next"]
            if kind == "normal":
                if nxt in index:
                    succ[idx].append(index[nxt])
                else:
                    extra_p[idx] = ALL
            elif kind == "branch":
                if tgt in index:
                    succ[idx].append(index[tgt])
                else:
                    extra_p[idx] = ALL
                if nxt in index:
                    succ[idx].append(index[nxt])
                else:
                    extra_p[idx] = ALL
            elif kind == "j":
                if tgt in index:
                    succ[idx].append(index[tgt])
                else:
                    extra_p[idx] = ALL
                    tail_edges.append((tgt, idx))
            elif kind in ("ret", "indirect_tail", "trap"):
                extra_p[idx] = ALL
                if kind == "indirect_tail":
                    pass
            elif kind == "jal":
                call_edges.append((tgt, idx, nxt))
            elif kind == "jalr":
                pass
        lb = [0] * n
        lp = [0] * n
        changed = True
        while changed:
            changed = False
            for idx in range(n - 1, -1, -1):
                u = units[idx]
                b = extra_b[idx]
                p = extra_p[idx]
                for si in succ[idx]:
                    b |= lb[si]
                    p |= lp[si]
                nb = u["uses"] | (b & ~u["defs"] & ALL)
                np = (p & ~u["defs"]) & ALL
                if nb != lb[idx] or np != lp[idx]:
                    lb[idx] = nb
                    lp[idx] = np
                    changed = True
        # Symbolic liveness at the instruction after a call (contribution to callee).
        edges = []
        for tgt, idx, nxt in call_edges:
            if nxt in index and isinstance(tgt, int):
                ni = index[nxt]
                edges.append((tgt, lb[ni], lp[ni]))
        tail_list = []
        for tgt, idx in tail_edges:
            if isinstance(tgt, int):
                tail_list.append(tgt)
        res = {"edges": edges, "tails": tail_list,
               "direct_targets": set()}
        for tgt, _, _ in edges:
            res["direct_targets"].add(tgt)
        for tgt in tail_list:
            res["direct_targets"].add(tgt)
        self.sym_cache[addr] = res
        return res

    def run(self):
        direct_callers = defaultdict(set)
        outgoing = defaultdict(list)  # caller -> list of (target, base, pass)
        tail_targets = defaultdict(list)
        for addr, size in sorted(self.funcs.items()):
            r = self.analyze(addr, size)
            if not r:
                continue
            for tgt, base, pas in r["edges"]:
                if tgt in self.funcs:
                    outgoing[addr].append((tgt, base, pas))
                    direct_callers[tgt].add(addr)
            for tgt in r["tails"]:
                if tgt in self.funcs:
                    # Tail call: caller's own return liveness passes to target.
                    outgoing[addr].append((tgt, 0, ALL))
                    direct_callers[tgt].add(addr)
        ret_live = defaultdict(int)
        for tgt, base, _ in (e for lst in outgoing.values() for e in lst):
            ret_live[tgt] |= base
        unknown = set()
        for addr in self.funcs:
            dc = len(direct_callers.get(addr, ()))
            # Direct call sites are authoritative: decomp callers_count is often 0
            # for auto-analysed functions and address-taken vtables do not imply
            # indirect calls. A function with no direct caller site remains unknown.
            if dc == 0:
                unknown.add(addr)
                ret_live[addr] |= ALL
        work = deque(sorted(unknown))
        in_q = set(work)
        for f, m in list(ret_live.items()):
            if m and f not in in_q:
                work.append(f)
                in_q.add(f)
        while work:
            f = work.popleft()
            in_q.discard(f)
            cur = ret_live[f]
            for tgt, base, pas in outgoing.get(f, ()):
                add = base | (cur & pas)
                if add & ~ret_live[tgt]:
                    ret_live[tgt] |= add
                    if tgt not in in_q:
                        work.append(tgt)
                        in_q.add(tgt)
        lines = []
        for addr in sorted(self.funcs):
            if addr >= 0x400000 and addr < 0x500000:
                # import/PSPSDK stubs at high EBOOT VAs are not game functions;
                # keep them conservative if ever looked up.
                pass
            m = ret_live.get(addr, 0) & ALL
            src = "unknown-callers" if addr in unknown else "callers"
            lines.append(f"0x{LOAD + addr:08x} {m:x} {src}")
        OUT.parent.mkdir(parents=True, exist_ok=True)
        OUT.write_text("\n".join(lines) + "\n")
        print(f"retmask: functions={len(self.funcs)} unknown_callers={len(unknown)} -> {OUT}")


def main():
    RetAnalyzer().run()


if __name__ == "__main__":
    main()
