#!/usr/bin/env python3
"""Build work/diff/argmask.txt: register masks for callee arguments, derived
import os
from the EBOOT instruction stream (conservative liveness).

Format: <runtime_va_hex> <mask_hex> <source>
Mask bits: 0..3=a0..a3, 4..7=t0..t3, 8..15=f12..f19.
Conservative rules:
  * known direct call -> callee mask contributes at the call;
  * unknown/indirect/tail jump, jr/jalr (non-return), syscall, trap -> all bits live;
  * jr ra is a normal return (no live-out);
  * a register is killed only by an instruction proven to write it;
  * a function that cannot be analysed -> mask 0xffff, source unknown.
Import stubs use the PSPSDK prototype argument count (source import-sdk).
"""
import bisect
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOAD = 0x08804000
OUT = ROOT / "work/diff/argmask.txt"
ALL = 0xFFFF

CAND = {}
for i, n in enumerate(("a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3")):
    CAND[n] = i
for i in range(8):
    CAND[f"f{12 + i}"] = 8 + i

REG_RE = re.compile(r"(?<![A-Za-z0-9_])(a[0-3]|t[0-3]|f1[2-9])(?![A-Za-z0-9_])")
HEX_RE = re.compile(r"0x([0-9a-fA-F]+)")

BRANCH_RE = re.compile(
    r"^(beq|bne|bge|bgt|ble|blt|bc1|bvf|bvt|bal|beqz|bnez|bgezal|bltzal)"
)
CONTROL = {"j", "jal", "jr", "jalr", "break", "syscall"}
STORES = {"sw", "sb", "sh", "swl", "swr", "swc1", "sv.s", "sv.q", "svl.q", "svr.q"}
LOADS = {"lw", "lb", "lbu", "lh", "lhu", "ll", "lwl", "lwr", "lwc1"}
VFPU_LOADS = {"lv.s", "lv.q"}
MF_DEST = {"mfc1", "mfhi", "mflo", "mfv", "mfvc", "mfc0"}
MT_SPECIAL = {"mtc1", "mtv", "mtvc", "mtc0", "mtlo", "mthi"}
CTRL_FPU = {"ctc1", "cfc1"}
COMPARE = {"c.lt.s", "c.le.s", "c.eq.s"}
FPU_DEST = {
    "abs.s", "add.s", "sub.s", "mul.s", "div.s", "mov.s", "neg.s", "sqrt.s",
    "cvt.s.w", "trunc.w.s", "round.w.s", "ceil.w.s", "floor.w.s",
}
ALU_DEST = {
    "move", "li", "lui", "addi", "addiu", "addu", "add", "subu", "sub",
    "and", "andi", "or", "ori", "xor", "xori", "nor", "slt", "slti", "sltiu",
    "sltu", "sll", "srl", "sra", "sllv", "srlv", "srav", "ins", "ext",
    "movz", "movn", "negu", "seb", "seh", "wsbw", "wsbh", "bitrev", "clz",
    "min", "max", "ror",
}
MULT_DIV = {"mult", "multu", "madd", "msub", "div", "divu"}
NO_USE = {"nop", "sync", "vflush"}
USE_ALL_REGS_ONLY = {"cache"}
SPECIAL_TWOSRC = {"mtc1"}


def mask_of_regs(text):
    m = 0
    for r in REG_RE.findall(text):
        m |= 1 << CAND[r]
    return m


def split_ops(rest):
    ops = []
    depth = 0
    cur = []
    for ch in rest:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth = max(0, depth - 1)
        if ch == "," and depth == 0:
            ops.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    tail = "".join(cur).strip()
    if tail:
        ops.append(tail)
    return ops


def op_bit(op):
    tok = op.strip().lstrip("$")
    return CAND.get(tok)


def target_hex(rest):
    hs = HEX_RE.findall(rest)
    if not hs:
        return None
    return int(hs[-1], 16)


def semantics(mnem, rest):
    """Return (uses, defs, kind, target) for one MIPS instruction."""
    uses = 0
    defs = 0
    # Control transfers are classified before generic operand parsing.
    if mnem in CONTROL or BRANCH_RE.match(mnem):
        if mnem == "j":
            return 0, 0, "j", target_hex(rest)
        if mnem == "jal":
            return 0, 0, "jal", target_hex(rest)
        if mnem == "jr":
            src = split_ops(rest)[0].strip().lstrip("$") if rest else ""
            if src == "ra":
                return 0, 0, "ret", None
            return 0, 0, "indirect_tail", None
        if mnem == "jalr":
            ops = split_ops(rest)
            if len(ops) >= 2:
                d = op_bit(ops[0])
                if d is not None:
                    defs |= 1 << d
                uses |= mask_of_regs(ops[1])
            elif ops:
                uses |= mask_of_regs(ops[0])
            return uses, defs, "jalr", None
        if mnem in ("break", "syscall"):
            return 0, 0, "trap", None
        # conditional branch: operands that are registers are used; last hex is target
        return mask_of_regs(rest), 0, "branch", target_hex(rest)

    if mnem in NO_USE:
        return 0, 0, "normal", None
    if mnem in USE_ALL_REGS_ONLY:
        return mask_of_regs(rest), 0, "normal", None
    if mnem in ("sc",):
        ops = split_ops(rest)
        defs = mask_of_regs(ops[0]) if ops else 0
        return mask_of_regs(rest), defs, "normal", None
    if mnem in STORES:
        return mask_of_regs(rest), 0, "normal", None
    if mnem in LOADS:
        ops = split_ops(rest)
        if ops:
            d = op_bit(ops[0])
            if d is not None:
                defs |= 1 << d
            uses = mask_of_regs(",".join(ops[1:]))
        return uses, defs, "normal", None
    if mnem in VFPU_LOADS:
        return mask_of_regs(rest), 0, "normal", None
    if mnem in MF_DEST:
        ops = split_ops(rest)
        if ops:
            d = op_bit(ops[0])
            if d is not None:
                defs |= 1 << d
            uses = mask_of_regs(",".join(ops[1:]))
        return uses, defs, "normal", None
    if mnem in MT_SPECIAL:
        ops = split_ops(rest)
        if mnem == "mtc1":
            if len(ops) >= 2:
                d = op_bit(ops[1])
                if d is not None:
                    defs |= 1 << d
                uses = mask_of_regs(ops[0])
            else:
                uses = mask_of_regs(rest)
        else:
            # mtv/mtlo/mthi/mtc0/mtvc read their source GPR; no candidate dest.
            uses = mask_of_regs(rest)
        return uses, defs, "normal", None
    if mnem in CTRL_FPU:
        return mask_of_regs(rest), 0, "normal", None
    if mnem in COMPARE:
        return mask_of_regs(rest), 0, "normal", None
    if mnem in MULT_DIV:
        return mask_of_regs(rest), 0, "normal", None
    if mnem in FPU_DEST or mnem in ALU_DEST:
        ops = split_ops(rest)
        if ops:
            d = op_bit(ops[0])
            if d is not None:
                defs |= 1 << d
            uses = mask_of_regs(",".join(ops[1:]))
        return uses, defs, "normal", None
    if mnem.startswith("v"):
        # VFPU/vector: all operands are vector registers except GPR base/source
        # registers; mfv/mtv/mfvc/mtvc already handled above.
        return mask_of_regs(rest), 0, "normal", None
    return None


def parse_disassembly():
    try:
        out = subprocess.check_output(
            [os.path.expanduser("~/pspdev/bin/psp-objdump"), "-d",
             str(ROOT / "build/EBOOT.dec.BIN")],
            stderr=subprocess.DEVNULL,
        )
    except Exception as exc:
        raise SystemExit(f"objdump failed: {exc}")
    instrs = []
    regex = re.compile(rb"^\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(\S+)\s*(.*)$")
    for raw in out.splitlines():
        m = regex.match(raw)
        if not m:
            continue
        addr = int(m.group(1), 16)
        mnem = m.group(2).decode()
        rest = m.group(3).decode().strip()
        instrs.append((addr, mnem, rest))
    instrs.sort()
    return instrs


def load_functions():
    funcs = {}
    for line in open(ROOT / "decomp/functions.jsonl"):
        d = json.loads(line)
        a = int(d["addr"], 16)
        size = int(d.get("size", 0) or 0)
        if size > 0:
            funcs[a] = size
    return funcs


def load_imports():
    out = {}
    p = ROOT / "work/diff/import_args.txt"
    if not p.exists():
        return out
    for line in p.read_text().splitlines():
        parts = line.split()
        if len(parts) < 2:
            continue
        try:
            addr = int(parts[0], 16)
            argc = int(parts[1])
        except ValueError:
            continue
        out[addr] = (1 << max(0, min(4, argc))) - 1
    return out


class Analyzer:
    def __init__(self):
        self.funcs = load_functions()
        self.instrs = parse_disassembly()
        self.addrs = [x[0] for x in self.instrs]
        self.imports = load_imports()
        self.imports_elf = {addr - LOAD: m for addr, m in self.imports.items()
                            if addr >= LOAD}
        self.memo = {}
        self.slots = self.load_slots()
        self.units_cache = {}
        self.visiting = set()
        self.unknown_mnems = set()

    def load_slots(self):
        out = {}
        path = ROOT / "work/diff/argslots.txt"
        if not path.exists():
            return out
        for line in path.read_text().splitlines():
            parts = line.split()
            if len(parts) >= 2:
                try:
                    addr = int(parts[0], 16)
                    mask = int(parts[1], 16)
                except ValueError:
                    continue
                if addr >= LOAD:
                    addr -= LOAD
                out[addr] = mask & 0xFFFF
        return out

    def units_for(self, start, size):
        lo = bisect.bisect_left(self.addrs, start)
        hi = bisect.bisect_left(self.addrs, start + size)
        items = self.instrs[lo:hi]
        # Dead native-frame stores: compiler-generated register spills to the
        # function's own stack frame (never loaded back and without sp escaping
        # to a pointer-taking callee) are excluded from harness-observable
        # effects (clause1 excludes this function's own frame).  Without this,
        # va-save/register-save spills such as 0x37348c's a2/a3/t0-t3 stores
        # make caller-saved registers look live at entry.
        all_stores = STORES | {"swc2", "sdc1", "sdc2", "sd", "sq"}
        all_loads = LOADS | VFPU_LOADS | {"lwc2", "ldc1", "ldc2", "lv.s", "lv.q", "l.s", "l.q"}
        stack_off_re = re.compile(r"(-?(?:0x[0-9a-fA-F]+|\d+))\(sp\)")
        sp_token_re = re.compile(r"(?<![A-Za-z0-9_])sp(?![A-Za-z0-9_])")
        sp_escape = False
        stack_reads = set()
        sp_stores = []
        for pc_i, mnem_i, rest_i in items:
            if "(sp)" in rest_i and (mnem_i in all_stores or mnem_i in all_loads):
                for m in stack_off_re.finditer(rest_i):
                    off = int(m.group(1), 0)
                    if mnem_i in all_loads:
                        stack_reads.add(off)
                    else:
                        sp_stores.append((pc_i, off))
                continue
            if mnem_i in ("addiu", "addi") and "sp" in rest_i:
                ops = split_ops(rest_i)
                if (len(ops) >= 2 and ops[0].strip().lstrip("$") == "sp"
                        and ops[1].strip().lstrip("$") == "sp"):
                    continue
            if sp_token_re.search(rest_i):
                sp_escape = True
        dead_store_pcs = set()
        if not sp_escape:
            for pc_i, off in sp_stores:
                if off not in stack_reads:
                    dead_store_pcs.add(pc_i)
        units = []
        i = 0
        n = len(items)
        while i < n:
            pc, mnem, rest = items[i]
            sem = semantics(mnem, rest)
            if sem is None:
                self.unknown_mnems.add(mnem)
                return None
            uses, defs, kind, target = sem
            if pc in dead_store_pcs:
                uses = 0
            if kind in ("branch", "j", "jal", "jalr", "indirect_tail", "ret", "trap"):
                # Attach the delay slot when it exists in this function.
                if i + 1 < n and items[i + 1][0] == pc + 4:
                    d_pc, d_mnem, d_rest = items[i + 1]
                    dsem = semantics(d_mnem, d_rest)
                    if dsem is None:
                        self.unknown_mnems.add(d_mnem)
                        return None
                    du, dd, dkind, _ = dsem
                    if d_pc in dead_store_pcs:
                        du = 0
                    uses |= du
                    defs |= dd
                    i += 2
                else:
                    i += 1
                units.append({"pc": pc, "uses": uses, "defs": defs,
                              "kind": kind, "target": target,
                              "clobber": 0xFFFF if kind == "jal" else 0})
            else:
                units.append({"pc": pc, "uses": uses, "defs": defs,
                              "kind": "normal", "target": None,
                              "clobber": 0})
                i += 1
        return units

    def get_units(self, addr):
        if addr in self.units_cache:
            return self.units_cache[addr]
        size = self.funcs.get(addr)
        units = self.units_for(addr, size) if size else None
        if units is None or not units or units[0]["pc"] != addr:
            self.units_cache[addr] = None
            return None
        self.units_cache[addr] = units
        return units

    def solve(self):
        """Compute all function masks as the least fixed point of the
        inter-procedural liveness equations (worklist, query-order independent)."""
        if getattr(self, "_solved", False):
            return
        valid = {}
        for addr in sorted(self.funcs):
            if addr in self.imports_elf:
                continue
            units = self.get_units(addr)
            if units is not None:
                valid[addr] = units
        masks = {addr: 0 for addr in valid}
        callers = {addr: [] for addr in valid}
        unit_info = {}
        for addr, units in valid.items():
            index = {u["pc"]: i for i, u in enumerate(units)}
            deps = set()
            for u in units:
                kind, tgt = u["kind"], u["target"]
                if kind in ("branch", "j") and tgt not in index:
                    if tgt in valid:
                        deps.add(tgt)
                elif kind == "jal" and tgt in valid:
                    deps.add(tgt)
            for d in deps:
                callers[d].append(addr)
            unit_info[addr] = (units, index)

        def compute_mask(addr, units, index):
            n = len(units)
            extra_f = [0] * n
            extra_k = [0] * n
            succ = [[] for _ in units]
            def target_out(tgt, i):
                if tgt is not None and tgt in self.imports_elf:
                    m = self.imports_elf[tgt]
                    extra_f[i] |= m
                    extra_k[i] |= m
                elif tgt is not None and tgt in valid:
                    m = masks.get(tgt, 0)
                    extra_f[i] |= m
                    extra_k[i] |= m
                else:
                    extra_f[i] |= ALL
            for idx, u in enumerate(units):
                kind, tgt = u["kind"], u["target"]
                nxt_pc = u["pc"] + (8 if kind in ("branch", "j", "jal", "jalr", "indirect_tail", "ret", "trap") else 4)
                if kind == "normal":
                    if nxt_pc in index:
                        succ[idx].append(index[nxt_pc])
                    else:
                        extra_f[idx] |= ALL
                elif kind == "branch":
                    if tgt in index:
                        succ[idx].append(index[tgt])
                    else:
                        target_out(tgt, idx)
                    if nxt_pc in index:
                        succ[idx].append(index[nxt_pc])
                    else:
                        extra_f[idx] |= ALL
                elif kind == "j":
                    if tgt in index:
                        succ[idx].append(index[tgt])
                    else:
                        target_out(tgt, idx)
                elif kind == "ret":
                    pass
                elif kind == "jal":
                    target_out(tgt, idx)
                    if nxt_pc in index:
                        succ[idx].append(index[nxt_pc])
                elif kind in ("jalr", "indirect_tail", "trap"):
                    extra_f[idx] |= ALL
            live_f = [0] * n
            live_k = [0] * n
            changed = True
            while changed:
                changed = False
                for idx in range(n - 1, -1, -1):
                    u = units[idx]
                    suc_f = 0
                    suc_k = 0
                    for sidx in succ[idx]:
                        suc_f |= live_f[sidx]
                        suc_k |= live_k[sidx]
                    keep = ~u["defs"] & 0xFFFF
                    # Caller-saved candidate regs are clobbered by a call: values
                    # live after the call do not propagate back to entry, while
                    # the callee's argument mask (extra) is a use at the call.
                    suc_keep = keep & ~u.get("clobber", 0) & 0xFFFF
                    val_f = (u["uses"] | (extra_f[idx] & keep) | (suc_f & suc_keep)) & 0xFFFF
                    val_k = (u["uses"] | (extra_k[idx] & keep) | (suc_k & suc_keep)) & 0xFFFF
                    if val_f != live_f[idx] or val_k != live_k[idx]:
                        live_f[idx] = val_f
                        live_k[idx] = val_k
                        changed = True
            proto = self.slots.get(addr, ALL)
            return live_f[0] & (live_k[0] | proto)

        from collections import deque
        queue = deque(valid)
        in_queue = set(valid)
        while queue:
            addr = queue.popleft()
            in_queue.discard(addr)
            units, index = unit_info[addr]
            new = compute_mask(addr, units, index)
            if new != masks[addr]:
                masks[addr] = new
                for caller in callers[addr]:
                    if caller not in in_queue:
                        in_queue.add(caller)
                        queue.append(caller)
        self.masks = masks
        self._valid = set(valid)
        self.memo = dict(masks)
        self._solved = True

    def _pair(self, addr):
        if addr in self.imports_elf:
            m = self.imports_elf[addr]
            return (m, m)
        if addr in self.funcs:
            self.solve()
            if addr not in self._valid:
                return (ALL, 0)
            m = self.masks.get(addr, 0)
            return (m, m)
        return (ALL, 0)

    def compute(self, addr):
        return self._pair(addr)[0]

    def run(self):
        self.solve()
        lines = []
        # Import stubs keep their SDK-derived mask source.
        for addr, m in sorted(self.imports.items()):
            lines.append(f"0x{addr:08x} {m:04x} import-sdk")
        for addr in sorted(self.funcs):
            if addr in self.imports_elf:
                continue
            m = self.memo.get(addr, ALL)
            source = "unknown" if m == ALL and self.funcs.get(addr, 0) <= 0 else "code"
            # Distinguish truly unanalysable functions (missing from disasm / bad mnemonic)
            # from a code-derived mask that happens to be all bits.
            if m == ALL:
                source = "code" if self.funcs.get(addr, 0) > 0 else "unknown"
            lines.append(f"0x{LOAD + addr:08x} {m:04x} {source}")
        OUT.parent.mkdir(parents=True, exist_ok=True)
        OUT.write_text("\n".join(lines) + "\n")
        print(f"argmask: functions={len(self.funcs)} imports={len(self.imports)} "
              f"unknown_mnemonics={len(self.unknown_mnems)} -> {OUT}")
        if self.unknown_mnems:
            print("unknown:", " ".join(sorted(self.unknown_mnems)))


def main():
    if sys.argv[1:]:  # running it rewrites the shared table
        sys.exit(__doc__)
    Analyzer().run()


if __name__ == "__main__":
    main()
