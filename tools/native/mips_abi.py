#!/usr/bin/env python3
"""What the EBOOT bytes say about every function's register interface.

For each function (decomp/functions.jsonl): the argument registers it reads before writing them, through
its direct callees; at every call site, where each argument register's value comes from; which return
registers it defines at `jr ra` and which ones its callers consume. tools/native/abi.py compares this
with the canonical C (gt-ptr32 facts).

Register sets are bit masks: GPR n is bit n, FPR n is bit 32+n. Indirect calls contribute nothing to
`reads` (nobody knows their callee), so `reads` is a proof, unlike work/diff/argmask.txt, which is an
upper bound.
"""
import json
import os
import pickle
import struct
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOAD = 0x08804000
INT_ARGS = [4, 5, 6, 7, 8, 9, 10, 11]
FLT_ARGS = [32 + 12 + i for i in range(8)]
ARGS = INT_ARGS + FLT_ARGS
ARG_MASK = sum(1 << r for r in ARGS)
V0, V1, F0 = 2, 3, 32
RETS = [V0, V1, F0]
# Caller-saved registers: at, v0-v1, a0-a3, t0-t7, t8-t9, ra; f0-f19.
CLOBBER = sum(1 << r for r in [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31]) | (0xFFFFF << 32)
NAMES = {**{r: n for r, n in zip(INT_ARGS, ("a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3"))},
         **{32 + i: f"f{i}" for i in range(32)}, V0: "v0", V1: "v1", 29: "sp"}


# Registers a function touches that are not parameters: {addr: (registers it really takes, why)}.
VARARGS = "varargs: the later registers are spilled for va_list, callers set only what the format uses"
TAKES = {
    0x332170: (0x70, "memcmp: `bne t3,v1` right after `move v1,t3`, true for any t3"),
    0x333640: (0x30, VARARGS), 0x2D43B8: (0xF0, VARARGS), 0x2D4464: (0x10, VARARGS),
    0x2727EC: (0x30, VARARGS), 0x33367C: (0x70, VARARGS), 0x3336B4: (0x10, VARARGS), 0x3363D0: (0x10, VARARGS),
    0x3365E8: (0x00, VARARGS), 0x3775D8: (0x30, VARARGS), 0x392B54: (0x30, VARARGS), 0x377660: (0x70, VARARGS),
    0x249AA0: (0x30, VARARGS), 0x318CC0: (0x30, VARARGS), 0x318D20: (0x30, VARARGS), 0x2DBA18: (0x30, VARARGS),
}


def decode(w):
    """(reads, writes, flow) of an Allegrex word. flow: None, 'j', 'jal', 'jr', 'jalr', 'b' (conditional,
    delay slot always runs), 'bl' (branch likely), 'trap'."""
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    fn, fd = w & 63, (w >> 6) & 31
    S, T, D = 1 << rs, 1 << rt, 1 << rd
    FT, FS, FD = 1 << (32 + rt), 1 << (32 + rd), 1 << (32 + fd)
    if op == 0:
        if fn in (0, 2, 3):
            return T, D, None
        if fn == 8:
            return S, 0, "jr"
        if fn == 9:
            return S, D, "jalr"
        if fn in (10, 11):
            return S | T | D, D, None
        if fn in (12, 13):
            return 0, 0, "trap" if fn == 13 else None
        if fn in (16, 18):
            return 0, D, None
        if fn in (17, 19):
            return S, 0, None
        if 24 <= fn <= 29 or fn in (46, 47):
            return S | T, 0, None
        if fn == 15:
            return 0, 0, None
        if fn in (22, 23):  # clz, clo
            return S, D, None
        return S | T, D, None
    if op == 1:
        if rt in (16, 17):
            return S, 1 << 31, "jal"
        return S, 0, "bl" if rt in (2, 3) else "b"
    if op == 2:
        return 0, 0, "j"
    if op == 3:
        return 0, 1 << 31, "jal"
    if op in (4, 5):
        return S | T, 0, "b"
    if op in (6, 7):
        return S, 0, "b"
    if op in (20, 21):
        return S | T, 0, "bl"
    if op in (22, 23):
        return S, 0, "bl"
    if 8 <= op <= 14:
        return S, T, None
    if op == 15:
        return 0, T, None
    if op == 34:  # lwl always precedes the lwr that completes the word: rt's old value does not survive
        return S, T, None
    if op == 38:
        return S | T, T, None
    if 32 <= op <= 37 or op == 48:
        return S, T, None
    if 40 <= op <= 46:
        return S | T, 0, None
    if op == 47:  # cache
        return S, 0, None
    if op == 56:  # sc
        return S | T, T, None
    if op == 49:
        return S, FT, None
    if op == 57:
        return S | FT, 0, None
    if op in (50, 53, 54, 58, 61, 62):  # VFPU loads and stores
        return S, 0, None
    if op == 17:
        if rs in (0, 2):
            return (FS if rs == 0 else 0), T, None
        if rs in (4, 6):
            return T, (FS if rs == 4 else 0), None
        if rs == 8:
            return 0, 0, "bl" if rt & 2 else "b"
        if fn >= 48:
            return FS | FT, 0, None
        return FS | (FT if fn < 4 else 0), FD, None
    if op == 18:  # COP2 (VFPU): mfv/mfvc rs=3, mtv/mtvc rs=7, bvf/bvt rs=8
        if rs == 3:
            return 0, T, None
        if rs == 7:
            return T, 0, None
        if rs == 8:
            return 0, 0, "bl" if rt & 2 else "b"
        return 0, 0, None
    if op == 28:
        return S | T, D, None
    if op == 31:
        if fn == 0:
            return S, T, None
        if fn == 4:
            return S | T, T, None
        return T, D, None
    return 0, 0, None  # VFPU arithmetic


class Eboot:
    def __init__(self, path=ROOT / "build/EBOOT.dec.BIN"):
        self.data = Path(path).read_bytes()
        shoff, = struct.unpack_from("<I", self.data, 32)
        shentsize, shnum = struct.unpack_from("<HH", self.data, 46)
        self.text, self.sections = [], []
        for i in range(shnum):
            s = struct.unpack_from("<10I", self.data, shoff + i * shentsize)
            if s[1] == 1 and s[2] & 2 and s[5]:
                self.sections.append((s[3], s[3] + s[5], s[4]))
            if s[2] & 4 and s[5]:
                self.text.append((s[3], s[3] + s[5], s[4]))

    def words(self, lo, hi):
        for a, b, off in self.text:
            if a <= lo < b:
                hi = min(hi, b)
                return struct.unpack_from(f"<{(hi - lo) // 4}I", self.data, off + lo - a)
        return ()


    def switch(self, start, words, i):
        """Targets of the `jr` at words[i] when it goes through a jump table of the function starting at start:
        lui+addiu table, index bounded by sltiu, lw reg, jr reg."""
        reg = (words[i] >> 21) & 31
        end = start + 4 * len(words)
        base = {}
        load = count = None
        for k in range(max(0, i - 24), i):
            w = words[k]
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, ((w & 0xFFFF) ^ 0x8000) - 0x8000
            if op == 15:
                base[rt] = (w & 0xFFFF) << 16
            elif op == 9 and rs in base:
                base[rt] = base[rs] + imm
            elif w >> 26 == 0 and w & 63 == 33 and (rs in base) != (rt in base):  # addu
                base[(w >> 11) & 31] = base[rs if rs in base else rt]
            else:
                if op == 11:
                    count = imm
                elif op == 35 and rt == reg and rs in base:
                    load = base[rs] + imm
                wr = decode(w)[1]
                base = {r: v for r, v in base.items() if not wr >> r & 1}
        if load is None or not count:
            return ()
        for lo, hi, off in self.sections:
            if lo <= load and load + 4 * count <= hi:
                table = struct.unpack_from(f"<{count}I", self.data, off + load - lo)
                return tuple(sorted(set(table))) if all(start <= t < end and not t & 3 for t in table) else ()
        return ()


def branch_target(w, pc):
    return (pc + 4 + (((w & 0xFFFF) ^ 0x8000) - 0x8000) * 4) & 0xFFFFFFFF


def build_cfg(words, start, eb):
    """Instruction-level flow in execution order. nodes[i] = (pc, reads, writes, call); succ[i] = nodes.
    A delay slot is executed after its branch's register reads and before the transfer; a call takes
    effect after its delay slot. call is ('jal', target, site pc), ('jalr', None, pc), or None.
    ends[i]: 'ret', ('tail', target), 'itail' or None."""
    n = len(words)
    end = start + 4 * n
    nodes, succ, ends = [], [], []
    index = {}

    def add(pc, r, w, call=None, e=None):
        nodes.append((pc, r, w, call))
        succ.append([])
        ends.append(e)
        return len(nodes) - 1

    pending = []
    i, prev = 0, None
    while i < n:
        pc = start + 4 * i
        r, wr, flow = decode(words[i])
        k = add(pc, r, wr & ~1 & ~(1 << 31) if flow in ("jal", "jalr") else wr & ~1)
        index[pc] = k
        if prev is not None:
            succ[prev].append(k)
        if flow is None:
            prev = k
            i += 1
            continue
        if flow == "trap":
            prev = None
            i += 1
            continue
        if i + 1 < n:
            dr, dw, dflow = decode(words[i + 1])
        else:
            dr, dw, dflow = 0, 0, None
        d = add(pc + 4, dr, dw & ~1)
        index.setdefault(pc + 4, d)  # a branch to the delay slot itself: rare, close enough
        succ[k].append(d)
        w = words[i]
        after = pc + 8
        prev = None
        if flow in ("jal", "jalr"):
            if flow == "jal":
                t = ((w & 0x3FFFFFF) << 2) if w >> 26 == 3 else branch_target(w, pc)
            else:
                t = None
            c = add(pc, 0, 0, (flow, t, pc))
            succ[d].append(c)
            if t is not None and start <= t < end and w >> 26 == 1:
                pending.append((c, t))
            prev = c if after < end else None
        elif flow == "jr":
            if (w >> 21) & 31 == 31:
                ends[d] = "ret"
            else:
                table = eb.switch(start, words, i)
                pending += [(d, t) for t in table]
                if not table:
                    ends[d] = "itail"
        elif flow == "j":
            t = (w & 0x3FFFFFF) << 2
            if start <= t < end:
                pending.append((d, t))
            else:
                ends[d] = ("tail", t)
        else:  # conditional
            t = branch_target(w, pc)
            if start <= t < end:
                pending.append((d, t))
            else:
                # a conditional branch out of the function is a conditional tail call
                e = add(pc + 4, 0, 0, None, ("tail", t))
                succ[d].append(e)
            if flow == "bl":
                nxt = add(pc + 4, 0, 0)  # not taken: the delay slot is annulled
                succ[k].append(nxt)
                prev = nxt
            else:
                always = (w >> 26) == 4 and ((w >> 21) & 31) == ((w >> 16) & 31)
                prev = None if always else d
        i += 2
    for k, t in pending:
        if t in index:
            succ[k].append(index[t])
    return nodes, succ, ends


def dead_spills(words):
    """Indexes of stores of registers into the function's own frame that nothing reads back and whose
    frame address never leaves: varargs-style register saves make registers look used."""
    stores, loads, escape = [], set(), False
    for i, w in enumerate(words):
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        off = ((w & 0xFFFF) ^ 0x8000) - 0x8000
        if rs == 29 and (40 <= op <= 46 or op in (57, 58, 61, 62)):
            stores.append((i, off))
            if rt == 29 and op < 48:
                escape = True
        elif rs == 29 and (32 <= op <= 38 or op in (49, 50, 53, 54)):
            loads.add(off)
        elif op in (8, 9) and rs == 29:
            if rt != 29:
                escape = True
        elif decode(w)[0] >> 29 & 1:
            escape = True
    return set() if escape else {i for i, off in stores if off not in loads}


def indirect(words, start):
    """({pc of a jump or call through a register: offset of the function in its vtable, None if it was not
    loaded from a table}, constants the function builds with lui+addiu)."""
    slot, consts, hi, load = {}, set(), {}, {}
    for i, w in enumerate(words):
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        imm = ((w & 0xFFFF) ^ 0x8000) - 0x8000
        r, wr, flow = decode(w)
        if flow in ("jr", "jalr") and rs != 31:
            slot[start + 4 * i] = load.get(rs)
        if op == 9 and rs in hi:
            consts.add((hi[rs] + imm) & 0xFFFFFFFF)
        base = op == 35 and rs in load
        moved = load.get(rs) if op == 0 and rt == 0 and w & 63 in (0x21, 0x25) else None
        for x in [x for x in load if wr >> x & 1]:
            del load[x]
        for x in [x for x in hi if wr >> x & 1]:
            del hi[x]
        if op == 15:
            hi[rt] = (w & 0xFFFF) << 16
        if op == 35:  # the table's address must itself be loaded: a pointer to member adds its offset to it
            load[rt] = imm if base else None
        if moved is not None:
            load[(w >> 11) & 31] = moved
    return slot, consts


class Func:
    __slots__ = ("addr", "size", "nodes", "succ", "ends", "calls", "tails", "slot", "consts")

    def __init__(self, addr, size, eb):
        words = eb.words(addr, addr + size)
        self.addr, self.size = addr, size
        dead = {addr + 4 * i for i in dead_spills(words)}
        nodes, self.succ, self.ends = build_cfg(words, addr, eb)
        self.nodes = [(pc, 0 if pc in dead and c is None else r, w, c) for pc, r, w, c in nodes]
        self.calls = [(i, n[3]) for i, n in enumerate(self.nodes) if n[3]]
        self.tails = [(i, e[1]) for i, e in enumerate(self.ends) if isinstance(e, tuple)]
        self.slot, self.consts = indirect(words, addr)


def live_in(f, reads, track):
    """Registers of `track` read on some path from the entry before being written."""
    n = len(f.nodes)
    live = [0] * n
    gen = [0] * n
    kill = [0] * n
    for i, (pc, r, w, call) in enumerate(f.nodes):
        gen[i], kill[i] = r & track, w & track
        if call:
            gen[i] = reads.get(call[1], 0) & track
            kill[i] = CLOBBER & track
        e = f.ends[i]
        if isinstance(e, tuple):
            # tail target reads happen after this node's own writes
            gen[i] |= reads.get(e[1], 0) & track & ~kill[i]
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            out = 0
            for s in f.succ[i]:
                out |= live[s]
            v = gen[i] | (out & ~kill[i])
            if v != live[i]:
                live[i] = v
                changed = True
    return live[0] if n else 0


def origins(f):
    """Forward reaching origins of the argument and return registers. Per node: {reg: frozenset}, where an
    origin is 'entry', ('w', pc) or ('c', pc) (left over from the call at pc: a return value in v0/v1/f0,
    garbage in the others)."""
    regs = ARGS + RETS
    n = len(f.nodes)
    ins = [None] * n
    if not n:
        return ins
    ins[0] = {r: frozenset(("entry",)) for r in regs}
    work = [0]
    while work:
        i = work.pop()
        pc, _r, w, call = f.nodes[i]
        st = ins[i]
        if call:
            c = frozenset((("c", call[2]),))
            out = {r: c for r in regs}
        elif any(w >> r & 1 for r in regs):
            out = dict(st)
            for r in regs:
                if w >> r & 1:
                    out[r] = frozenset((("w", pc),))
        else:
            out = st
        for s in f.succ[i]:
            cur = ins[s]
            if cur is None:
                ins[s] = dict(out)
                work.append(s)
                continue
            ch = False
            for r in regs:
                u = cur[r] | out[r]
                if u != cur[r]:
                    cur[r] = u
                    ch = True
            if ch:
                work.append(s)
    return ins


def _after(f, i, st):
    """State after node i's own writes (used at returns and tail calls, which end at a delay slot)."""
    pc, _r, w, _c = f.nodes[i]
    return {r: frozenset((("w", pc),)) if w >> r & 1 else st[r] for r in st}


def set_for_call(f, i, st):
    """Argument registers written before node i that nothing but the call there can want: every write that
    reaches it is read by no instruction before the next call or write."""
    at = {f.nodes[k][0]: k for k in range(len(f.nodes) - 1, -1, -1) if not f.nodes[k][3]}
    out = 0
    for r in ARGS:
        if all(o != "entry" and o[0] == "w" for o in st[r]) and all(_unread(f, at[o[1]], r) for o in st[r]):
            out |= 1 << r
    return out


def _unread(f, i, reg):
    seen, work = set(), list(f.succ[i])
    while work:
        k = work.pop()
        if k in seen:
            continue
        seen.add(k)
        _pc, r, w, call = f.nodes[k]
        if call:
            continue
        if r >> reg & 1:
            return False
        if not w >> reg & 1:
            work += f.succ[k]
    return True


def summarize(f):
    """Per function: calls {site: (target, {reg: origins})}, tails, rets [{reg: origins}], set {site: mask}."""
    ins = origins(f)
    sets = {}
    calls, tails, rets = [], [], []
    for i, (kind, target, pc) in f.calls:
        if ins[i] is not None:
            calls.append((pc, kind, target, {r: ins[i][r] for r in ARGS}))
            sets[pc] = set_for_call(f, i, ins[i])
    for i, target in f.tails:
        if ins[i] is not None:
            tails.append((f.nodes[i][0], target, _after(f, i, ins[i])))
            sets[f.nodes[i][0]] = set_for_call(f, i, tails[-1][2])
    for i, e in enumerate(f.ends):
        if e == "ret" and ins[i] is not None:
            st = _after(f, i, ins[i])
            rets.append({r: st[r] for r in RETS})
        elif e == "itail" and ins[i] is not None:
            tails.append((f.nodes[i][0], None, _after(f, i, ins[i])))
            sets[f.nodes[i][0]] = set_for_call(f, i, tails[-1][2])
    # which return registers each call's continuation reads: v0/v1/f0 live after the call node
    used = {}
    n = len(f.nodes)
    track = sum(1 << r for r in RETS)
    live = [0] * n   # read inside this function
    ret_live = [0] * n   # still holding the value at a return or tail call
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            pc, r, w, call = f.nodes[i]
            a = b = 0
            for s in f.succ[i]:
                a |= live[s]
                b |= ret_live[s]
            if f.ends[i] == "ret":
                b |= track
            kill = track if call else w & track
            na, nb = (0 if call else r & track) | (a & ~kill), b & ~kill
            if na != live[i] or nb != ret_live[i]:
                live[i], ret_live[i] = na, nb
                changed = True
    for i, (kind, target, pc) in f.calls:
        a = b = 0
        for s in f.succ[i]:
            a |= live[s]
            b |= ret_live[s]
        used[pc] = (a, b)
    return dict(calls=calls, tails=tails, rets=rets, used=used, set=sets)


_EB = None


def _eboot():
    global _EB
    _EB = _EB or Eboot()
    return _EB


def _job(chunk):
    out = []
    for addr, size in chunk:
        f = Func(addr, size, _eboot())
        out.append((addr, f, summarize(f)))
    return out


def vtable_slots(F):
    """Functions found at each byte offset of a table whose address some code builds."""
    eb = _eboot()
    code = {lo for lo, _hi, _off in eb.text}
    word = {}
    for lo, hi, off in eb.sections:
        if lo not in code:
            word.update(zip(range(lo, hi, 4), struct.unpack_from(f"<{(hi - lo) // 4}I", eb.data, off)))
    tables = {c for f in F.values() for c in f.consts if word.get(c) in F and word[c]}
    out = defaultdict(set)
    for v in tables:
        k = 0
        while k == 0 or v + k not in tables:
            w = word.get(v + k)
            if w not in F or not w:
                if w != 0 or word.get(v + k + 4) not in F or not word[v + k + 4]:
                    break
            else:
                out[k].add(w)
            k += 4
    return dict(out)


def sites_of(F, S, a):
    """[(pc of the call or of the jump's delay slot, target, slot, {reg: origins})]"""
    slot = F[a].slot
    return [(pc, t, slot.get(pc), o) for pc, _k, t, o in S[a]["calls"]] + \
           [(pc, t, slot.get(pc - 4), o) for pc, t, o in S[a]["tails"]]


def slot_reads(impl, reads):
    out = defaultdict(int)
    for k, fs in impl.items():
        for t in fs:
            out[k] |= reads.get(t, 0)
    return out


def forward(F, S, reads, impl):
    """Adds to reads what a function hands on untouched to a virtual callee: a register some implementation of
    that slot reads and that the function's own callers set for it. Returns {function: registers added}."""
    given = defaultdict(int)  # registers a caller sets for this function
    by_slot = defaultdict(int)
    for a in S:
        for pc, t, k, _o in sites_of(F, S, a):
            if t is None:
                by_slot[k] |= S[a]["set"][pc] if k is not None else 0
            else:
                given[t] |= S[a]["set"][pc]
    for k, fs in impl.items():
        for t in fs:
            given[t] |= by_slot[k]
    # a jump thunk nobody calls directly (a callback) hands on all there is to read
    direct = {t for a in S for _pc, t, _k, _o in sites_of(F, S, a)}
    for a in S:
        if a not in direct and any(t is None for _pc, t, _o in S[a]["tails"]):
            given[a] = ARG_MASK
    added = defaultdict(int)
    changed = True
    while changed:
        changed = False
        want = slot_reads(impl, reads)
        for a in S:
            for _pc, t, k, o in sites_of(F, S, a):
                m = reads.get(t, 0) if t is not None else want.get(k, 0) if k is not None else 0
                for r in ARGS:
                    if not m >> r & 1 or o[r] != ENTRY or r in (10, 11):  # the 7th and 8th go on the x64 stack
                        continue
                    if given[a] >> r & 1:
                        if t is not None and not given[t] >> r & 1:
                            given[t] |= 1 << r
                            changed = True
                        if not reads[a] >> r & 1:
                            reads[a] |= 1 << r
                            added[a] |= 1 << r
                            changed = True
    return dict(added)


ENTRY = frozenset(("entry",))


def analyze(jobs=4):
    funcs = {}
    for line in open(ROOT / "decomp/functions.jsonl"):
        d = json.loads(line)
        if int(d.get("size") or 0) > 0:
            funcs[int(d["addr"], 16)] = int(d["size"])
    # functions Ghidra missed: up to the next function
    known = {int(x.split("\t")[0], 16) for x in open(ROOT / "config/link_manifest.tsv") if x[0] == "0"}
    starts = sorted(known | set(funcs))
    text = _eboot().text
    for a, b in zip(starts, starts[1:]):
        if a not in funcs and any(lo <= a and b <= hi for lo, hi, _off in text):
            funcs[a] = b - a
    items = sorted(funcs.items())
    chunks = [items[i:i + 250] for i in range(0, len(items), 250)]
    F, S = {}, {}
    with ProcessPoolExecutor(jobs) as ex:
        for part in ex.map(_job, chunks):
            for a, f, s in part:
                F[a], S[a] = f, s
    impl = vtable_slots(F)
    imports = {}
    p = ROOT / "work/diff/import_args.txt"
    for line in p.read_text().splitlines():
        q = line.split()
        if len(q) >= 2 and q[0].startswith("0x"):
            imports[int(q[0], 16) - LOAD] = sum(1 << r for r in INT_ARGS[:int(q[1])])
    reads = {a: 0 for a in F}
    reads.update(imports)
    callers = defaultdict(set)
    for a, f in F.items():
        for _i, c in f.calls:
            callers[c[1]].add(a)
        for _i, t in f.tails:
            callers[t].add(a)
    work = [a for a in F if a not in imports]
    queued = set(work)
    while work:
        a = work.pop()
        queued.discard(a)
        m = live_in(F[a], reads, ARG_MASK) & TAKES.get(a, (ARG_MASK,))[0]
        if m != reads[a]:
            reads[a] = m
            for c in callers[a]:
                if c not in queued and c not in imports:
                    queued.add(c)
                    work.append(c)
    forwarded = forward(F, S, reads, impl)
    # return registers: consumed[a] = registers some caller reads after calling a (through returns too)
    consumed = defaultdict(int)
    edges = defaultdict(set)  # caller -> callees whose result it may return unchanged
    direct = defaultdict(int)
    for a, s in S.items():
        for pc, _k, t, _o in s["calls"]:
            if t is None:
                continue
            here, through = s["used"][pc]
            consumed[t] |= here
            direct[t] += 1
            if through:
                edges[a].add((t, through))
        for _pc, t, _o in s["tails"]:
            if t is not None:
                edges[a].add((t, sum(1 << r for r in RETS)))
                direct[t] += 1
    for t in list(consumed):
        if t in S and not S[t]["rets"] and not S[t]["tails"]:
            consumed[t] = 0  # never returns: what follows the call is another path's code
    work = list(consumed)
    while work:
        a = work.pop()
        for t, m in edges.get(a, ()):
            add = consumed[a] & m & ~consumed[t]
            if add:
                consumed[t] |= add
                work.append(t)
    # Functions called through pointers (their address is in the data, or nothing calls them directly) and
    # the callees whose result those hand on: no direct caller can prove such a result unused.
    eb = _eboot()
    code = {lo for lo, _hi, _off in eb.text}
    pointed = {a for a in S if not direct.get(a)}
    for lo, hi, off in eb.sections:
        if lo not in code:
            pointed.update(w for w in struct.unpack_from(f"<{(hi - lo) // 4}I", eb.data, off) if w in S)
    work = list(pointed)
    while work:
        for t, _m in edges.get(work.pop(), ()):
            if t in S and t not in pointed:
                pointed.add(t)
                work.append(t)
    return dict(reads=reads, consumed=dict(consumed), direct=dict(direct), returns=dict(edges), S=S, sizes=funcs, imports=imports,
                pointed=pointed, slot={a: f.slot for a, f in F.items() if f.slot}, impl=impl, forwarded=forwarded)


def load(cache=None, jobs=4):
    cache = Path(cache or Path(os.environ.get("GT_ABI_LANE", ROOT / "work/lanes/calls")) / "mips_abi.pkl")
    if cache.exists() and cache.stat().st_mtime > Path(__file__).stat().st_mtime:
        with open(cache, "rb") as f:
            return pickle.load(f)
    d = analyze(jobs)
    cache.parent.mkdir(parents=True, exist_ok=True)
    with open(cache, "wb") as f:
        pickle.dump(d, f)
    return d


def names(mask):
    return ",".join(NAMES[r] for r in ARGS + RETS if mask >> r & 1) or "-"


if __name__ == "__main__":
    d = load()
    for a in sys.argv[1:]:
        a = int(a, 16)
        s = d["S"].get(a, {})
        print(f"0x{a:x} size=0x{d['sizes'].get(a, 0):x} reads={names(d['reads'].get(a, 0))} "
              f"consumed={names(d['consumed'].get(a, 0))} direct callers={d['direct'].get(a, 0)}")
        for r in s.get("rets", []):
            print("  ret", {NAMES[k]: sorted(map(str, v)) for k, v in r.items()})
        for pc, k, t, o in s.get("calls", []):
            print(f"  {pc:x} {k} {t if t is None else hex(t)} reads={names(d['reads'].get(t, 0))} used={names(s['used'][pc][0])}",
                  {NAMES[k]: sorted(map(str, v)) for k, v in o.items() if d["reads"].get(t, 0) >> k & 1})
        for pc, t, o in s.get("tails", []):
            print(f"  {pc:x} tail {t if t is None else hex(t)} reads={names(d['reads'].get(t, 0))}")
