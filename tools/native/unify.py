#!/usr/bin/env python3
"""Makes the canonical C name every register the EBOOT functions read and return (native x86-64 ABI).

  returns  a `void` definition whose return register is consumed, or that ends in a jump to a function handing
           one back, returns that value; declarations agree with the callee's result
  fix      definitions gain the parameters their bytes read, and every call passes each register the callee
           reads: declarations are appended to per register class (existing parameters never move), the value
           is the one the EBOOT caller has there at the `jal`. A call through a pointer passes every register
           that is set for it or that some function in the same vtable slot reads
  widths   results read from $f0 are float, u8/u16 results extend to 32 bits, pointers on the stack are pointers
  verify   every constant and forwarded parameter already passed is compared with the bytes (report only)

A site without a byte proof stays as it is and is listed in <lane>/unify_manual.tsv. Repeat until 0 edits.
Usage: tools/native/unify.py returns|fix|widths|verify [--apply] [--only 0xADDR,...] [--reached]
"""
import argparse
import re
import struct
import sys
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mips_abi as mips  # noqa: E402
from abi import LANE, World, mask, native_seq, ret_class, slots  # noqa: E402
from mips_abi import ARGS, CLOBBER, F0, FLT_ARGS, INT_ARGS, NAMES, ROOT, V0  # noqa: E402

BASE = {"u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "float", "double", "int", "char", "unsigned int"}


# ------------------------------------------------------------------ values in the original
class Tracer:
    """Where a register's value comes from at a point of an EBOOT function."""

    def __init__(self):
        self.eb = mips.Eboot()
        self.memo = {}

    @lru_cache(maxsize=None)
    def func(self, addr, size):
        words = self.eb.words(addr, addr + size)
        f = mips.Func(addr, size, self.eb)
        pred = [[] for _ in f.nodes]
        for i, ss in enumerate(f.succ):
            for s in ss:
                pred[s].append(i)
        return f, pred, words

    def reaching(self, f, pred, node, reg):
        """Nodes whose write of reg reaches the start of `node`; -1 for the function entry."""
        k = (f.addr, node, reg, "r")
        if k not in self.memo:
            self.memo[k] = self._reaching(f, pred, node, reg)
        return self.memo[k]

    def _reaching(self, f, pred, node, reg):
        out, seen, work = set(), set(), [node]
        while work:
            i = work.pop()
            if i == 0:
                out.add(-1)
            for p in pred[i]:
                if p in seen:
                    continue
                seen.add(p)
                _pc, _r, w, call = f.nodes[p]
                if w >> reg & 1 or (call and CLOBBER >> reg & 1):
                    out.add(p)
                else:
                    work.append(p)
        return out

    def value(self, addr, size, node, reg, depth=0, own=False):
        """('const', v) | ('param', reg) | ('call', pc, reg) | ('load', op, base, off, pc) | ('sp', off) |
        ('garbage',) | ('op', text) | ('multi', ...). own: include node's own write."""
        f, pred, words = self.func(addr, size)
        if reg == 0:
            return ("const", 0)
        if own and f.nodes[node][2] >> reg & 1:
            defs = {node}
        else:
            defs = self.reaching(f, pred, node, reg)
        if len(defs) > 8:
            return ("multi", f"{len(defs)} definitions")
        if len(defs) != 1:
            vals = {self._at(addr, size, d, reg, depth) for d in defs}
            return vals.pop() if len(vals) == 1 else ("multi",) + tuple(sorted(map(str, vals)))
        return self._at(addr, size, next(iter(defs)), reg, depth)

    def _at(self, addr, size, d, reg, depth):
        k = (addr, d, reg)
        if k not in self.memo:
            self.memo[k] = ("op", "loop")  # met again while computing it: a loop-carried value
            self.memo[k] = self._written(addr, size, d, reg, depth)
        return self.memo[k]

    def _written(self, addr, size, d, reg, depth):
        f, _pred, words = self.func(addr, size)
        if d == -1:
            return ("param", reg) if reg in ARGS else ("sp", 0) if reg == 29 else ("entry", reg)
        pc, _r, _w, call = f.nodes[d]
        if call:
            return ("call", call[2], reg) if reg in (2, 3, F0) else ("garbage",)
        w = words[(pc - addr) // 4]
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        imm = ((w & 0xFFFF) ^ 0x8000) - 0x8000
        fn, sh = w & 63, (w >> 6) & 31

        def v(r):
            return self.value(addr, size, d, r, depth + 1)
        if op in (8, 9):
            a = v(rs)
            if a[0] == "const":
                return ("const", (a[1] + imm) & 0xFFFFFFFF)
            if a[0] == "sp":
                return ("sp", a[1] + imm)
            return a if imm == 0 else ("add", a, imm)
        if op == 13:
            a = v(rs)
            return ("const", a[1] | (w & 0xFFFF)) if a[0] == "const" else ("op", f"ori@{pc:x}")
        if op == 15:
            return ("const", (w & 0xFFFF) << 16)
        if op == 0 and fn in (33, 37, 32) and (rs == 0 or rt == 0):
            return v(rs or rt)
        if op == 0 and fn == 0 and rt == 0:
            return ("const", 0)
        if op == 17 and rs == 16 and fn == 6:  # mov.s
            return v(32 + rd)
        if op == 17 and rs == 4:  # mtc1
            return v(rt)
        if op == 17 and rs == 0:  # mfc1
            return v(32 + rd)
        if 32 <= op <= 37 or op == 49:
            name = {32: "lb", 33: "lh", 35: "lw", 36: "lbu", 37: "lhu", 49: "lwc1"}.get(op, "l?")
            return ("load", name, v(rs), imm, pc)
        return ("op", f"{op}/{fn if op in (0, 17, 28, 31) else ''}@{pc:x} sh{sh}")


def mips_balanced(s):
    depth = 0
    for ch in s:
        depth += (ch == "(") - (ch == ")")
        if depth < 0:
            return False
    return depth == 0


def split_top(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        depth += (ch in "([") - (ch in ")]")
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    return out + [cur]


def float_text(bits):
    """An exact float literal for the bit pattern, or None."""
    f = struct.unpack("<f", struct.pack("<I", bits))[0]
    t = repr(f)
    return t + "f" if f == f and "e" not in t and "inf" not in t and struct.pack("<f", float(t)) == struct.pack("<I", bits) else None


# ------------------------------------------------------------------ edits
class Edits:
    def __init__(self):
        self.by_file = defaultdict(dict)  # file -> {(a, b): text}

    def add(self, file, a, b, text):
        old = self.by_file[file].get((a, b))
        if old is not None and old != text and a != b:
            raise ValueError(f"{file}:{a}: conflicting edits")
        if a == b and old is not None:
            text = old if old == text else old + text
        self.by_file[file][(a, b)] = text

    def clashes(self, other):
        return any(a != b and self.by_file.get(file, {}).get((a, b), text) != text
                   for file, e in other.by_file.items() for (a, b), text in e.items())

    def merge(self, other):
        for file, e in other.by_file.items():
            for (a, b), text in e.items():
                self.add(file, a, b, text)

    def apply(self):
        for file, ed in self.by_file.items():
            p = ROOT / file
            src = p.read_bytes()
            for (a, b), t in sorted(ed.items(), reverse=True):
                src = src[:a] + t.encode() + src[b:]
            p.write_bytes(src)
        return sorted(self.by_file)


# void although other implementations of the slot they jump to return a value: r9 sees the leftover differ
VOID = {0x2BBA60}

SRC = {}


def source(file):
    if file not in SRC:
        SRC[file] = (ROOT / file).read_bytes()
    return SRC[file]


def params_span(file, na):
    """Byte span between the parentheses of the parameter list of the function named at offset na."""
    s = source(file)
    i = s.index(b"(", na)
    depth, k = 0, i
    while True:
        if s[k:k + 1] == b"(":
            depth += 1
        elif s[k:k + 1] == b")":
            depth -= 1
            if depth == 0:
                return i + 1, k
        k += 1


def append_params(ed, file, na, extra):
    """Appends parameter texts to a declaration's or definition's list (replacing `void`)."""
    a, b = params_span(file, na)
    cur = source(file)[a:b].decode().strip()
    if cur in ("", "void"):
        ed.add(file, a, b, ", ".join(extra))
    else:
        ed.add(file, b, b, ", " + ", ".join(extra))


def ctype(p):
    """A folder-independent spelling of parameter p."""
    if p["c"] == "ptr":
        return "void *"
    t = p["t"].replace("const ", "")
    if p["c"] == "float":
        return "float" if p["s"] == 4 else "double"
    names = {"unsigned int": "u32", "int": "s32", "unsigned long": "u64", "long": "s64", "unsigned char": "u8",
             "signed char": "s8", "char": "s8", "unsigned short": "u16", "short": "s16"}
    t = names.get(t, t)
    return t if t in BASE else {8: "u64", 2: "u16", 1: "u8"}.get(p["s"], "u32")


def convert(expr, have, want):
    """expr of class `have` ('ptr'/'int'/'float') as an argument of class `want`; None if not sound."""
    if have == want:
        return expr
    if have == "ptr" and want == "int":
        return f"gt_u32_from_ptr({expr})"
    if have == "int" and want == "ptr":
        return f"gt_ptr_from_u32({expr})"
    return None


def half(expr, high):
    """The register half of a 64-bit expression."""
    if re.fullmatch(r"\d+", expr):
        return str(int(expr) >> 32 if high else int(expr) & 0xFFFFFFFF)
    return f"(u32) ({expr} >> 32)" if high else f"(u32) {expr}"


# ------------------------------------------------------------------ the tool
class Unify:
    def __init__(self, only=None, reached=False):
        self.w = World()
        self.t = Tracer()
        self.only, self.reached = only, reached
        self.manual = []
        self.want = self.wanted_returns()
        self.used, self.need_fpu = set(), set()
        self.new_params = {}  # (file, def name) -> [(reg, name, type class)]
        self.addr_of_file = {}
        for a, src in self.w.manifest.items():
            self.addr_of_file[src] = a
        for file in self.w.files:
            if file not in self.addr_of_file:
                m = re.search(rb"EBOOT\s+(?:0x)?([0-9a-fA-F]{8})", source(file)[:400])
                if m:
                    self.addr_of_file[file] = int(m.group(1), 16)

    def pick(self, a):
        return (not self.only or a in self.only) and (not self.reached or a in self.w.reached)

    def main_def(self, file):
        """The public definition that carries the file's address."""
        a = self.addr_of_file.get(file)
        pub = [d for d in self.w.files[file].get("defs", []) if not d["static"]]
        if a in self.w.imports:
            return None  # the HLE shim is linked, not this stub
        if self.w.manifest.get(a) == file and a in self.w.def_of:
            return self.w.def_of[a][1]
        exact = [d for d in pub if d["n"].endswith(f"_{a:08x}")] if a is not None else []
        return exact[0] if len(exact) == 1 else pub[0] if len(pub) == 1 else None

    # -------------------------------------------------------------- definitions
    def class_at(self, addr, reg, seen=()):
        """Class the canonical C gives register reg of function addr: the parameter's own, or that of the
        callee it is forwarded to."""
        d = self.w.def_of.get(addr)
        if d:
            for p, s in zip(d[1]["p"], slots(d[1]["p"])):
                if reg in s:
                    return p["c"]
        if addr in seen or addr not in self.w.bytes["S"]:
            return "int"
        s = self.w.bytes["S"][addr]
        for t, o in [(c[2], c[3]) for c in s["calls"]] + [(c[1], c[2]) for c in s["tails"]]:
            if t is not None and o[reg] == frozenset(("entry",)) and self.w.reads(t) >> reg & 1:
                return self.class_at(t, reg, seen + (addr,))
        return "int"

    def plan_def(self, file, ed):
        d, a = self.main_def(file), self.addr_of_file.get(file)
        if d is None or d["v"]:
            return []
        have = sum(1 << r for s in slots(d["p"]) for r in s)
        miss = self.w.reads(a) & ~have
        if not miss:
            return []
        extra = [p for p, x in zip(d["p"], slots(d["p"])) if p["c"] != "float" and x and not any(self.w.reads(a) >> r & 1 for r in x)]
        if any((miss & ~self.w.bytes["forwarded"].get(a, 0)) >> r & 1 for r in FLT_ARGS) and extra:
            self.manual.append(("float-class-def", a, file, d["n"], mips.names(miss), [file]))
            return []
        ints = sum(len(s) for p, s in zip(d["p"], slots(d["p"])) if p["c"] != "float" or p["s"] == 8)
        flts = sum(1 for p in d["p"] if p["c"] == "float" and p["s"] == 4)
        body = source(file)[d["ba"]:d["bb"]].decode()
        taken = {p["n"] for p in d["p"]} | set(re.findall(r"[A-Za-z_]\w*", body))
        new, void = [], []

        def name(kind):
            k = len(d["p"]) + len(new) + 1
            while f"{kind}{k}" in taken:
                k += 1
            taken.add(f"{kind}{k}")
            return f"{kind}{k}"
        for regs, n in ((INT_ARGS, ints), (FLT_ARGS, flts)):
            last = max((i for i, r in enumerate(regs) if miss >> r & 1), default=-1)
            for i in range(n, last + 1):
                r = regs[i]
                c = "float" if regs is FLT_ARGS else self.class_at(a, r) if miss >> r & 1 else "int"
                nm = name({"float": "fvalue", "ptr": "object"}.get(c, "value"))
                new.append((r, nm, c))
                if not miss >> r & 1:
                    void.append(nm)
        texts = [f"void *{n}" if c == "ptr" else f"float {n}" if c == "float" else f"u32 {n}" for _r, n, c in new]
        append_params(ed, file, d["na"], texts)
        if d.get("proto"):
            append_params(ed, d["proto"]["file"], d["proto"]["na"], texts)
        self.new_params[file] = (d, new, void)
        return new

    def finish_defs(self, ed, used):
        """`(void) x;` for new parameters no call ended up using (register holes, conditional reads)."""
        for file, (d, new, void) in self.new_params.items():
            idle = [n for _r, n, _c in new if n in void or (file, n) not in used]
            if idle:
                ed.add(file, d["ba"] + 1, d["ba"] + 1, "".join(f"\n  (void) {n};" for n in idle))

    # -------------------------------------------------------------- returns
    def ret_origins(self, a, reg):
        """Callees whose result is in reg at some return of a, and whether other values are too."""
        s = self.w.bytes["S"][a]
        by_pc = {c[0]: c[2] for c in s["calls"]}
        callees, other = {t for _pc, t, _o in s["tails"]}, False
        for r in s["rets"]:
            for o in r[reg]:
                if o != "entry" and o[0] == "c":
                    callees.add(by_pc.get(o[1]))
                else:
                    other = True
        return callees, other

    def set_ret(self, ed, file, a, na, new):
        """Replaces the return type of the declaration or definition spelled at [a, na)."""
        head = source(file)[a:na].decode()
        m = re.match(r"((?:extern\s+|static\s+|__attribute__\(\(.*?\)\)\s*)*)", head)
        ed.add(file, a + len(m.group(1)), na, new + ("" if new.endswith("*") else " "))

    def plan_returns(self, ed):
        """void definitions whose return register some caller consumes."""
        n = 0
        for file, fx in sorted(self.w.files.items()):
            a, d = self.addr_of_file.get(file), self.main_def(file)
            if d is None or self.w.manifest.get(a) != file or not self.pick(a) or a in self.w.imports:
                continue
            used = self.want.get(a, 0)
            want = "float" if used >> F0 & 1 and not used >> V0 & 1 else "int" if used >> V0 & 1 else None
            have = ret_class(d["r"])
            x = self.w.bytes["S"].get(a)
            if x is None or not x["rets"] and not x["tails"]:
                continue  # never returns: the code after its calls is another path's
            unread = want is None and have == "void" and a in self.w.bytes["pointed"] and a not in VOID
            if unread:  # a virtual or callback result: handed on whenever the C can name it
                want = "int"
            if want is None or have == want or used >> F0 & 1 and used >> V0 & 1:
                continue
            mine = Edits()
            why = self.return_value(mine, file, fx, a, d, want) if have == "void" else f"returns {d['r']['t']}, callers read {want}"
            if why and unread:  # the value may be the float register's
                other = Edits()
                if self.return_value(other, file, fx, a, d, "float") is None:
                    mine, why = other, None
            if why:
                self.manual.append(("return-unread" if unread else "return", a, file, d["n"], why, [file]))
            elif not ed.clashes(mine):  # else another caller retypes the same declaration: next run
                ed.merge(mine)
                n += 1
        return n

    def return_value(self, ed, file, fx, a, d, want):
        callees, other = self.ret_origins(a, F0 if want == "float" else V0)
        plan, types = [], set()
        text = source(file)
        for e in d["exits"]:
            if e["k"] == "call":
                c = next((c for c in fx["calls"] if c["a"] == e["a"]), None)
                if c and "n" not in c and None in callees:
                    r = self.indirect_result(file, d, c, want)
                    if isinstance(r, str):
                        return r
                    plan.append((c, r, e))
                    continue
                t = c and "n" in c and self.w.callee(c["n"])
                # the C may call the target of a one-jump thunk
                via = t in callees or any(k and [x[1] for x in self.w.bytes["S"].get(k, {"tails": ()})["tails"]] == [t]
                                          and self.w.bytes["sizes"][k] == 8 for k in callees)
                if not t or not via or t not in self.w.def_of:
                    return f"last call of an exit is not where the value comes from ({c and c.get('n')})"
                plan.append((c, t, e))
            else:
                rest = callees - {self.w.callee(c["n"]) for x in d["exits"] if x["k"] == "call" for c in fx["calls"] if c["a"] == x["a"] and "n" in c}
                live = [c for c in fx["calls"] if "n" in c and c.get("to") and self.w.callee(c["n"]) in rest - {None}]
                if other or len(rest) != 1 or len(live) != 1:
                    return f"exit after a {e['k']}: value from {sorted(hex(t) if t else 'indirect' for t in callees)}{' or computed' if other else ''}"
                body = text[d["ba"]:d["bb"]].decode()
                var = live[0]["to"]
                body = re.sub(rf"(\n\s*[\w ]+\*?\s*{var}) = 0;", r"\1;", body)
                if len(re.findall(rf"(?<![\w.>]){var}\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|&{var}\b|{var}\s*(?:\+\+|--)", body)) != 1:
                    return f"{var} is assigned more than once"
                plan.append((live[0], self.w.callee(live[0]["n"]), e))
        for c, t, e in plan:
            r = t[0] if isinstance(t, tuple) else self.w.def_of[t][1]["r"]
            cls = ret_class(r)
            if cls == "void":  # once it returns a value, the next run gets here
                return "the callee returns nothing"
            if cls != want:
                return f"the callee returns {r['t']}"
            types.add(ctype(r))
        if not types:
            return "no exit"
        new = next((t for t in ("s64", "u64", "void *") if t in types), sorted(types)[0])
        for c, t, e in plan:
            decl = c["fn"] if isinstance(t, tuple) else fx["decls"][c["n"]]
            dc = ret_class(decl["r"])
            if dc == "void" and isinstance(t, tuple):
                for hf, ha, hb in t[1]:
                    ed.add(hf, ha, hb, new + ("" if new.endswith("*") else " "))
                have = "ptr" if new == "void *" else want
            elif dc == "void":
                self.set_ret(ed, decl["file"], decl["a"], decl["na"], new)
                have = "ptr" if new == "void *" else want
            else:
                have = "ptr" if decl["r"]["c"] == "ptr" else dc
            if e["k"] == "call":
                x = convert(text[e["a"]:e["b"]].decode(), have, "ptr" if new == "void *" else want)
                if x is None:
                    return "return class of the last call's declaration"
                ed.add(file, e["a"], e["b"], "return " + x)
            else:
                x = convert(c["to"], self.local_class(d, text[d["ba"]:d["bb"]].decode(), c["to"]) or have, "ptr" if new == "void *" else want)
                if x is None:
                    return "class of the local"
                if e["ret"]:
                    ed.add(file, e["ret"][0], e["ret"][1], "return " + x)
                else:
                    ed.add(file, d["bb"] - 1, d["bb"] - 1, f"  return {x};\n")
            if e["k"] == "call" and e["ret"] and not any(x["k"] != "call" and x["ret"] == e["ret"] for _c, _t, x in plan):
                s1, s2 = e["ret"]
                while text[s2:s2 + 1] != b";":
                    s2 += 1
                while text[s1 - 1:s1] in (b" ", b"\t"):
                    s1 -= 1
                if text[s2 + 1:s2 + 2] == b"\n":
                    s2 += 1
                ed.add(file, s1, s2 + 1, "")
        self.set_ret(ed, file, d["a"], d["na"], new)
        if d.get("proto"):
            self.set_ret(ed, d["proto"]["file"], d["proto"]["a"], d["proto"]["na"], new)
        return None

    def indirect_result(self, file, d, c, want):
        """(result type of an indirect call whose value the function hands on, spans of its typedef's result
        type), or why not: the type the C gives it, else what the implementations of its slot return."""
        spans = []
        r = c["fn"]["r"]
        if ret_class(r) == "void":
            a = self.addr_of_file[file]
            cs = [x for x in self.w.files[file]["calls"] if "n" not in x and d["ba"] <= x["a"] < d["bb"]]
            k = next((b[2] for x, b in self.pair_indirect(cs, self.indirect_sites(a)) or [] if x is c), None)
            made = Counter(ret_class(self.w.def_of[t][1]["r"]) if self.w.def_of[t][1]["r"]["c"] != "ptr" else "ptr"
                           for t in self.w.bytes["impl"].get(k, ()) if t in self.w.def_of)
            made.pop("void", None)
            if not made:
                return "no implementation of the slot returns a value"
            if want == "int":
                made.pop("float", None)
            elif want == "float":
                made = Counter(float=made["float"]) if made["float"] else Counter()
            if not made:
                return f"the slot's implementations return no {want}"
            r = {"ptr": {"c": "ptr", "s": 8, "t": "void *"}, "float": {"c": "float", "s": 4, "t": "float"}}.get(
                "ptr" if made["ptr"] else made.most_common(1)[0][0], {"c": "int", "s": 4, "t": "u32"})
            self.names = getattr(self, "names", None) or self.typedefs()
            name = next((w for w in re.findall(r"\w+", c["head"]) if w in self.names), None)
            if name is None:
                return "no typedef for the called function"
            here = [x for x in self.names[name] if x[0] == file or Path(x[0]).parent == Path(file).parent] or self.names[name]
            for hf, ha, _hb in here:
                src = source(hf)
                s = src.rindex(b"typedef", 0, ha) + 7
                e = src.index(b"(", s)
                if src[s:e].split() == [b"void"]:
                    s = src.index(b"void", s)
                    spans.append((hf, s, e))
        return r, spans

    def plan_decl_returns(self, ed):
        """Declarations that return a value of a class the callee's definition does not produce."""
        n = Counter()
        for (dfile, na), (name, decl, t, sites) in sorted(self.decl_groups().items()):
            if not any(self.pick(self.addr_of_file.get(f)) for f, _c in sites):
                continue
            r = self.w.def_of[t][1]["r"]
            dc, cc = ret_class(decl["r"]), ret_class(r)
            if dc in ("void", cc):
                continue
            if not any(c["used"] for _f, c in sites):
                self.set_ret(ed, dfile, decl["a"], na, ctype(r) if cc != "void" else "void")
                n["unused result"] += 1
            else:
                n["used, left"] += 1
        return n

    def wanted_returns(self):
        """consumed, plus the return registers a function reached only through pointers hands on: nobody
        can prove its result unused, so when its C returns a callee's result the callee must produce one."""
        want = dict(self.w.bytes["consumed"])
        work = []
        for a, (file, d) in self.w.def_of.items():
            if a in self.w.imports or self.w.bytes["direct"].get(a) or ret_class(d["r"]) == "void":
                continue
            m = 1 << (F0 if ret_class(d["r"]) == "float" else V0)
            for c in self.w.files[file]["calls"]:
                t = "n" in c and c["used"] and self.w.callee(c["n"])
                if t and any(t == x for x, _m in self.w.bytes["returns"].get(a, ())) and m & ~want.get(t, 0):
                    want[t] = want.get(t, 0) | m
                    work.append(t)
        while work:
            a = work.pop()
            for t, m in self.w.bytes["returns"].get(a, ()):
                if want[a] & m & ~want.get(t, 0):
                    want[t] = want.get(t, 0) | want[a] & m
                    work.append(t)
        return want

    def plan_void(self, ed):
        """Functions whose result no direct caller reads, but whose C returns a void callee's `result`. With
        no direct caller at all, only when every return is such a call (wrappers and destructors)."""
        used = defaultdict(bool)
        for _k, (_n, _d, t, sites) in self.decl_groups().items():
            used[t] |= any(c["used"] for _f, c in sites)
        n = 0
        for a, (file, d) in sorted(self.w.def_of.items()):
            if a in self.w.imports or not self.pick(a) or ret_class(d["r"]) == "void" or used[a] \
                    or self.w.bytes["consumed"].get(a):
                continue
            calls = [c for c in self.w.files[file]["calls"] if "n" in c and c["used"]]
            bad = [c for c in calls if (t := self.w.callee(c["n"])) in self.w.def_of
                   and ret_class(self.w.def_of[t][1]["r"]) == "void"
                   and any(r["ea"] <= c["a"] and c["b"] <= r["eb"] for r in d["rets"])]
            if any(not r["call"] and any(r["ea"] <= c["a"] < r["eb"] for c in self.w.files[file]["calls"]) for r in d["rets"]):
                continue  # a computed result keeps its calls
            if not bad or not self.w.bytes["direct"].get(a) and len(bad) != len(d["rets"]):
                continue
            for r in d["rets"]:
                src = source(file)
                end = src.index(b";", r["b"] - 1) + 1
                if r["call"]:
                    c = next((c for c in self.w.files[file]["calls"] if r["ea"] <= c["a"] and c["b"] <= r["eb"]), None)
                    line = src.rfind(b"\n", 0, r["a"]) + 1
                    pad = src[line:r["a"]].decode()
                    head = re.sub(rb"/\*.*?\*/", b"", src[d["ba"]:r["a"]], flags=re.S).rstrip()
                    brace = pad.strip() != "" or not head.endswith((b";", b"{", b"}", b":"))
                    text = f"{src[c['a']:c['b']].decode()};" + (" " if brace else "\n" + pad) + "return;"
                    ed.add(file, r["a"], end, "{ " + text + " }" if brace else text)
                else:
                    ed.add(file, r["a"], end, "return;")
            self.set_ret(ed, file, d["a"], d["na"], "void")
            if d.get("proto"):
                self.set_ret(ed, d["proto"]["file"], d["proto"]["a"], d["proto"]["na"], "void")
            n += 1
        return n

    def plan_result_class(self, ed):
        """Used results declared int from a float callee: the declaration becomes float and an integer use
        takes the bits."""
        n = 0
        for (dfile, na), (name, decl, t, sites) in sorted(self.decl_groups().items()):
            if ret_class(decl["r"]) != "int" or ret_class(self.w.def_of[t][1]["r"]) != "float" \
                    or not any(c["used"] for _f, c in sites):
                continue
            self.set_ret(ed, dfile, decl["a"], na, "float")
            for file, c in sites:
                if c["used"] and c["conv"] != "float" and not source(file)[:c["a"]].endswith(b"(float) "):
                    ed.add(file, c["a"], c["a"], "gt_fpu_bits(")
                    ed.add(file, c["b"], c["b"], ")")
                    self.need_fpu.add(file)
            n += 1
        return n

    def plan_wide_result(self, ed):
        """A definition returning a 64-bit pair behind a 32-bit declaration: native code would read $v1 in the
        upper half of a pointer. The declaration becomes 64 bits wide and each use takes the low word."""
        n = 0
        for (dfile, na), (name, decl, t, sites) in sorted(self.decl_groups().items()):
            r, d = decl["r"], self.w.def_of[t][1]["r"]
            if not (d["c"] == "int" and d["s"] == 8) or r["s"] == 8 and r["c"] == "int" or ret_class(r) == "void":
                continue
            self.set_ret(ed, dfile, decl["a"], na, ctype(d))
            for file, c in sites:
                d2 = self.main_def(file)
                if c.get("to") and d2 and self.local_class(d2, source(file)[d2["ba"]:d2["bb"]].decode(), c["to"]) == "wide":
                    continue  # the local takes both words
                if c["used"]:
                    low = ("gt_ptr_from_u32((u32) ", ")") if r["c"] == "ptr" else ("(u32) ", "")
                    ed.add(file, c["a"], c["a"], low[0])
                    ed.add(file, c["b"], c["b"], low[1])
            n += 1
        return n

    # -------------------------------------------------------------- calls
    def sites(self, caller, callee):
        """Byte call sites of callee in caller, in address order: [(node, pc, is tail)]."""
        size = self.w.bytes["sizes"].get(caller)
        if not size:
            return []
        f, _p, _w = self.t.func(caller, size)
        out = [(i, c[2], False) for i, c in f.calls if c[1] == callee]
        out += [(i, f.nodes[i][0], True) for i, t in f.tails if t == callee]
        return sorted(out, key=lambda x: x[1])

    def reg_values(self, caller, callee, reg):
        size = self.w.bytes["sizes"].get(caller)
        return [self.t.value(caller, size, i, reg, own=tail) for i, _pc, tail in self.sites(caller, callee)]

    def c_calls(self, file, callee, include=None):
        d = self.main_def(file)
        if d is None:
            return []
        return [c for c in self.w.files[file]["calls"]
                if "n" in c and d["ba"] <= c["a"] < d["bb"] and self.w.callee(c["n"]) == callee]

    def pair(self, file, call, callee, reg):
        """The value in reg at the byte site(s) `call` stands for, or (None, why)."""
        caller = self.addr_of_file.get(file)
        vals = self.reg_values(caller, callee, reg)
        if not vals:
            return None, "no byte site"
        if len(set(vals)) == 1:
            return vals[0], None
        # the caller's own parameter where it is still there, garbage after its first call: the parameter fits both
        known = {w for v in vals for w in (map(str, v[1:]) if v[0] == "multi" else [str(v)])} - {str(("garbage",))}
        if len(known) == 1 and (p := next((v for v in vals if str(v) in known and v[0] == "param"), None)):
            return p, None
        cc = self.c_calls(file, callee)
        if len(cc) == len(vals) and call in cc:
            k = cc.index(call)
            if self.order_ok(file, cc, callee):
                return vals[k], None
            return None, "site order unproven: " + str(vals)
        return None, f"{len(cc)} C calls vs {len(vals)} byte sites: " + "; ".join(map(str, sorted(set(vals), key=str)))

    def order_ok(self, file, cc, callee):
        """C call order equals address order as far as constants and forwarded parameters show."""
        d = self.main_def(file)
        cd = self.w.def_of.get(callee)
        if not cd:
            return False
        proof = False
        regs = slots(d["p"])
        rows = []
        for c in cc:
            rows.append(slots(c["args"]))
        by_reg = {}
        for k, c in enumerate(cc):
            for arg, s in zip(c["args"], rows[k]):
                if len(s) != 1:
                    continue
                vals = by_reg.setdefault(s[0], self.reg_values(self.addr_of_file[file], callee, s[0]))
                v = vals[k]
                if "const" in arg and v[0] == "const":
                    if (arg["const"] & 0xFFFFFFFF) != v[1]:
                        return False
                    if len({x for x in vals}) == len(vals):
                        proof = True
                elif "param" in arg and v[0] == "param" and regs[arg["param"]] and regs[arg["param"]][0] != v[1] \
                        and not d["p"][arg["param"]]["w"]:
                    return False
        return proof or len(cc) == 1

    def expr(self, file, call, value, want):
        """C for a traced value at `call`: (text, None) or (None, why)."""
        d = self.main_def(file)
        kind = value[0]
        if kind == "garbage":
            # The original leaves the last call's leftovers here: not an argument at this site.
            return {"ptr": "0", "float": "0.0f"}.get(want, "0"), None
        if kind == "const":
            v = value[1]
            if want == "float":
                self.need_fpu.add(file)
                return float_text(v) or f"gt_fpu_from_bits(0x{v:x})", None
            if v >= 0x10000 and v < 0x600000 and self.t.eb.words(v & ~3, (v & ~3) + 4) == () or v >= 0x480000 and v < 0x5C0000:
                sym = self.data_symbol(file, v)
                return (sym, None) if sym and want == "ptr" else (None, f"EBOOT address 0x{v:x}")
            if want == "ptr":
                if "node" in call and v and v < 0x10000:  # some implementation of the slot takes a pointer here
                    return f"gt_ptr_from_u32(0x{v:x})", None
                return ("0", None) if v == 0 else (None, f"constant 0x{v:x} for a pointer")
            return (f"0x{v:x}" if v > 9 else str(v)), None
        if kind == "param":
            reg = value[1]
            for p, s in zip(d["p"], slots(d["p"])):
                if reg in s:
                    if p["w"]:
                        return None, f"parameter {p['n']} is reassigned in the C"
                    if len(s) != 1:
                        return convert(half(p["n"], s.index(reg)), "int", want), None
                    e = convert(p["n"], p["c"], want)
                    return (e, None) if e else (None, f"{p['c']} parameter {p['n']} for {want}")
            for r, n, c in self.new_params.get(file, (None, [], None))[1]:
                if r == reg:
                    e = convert(n, c, want)
                    self.used.add((file, n))
                    return (e, None) if e else (None, f"{c} parameter {n} for {want}")
            return None, f"caller does not name its {NAMES[reg]}"
        if kind == "call":
            _k, pc, reg = value
            f, _p, _w = self.t.func(self.addr_of_file[file], self.w.bytes["sizes"][self.addr_of_file[file]])
            tgt = next((c[1] for _i, c in f.calls if c[2] == pc), None)
            if tgt is not None:
                mine = [s[1] for s in self.sites(self.addr_of_file[file], tgt)]
                cc = self.c_calls(file, tgt)
                if len(mine) == 1 and len(cc) == 1 and cc[0].get("to") and cc[0]["a"] < call["a"]:
                    var = cc[0]["to"]
                    body = source(file)[d["ba"]:d["bb"]].decode()
                    if len(re.findall(rf"(?<![\w.>]){re.escape(var)}\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|&{var}\b|{var}\s*(?:\+\+|--)", body)) == 1:
                        have = self.local_class(d, body, var)
                        if have == "wide":
                            return convert(half(var, reg - 2), "int", want), None
                        e = have and reg != 3 and convert(var, have, want)
                        if e:
                            return e, None
            return None, f"result of the call at {pc:x} (0x{tgt or 0:x})"
        if kind in ("load", "add"):
            a = self.address(file, d, value if kind == "add" else ("add", value[2], value[3]), call)
            if a is None or (kind == "load" and not self.fresh(file, call, value)):
                return None, str(value)
            if kind == "add":
                return convert(a, "ptr", want), None
            t = {"lb": "s8", "lh": "s16", "lbu": "u8", "lhu": "u16", "lwc1": "float"}.get(value[1], "u32")
            if want == "float" and t == "u32" or value[1] == "l?":
                return None, str(value)
            e = f"*(({t} *) ({a}))"
            return convert(e, "float" if t == "float" else "int", want), None
        return None, str(value)

    def address(self, file, d, value, call):
        """`(u8 *) p + off` for ('add', base, off) with a parameter or a loaded pointer as base."""
        _k, base, off = value
        if base[0] == "add":
            return self.address(file, d, ("add", base[1], base[2] + off), call)
        if base[0] == "param":
            e, _why = self.expr(file, call, base, "ptr")
        elif base[0] == "load" and base[1] == "lw" and self.fresh(file, call, base):
            e, _why = self.expr(file, call, base, "ptr")
        else:
            return None
        return e and f"((void *) {e}) + 0x{off:x}" if off >= 0 else None

    def fresh(self, file, call, value):
        """The word loaded at value[4] cannot have changed before the call: straight-line code with no call
        and no store except to the function's own frame in between."""
        a = self.addr_of_file[file]
        f, pred, words = self.t.func(a, self.w.bytes["sizes"][a])
        t = None if "node" in call else self.w.callee(call["n"])
        load = next(i for i, n in enumerate(f.nodes) if n[0] == value[4] and not n[3])
        for node in [call["node"]] if "node" in call else [x[0] for x in self.sites(a, t)]:
            seen, work = {load}, [node]
            while work:
                i = work.pop()
                for p in pred[i]:
                    if p in seen:
                        continue
                    seen.add(p)
                    pc, _r, _w, c = f.nodes[p]
                    w = words[(pc - a) // 4]
                    op = w >> 26
                    if c or p == 0 or ((40 <= op <= 46 or op in (57, 58, 62)) and (w >> 21) & 31 != 29):
                        return False
                    work.append(p)
        return True

    @staticmethod
    def local_class(d, body, var):
        m = re.search(rf"^\s*(?:const\s+)?([A-Za-z_]\w*(?:\s+int)?)\s*(\**)\s*{re.escape(var)}\s*(?:=[^;]*)?;", body, re.M)
        if not m:
            return None
        return "ptr" if m.group(2) else "wide" if m.group(1) in ("u64", "s64") else "float" if m.group(1) in ("float", "f32") else "int" if m.group(1) in BASE else None

    @lru_cache(maxsize=2048)
    def folder_text(self, folder):
        return "\n".join(p.read_text(errors="replace") for p in sorted((ROOT / folder).glob("*.h")))

    def data_symbol(self, file, v):
        text = self.folder_text(str(Path(file).parent))
        m = re.search(rf"\bextern\b[^;(]*?\b(\w+_{v:08x})\s*\[", text)
        return m.group(1) if m else None

    def decl_groups(self):
        """{(decl file, name offset): (name, decl, callee, [(file, call)])} over every rewrite file."""
        g = {}
        for file, fx in self.w.files.items():
            for c in fx.get("calls", []):
                if "n" not in c:
                    continue
                t = self.w.callee(c["n"])
                if t is None or t not in self.w.def_of or self.w.def_of[t][1]["v"]:
                    continue
                decl = fx["decls"][c["n"]]
                k = (decl["file"], decl["na"])
                g.setdefault(k, (c["n"], decl, t, []))[3].append((file, c))
        return g

    def callee_params(self, t):
        """The callee's parameters after this run's definition edits."""
        src, d = self.w.def_of[t]
        out = list(d["p"])
        for r, n, c in self.new_params.get(src, (None, [], None))[1]:
            out.append({"c": c, "s": 8 if c == "ptr" else 4, "t": {"ptr": "void *", "float": "float"}.get(c, "u32"), "n": n})
        return out

    def plan_calls(self, ed):
        done = Counter()
        for (dfile, na), (name, decl, t, sites) in sorted(self.decl_groups().items()):
            if not any(self.pick(self.addr_of_file.get(f)) for f, _c in sites):
                continue
            if decl["p"] is None or decl["v"]:
                continue
            cp = self.callee_params(t)
            if t not in self.w.imports and not self.w.def_of[t][1]["v"] and self.w.reads(t) & ~mask(cp):
                self.manual.append(("callee-definition", t, dfile, name, "definition does not name every register read", [f for f, _c in sites]))
                continue
            di, df = native_seq(decl["p"])
            ci, cf = native_seq(cp)
            reg_of = {id(p): s for p, s in zip(cp, slots(cp))}
            need = self.w.reads(t)
            if [x for x in slots(decl["p"]) if len(x) == 2] != [x for x in reg_of.values() if len(x) == 2]:
                why = self.plan_wide(ed, dfile, na, decl, cp, t, sites)
                done["calls-64bit"] += len(sites) * (why is None)
                if why:
                    self.manual.append(("64bit", t, dfile, name, why, [f for f, _c in sites]))
                continue
            add = []
            for have, want in ((di, ci), (df, cf)):
                ext = want[len(have):]
                last = max((i for i, p in enumerate(ext) if any(need >> r & 1 for r in reg_of[id(p)])), default=-1)
                add += ext[:last + 1]
            if not add:
                continue
            if len(di) > len(ci) or len(df) > len(cf):
                why = self.plan_float_slots(ed, dfile, na, decl, cp, t, sites)
                why = why and self.plan_rebuild(ed, dfile, na, decl, cp, t, sites)
                if why is None:
                    done["decls-float-slots"] += 1
                    done["calls"] += len(sites)
                    continue
                self.manual.append(("class-conflict", t, dfile, name, f"{why}; decl {[p['t'] for p in decl['p']]} def {[p['t'] for p in cp]}",
                                    [f for f, _c in sites]))
                continue
            texts, fails = [], []
            for file, call in sites:
                args = []
                for p in add:
                    s = reg_of[id(p)]
                    if len(s) != 1:
                        fails.append((file, call["line"], "stack or 64-bit parameter"))
                        break
                    v, why = self.pair(file, call, t, s[0])
                    e = None
                    if why is None:
                        e, why = self.expr(file, call, v, p["c"] if p["c"] != "agg" else "int")
                    if e is None and not need >> s[0] & 1:
                        e = "0"  # a register hole the callee never reads
                    if e is None:
                        fails.append((file, call["line"], f"{NAMES[s[0]]}: {why}"))
                        break
                    args.append(e)
                texts.append((file, call, args))
            if fails:
                self.manual.append(("value", t, dfile, name, " | ".join(f"{Path(f).name}:{l} {w}" for f, l, w in fails), [f for f, _c in sites]))
                done["decls-manual"] += 1
                continue
            append_params(ed, dfile, na, [ctype(p) for p in add])
            for file, call, args in texts:
                end = call["b"] - 1  # before the closing parenthesis
                ed.add(file, end, end, (", " if call["args"] else "") + ", ".join(args))
                done["calls"] += 1
            done["decls"] += 1
        return done

    def plan_wide(self, ed, dfile, na, decl, cp, t, sites):
        """A declaration that splits a 64-bit parameter into two words, or joins two words the callee takes
        separately (possibly after an alignment hole). Returns None when planned, else the reason."""
        dp, dr, cr = decl["p"], slots(decl["p"]), slots(cp)
        need = self.w.reads(t)
        if any(p["c"] == "float" for p in dp + cp) or [] in dr + cr:
            return "floats or stack parameters next to a 64-bit parameter"
        last = max((i for i, s in enumerate(cr) if any(need >> r & 1 for r in s) or s in dr), default=-1)
        cp, cr = cp[:last + 1], cr[:last + 1]
        where = {r: (i, k) for i, s in enumerate(dr) for k, r in enumerate(s)}
        lo, hi = params_span(dfile, na)
        parts = split_top(source(dfile)[lo:hi].decode())
        if len(parts) != len(dp):
            return "unparsed declaration"
        texts = []
        for file, call in sites:
            def word(r):
                if r not in where:
                    v, why = self.pair(file, call, t, r)
                    e = None
                    if why is None:
                        e, why = self.expr(file, call, v, "int")
                    return (e, None) if e else ("0", None) if not need >> r & 1 else (None, why)
                i, k = where[r]
                arg = source(file)[call["args"][i]["a"]:call["args"][i]["b"]].decode()
                if len(dr[i]) == 1:
                    return convert(arg, dp[i]["c"], "int"), None
                if not re.fullmatch(r"[\w.*>\[\]() -]+", arg) or re.search(r"\w\s*\(|\+\+|--", arg):
                    return None, f"{arg} evaluated twice"
                return half(arg if re.fullmatch(r"\w+", arg) else f"({arg})", k), None
            args = []
            for p, s in zip(cp, cr):
                if s in dr:
                    a = call["args"][dr.index(s)]
                    args.append(source(file)[a["a"]:a["b"]].decode())
                    continue
                words = [word(r) for r in s]
                bad = next((why for e, why in words if e is None), None)
                if bad:
                    return f"{Path(file).name}:{call['line']} {bad}"
                w = [e for e, _why in words]
                if len(w) == 2:
                    m = re.fullmatch(r"\(u32\) (\w+)", w[0])
                    whole = m and w[1] == half(m.group(1), 1)
                    args.append(m.group(1) if whole else f"((u64) (u32) ({w[1]}) << 32) | (u32) ({w[0]})")
                else:
                    args.append(convert(w[0], "int", p["c"]))
            texts.append((file, call, args))
        ed.add(dfile, lo, hi, ", ".join(parts[dr.index(s)].strip() if s in dr else ctype(p) for p, s in zip(cp, cr)))
        for file, call, args in texts:
            a = call["args"][0]["a"] if call["args"] else call["b"] - 1
            ed.add(file, a, call["b"] - 1, ", ".join(args))
        return None

    def plan_float_slots(self, ed, dfile, na, decl, cp, t, sites):
        """A declaration that spells float parameters as u32 bits. Ghidra lists $f12.. before $a0.., so the
        first float-count parameters are the floats. Returns None when planned, else the reason."""
        dp = decl["p"]
        nf = sum(p["c"] == "float" for p in cp)
        if len(dp) != len(cp) or any(p["s"] == 8 and p["c"] != "ptr" for p in cp + dp):
            return "parameter counts differ"
        if any(p["c"] == "float" for p in dp[nf:]):
            return "a float declared after the callee's floats"
        flip = [i for i in range(nf) if dp[i]["c"] != "float"]
        regs = FLT_ARGS[:nf] + INT_ARGS[:len(dp) - nf]
        plan = []
        for file, call in sites:
            a, d = self.addr_of_file.get(file), self.main_def(file)
            if d is None or not d["ba"] <= call["a"] < d["bb"]:
                return f"{file}:{call['line']}: call outside the file's function"
            preg = slots(d["p"])
            for i, arg in enumerate(call["args"]):
                v, why = self.pair(file, call, t, regs[i])
                if v is None:  # sites not told apart: one of them must pass what the C passes
                    vals = self.reg_values(a, t, regs[i])
                    if "const" in arg and ("const", arg["const"] & 0xFFFFFFFF) not in vals \
                            or "param" in arg and not vals:
                        return f"{Path(file).name}:{call['line']} {NAMES[regs[i]]}: {why}"
                    v = ("?",)
                if "const" in arg and v[0] in ("const", "param") and v != ("const", arg["const"] & 0xFFFFFFFF):
                    return f"{Path(file).name}:{call['line']} {NAMES[regs[i]]} is {v}, C passes {arg['const']}"
                if "param" in arg and not d["p"][arg["param"]]["w"] and v[0] in ("const", "param") \
                        and v != ("param", (preg[arg["param"]] or [None])[0]):
                    return f"{Path(file).name}:{call['line']} {NAMES[regs[i]]} is {v}, C passes {d['p'][arg['param']]['n']}"
                if v[0] == "garbage":
                    return f"{Path(file).name}:{call['line']} {NAMES[regs[i]]} is not set"
                if v[0] == "param" and "param" not in arg or v[0] in ("load", "add", "sp") and "param" in arg:
                    return f"{Path(file).name}:{call['line']} {NAMES[regs[i]]} is {v}"
            for i in flip:
                arg = call["args"][i]
                text = source(file)[arg["a"]:arg["b"]].decode()
                m = re.fullmatch(r"(?:gt_fpu_bits|GenBitsU32)\((.*)\)", text, re.S)
                if arg["from"]["c"] == "float":
                    new = text
                elif m and mips_balanced(m.group(1)):
                    new = m.group(1)
                elif arg["from"]["c"] == "ptr":
                    if "param" in arg:
                        return f"{Path(file).name}:{call['line']} passes a pointer as {NAMES[regs[i]]}"
                    new = f"gt_fpu_from_bits(gt_u32_from_ptr({text}))"  # a pointer-typed local holding float bits
                else:
                    new = (float_text(arg["const"] & 0xFFFFFFFF) if "const" in arg else None) or f"gt_fpu_from_bits({text})"
                plan.append((file, arg, new))
        lo, hi = params_span(dfile, na)
        parts = split_top(source(dfile)[lo:hi].decode())
        if len(parts) != len(dp):
            return "unparsed declaration"
        for i in flip:
            n = re.search(r"([A-Za-z_]\w*)\s*$", parts[i])
            words = re.findall(r"[A-Za-z_]\w*", parts[i])
            named = n and (len(words) > 1 and n.group(1) not in BASE)
            parts[i] = "float" + (f" {n.group(1)}" if named else "")
        ed.add(dfile, lo, hi, ", ".join(x.strip() for x in parts))
        for file, arg, new in plan:
            ed.add(file, arg["a"], arg["b"], new)
            if "gt_fpu_from_bits" in new:
                self.need_fpu.add(file)
        return None

    def plan_rebuild(self, ed, dfile, na, decl, cp, t, sites):
        """A declaration whose parameter classes do not line up with the callee's at all: every argument comes
        from the bytes, or from the argument in the same place of its class. Returns None when planned, else why."""
        dp = decl["p"]
        if any(p["s"] == 8 and p["c"] != "ptr" for p in cp + dp) or [] in slots(cp):
            return "stack or 64-bit parameter"
        need = self.w.reads(t)
        last = max((i for i, s in enumerate(slots(cp)) if need >> s[0] & 1), default=-1)
        cp = cp[:last + 1]
        plan = []
        for file, call in sites:
            d = self.main_def(file)
            if d is None or not d["ba"] <= call["a"] < d["bb"]:
                return f"{file}:{call['line']}: call outside the file's function"
            same = {}
            for cls in (True, False):
                same[cls] = [a for a, p in zip(call["args"], dp) if (p["c"] == "float") == cls]
            seen = Counter()
            args, kept = [], []
            for p, s in zip(cp, slots(cp)):
                fl = p["c"] == "float"
                k = seen[fl]
                seen[fl] += 1
                old = same[fl][k] if k < len(same[fl]) else None
                v, why = self.pair(file, call, t, s[0])
                e = None
                if why is None and (old is None or v[0] in ("const", "param")):
                    e, why = self.expr(file, call, v, p["c"] if p["c"] != "agg" else "int")
                if e is None and old is not None and "const" not in old and "param" not in old:
                    e = convert(source(file)[old["a"]:old["b"]].decode(), old["c"], p["c"])
                    kept.append(old)
                if e is None and not need >> s[0] & 1:
                    e = "0.0f" if fl else "0"
                if e is None:
                    return f"{Path(file).name}:{call['line']} {NAMES[s[0]]}: {why}"
                args.append(e)
            for a in call["args"]:
                if a not in kept and re.search(rb"\w\s*\(|=|\+\+|--", source(file)[a["a"]:a["b"]]):
                    return f"{Path(file).name}:{call['line']}: a dropped argument has side effects"
            plan.append((file, call, args))
        lo, hi = params_span(dfile, na)
        ed.add(dfile, lo, hi, ", ".join(ctype(p) for p in cp) or "void")
        for file, call, args in plan:
            a = call["args"][0]["a"] if call["args"] else call["b"] - 1
            ed.add(file, a, call["b"] - 1, ", ".join(args))
        return None

    # -------------------------------------------------------------- upper register halves
    def plan_narrow(self, ed):
        """MIPS code extends a u8/u16 result before it returns, and callers use the whole register. x86-64 gcc
        leaves the upper bits undefined, so the definition returns 32 bits and extends in the return."""
        n = 0
        for a, (file, d) in sorted(self.w.def_of.items()):
            r = d["r"]
            if a in self.w.imports or r["c"] != "int" or r["s"] >= 4 or not self.pick(a):
                continue
            wide, cast = "s32" if ctype(r).startswith("s") else "u32", ctype(r)
            self.set_ret(ed, file, d["a"], d["na"], wide)
            if d.get("proto"):
                self.set_ret(ed, d["proto"]["file"], d["proto"]["a"], d["proto"]["na"], wide)
            for x in d["rets"]:
                ed.add(file, x["ea"], x["ea"], f"({cast}) (")
                ed.add(file, x["eb"], x["eb"], ")")
            n += 1
        return n

    def plan_float_returns(self, ed):
        """Definitions typed as an integer whose bytes set only $f0 on the way out."""
        done = set()
        for a, (file, d) in sorted(self.w.def_of.items()):
            s = self.w.bytes["S"].get(a)
            if a in self.w.imports or ret_class(d["r"]) != "int" or not s or not s["rets"] or not self.pick(a):
                continue
            f, _p, _w = self.t.func(a, self.w.bytes["sizes"][a])
            at = {f.nodes[k][0]: k for k in range(len(f.nodes) - 1, -1, -1) if not f.nodes[k][3]}

            def made(reg):
                return any(o != "entry" and o[0] == "w" and mips._unread(f, at[o[1]], reg) for r in s["rets"] for o in r[reg])
            if not made(F0) or made(V0):
                continue
            text = source(file)
            body = text[d["ba"]:d["bb"]].decode()
            for x in d["rets"]:
                e = text[x["ea"]:x["eb"]].decode()
                m = re.fullmatch(r"gt_fpu_bits\((.*)\)", e, re.S)
                call = next((c for c in self.w.files[file]["calls"] if c["a"] == x["ea"] and c["b"] == x["eb"] and "n" in c), None)
                if e == "0":
                    new = "0.0f"
                elif m:
                    new = m.group(1)
                elif self.local_class(d, body, e) == "float" or call and ret_class(self.w.files[file]["decls"][call["n"]]["r"]) == "float":
                    continue
                else:
                    new = f"gt_fpu_from_bits({e})"
                    self.need_fpu.add(file)
                ed.add(file, x["ea"], x["eb"], new)
            self.set_ret(ed, file, d["a"], d["na"], "float")
            if d.get("proto"):
                self.set_ret(ed, d["proto"]["file"], d["proto"]["a"], d["proto"]["na"], "float")
            done.add(a)
        return done

    def plan_indirect_class(self, ed, floats):
        """Function pointer types whose result class is not the register the code reads after the call."""
        votes, uses, spans = defaultdict(set), defaultdict(list), defaultdict(set)
        names = self.typedefs()
        for a, (file, d) in sorted(self.w.def_of.items()):
            if a not in self.w.bytes["S"] or a in self.w.imports:
                continue
            cs = [x for x in self.w.files[file]["calls"] if "n" not in x and d["ba"] <= x["a"] < d["bb"]]
            if not cs:
                continue
            for c, b in self.pair_indirect(cs, self.indirect_sites(a)) or []:
                name = next((w for w in re.findall(r"\w+", c["head"]) if w in names), None)
                if name is None:
                    continue
                here = [x for x in names[name] if x[0] == file or Path(x[0]).parent == Path(file).parent] or names[name]
                key = tuple((hf, ha) for hf, ha, _hb in here)
                read = 0 if b[5] else self.w.bytes["S"][a]["used"][b[0]][0]
                if a in floats and (b[5] or self.w.bytes["S"][a]["used"][b[0]][1] >> F0 & 1):
                    read |= 1 << F0
                votes[key].add((read >> F0 & 1, read >> V0 & 1))
                uses[key].append((file, c))
        n = Counter()
        for key, v in votes.items():
            cls = ret_class(uses[key][0][1]["fn"]["r"])
            v = v - {(0, 0)}
            want = "float" if v == {(1, 0)} else "int" if v == {(0, 1)} else None
            if want is None or cls == "void" or cls == want:
                n["mixed"] += want is None and bool(v) and len(v) > 1
                continue
            for hf, ha in key:
                src = source(hf)
                s = src.rindex(b"typedef", 0, ha) + 7
                e = src.index(b"(", s)
                ed.add(hf, s, e, " float " if want == "float" else " u32 ")
            for file, c in uses[key]:
                if c["used"] and want == "float" and c.get("conv") != "float" and not source(file)[:c["a"]].endswith(b"(float) "):
                    ed.add(file, c["a"], c["a"], "gt_fpu_bits(")
                    ed.add(file, c["b"], c["b"], ")")
                    self.need_fpu.add(file)
                elif c["used"] and want == "int" and c.get("conv") == "float":
                    ed.add(file, c["a"], c["a"], "gt_fpu_from_bits(")
                    ed.add(file, c["b"], c["b"], ")")
                    self.need_fpu.add(file)
            n[want] += 1
            self.changed = getattr(self, "changed", []) + [(want, cls, uses[key][0][0], uses[key][0][1])]
        return n

    def plan_stack_pointers(self, ed):
        """An int argument on the x86-64 stack (the seventh and later integers) leaves its upper half unset, so
        where the callee takes a pointer the declaration does too."""
        n = 0
        for (dfile, na), (name, decl, t, sites) in sorted(self.decl_groups().items()):
            if decl["p"] is None:
                continue
            ci = native_seq(self.callee_params(t))[0]
            di = [i for i, p in enumerate(decl["p"]) if p["c"] != "float"]
            flip = [i for k, i in enumerate(di) if 6 <= k < len(ci) and decl["p"][i]["c"] == "int" and decl["p"][i]["s"] == 4 and ci[k]["c"] == "ptr"]
            if not flip:
                continue
            lo, hi = params_span(dfile, na)
            parts = split_top(source(dfile)[lo:hi].decode())
            for i in flip:
                parts[i] = "void *"
            ed.add(dfile, lo, hi, ", ".join(x.strip() for x in parts))
            for file, c in sites:
                for i in flip:
                    ed.add(file, c["args"][i]["a"], c["args"][i]["a"], "gt_ptr_from_u32(")
                    ed.add(file, c["args"][i]["b"], c["args"][i]["b"], ")")
            n += 1
        return n

    # -------------------------------------------------------------- calls through pointers
    def typedefs(self):
        """Function pointer typedefs: name -> [(file, span of the parameter list, its text)]."""
        out = defaultdict(list)
        pat = re.compile(rb"typedef\s[^;(]*\(\s*\*\s*(\w+)\s*\)\s*\(([^;]*)\)\s*;")
        folders = {str(Path(f).parent) for f in self.w.files}
        files = [str(p.relative_to(ROOT)) for d in sorted(folders) for p in sorted((ROOT / d).glob("*.h"))] + list(self.w.files)
        for f in files:
            for m in pat.finditer(source(f)):
                out[m.group(1).decode()].append((f, m.start(2), m.end(2)))
        return out

    def indirect_sites(self, a):
        """Calls and jumps through registers, in address order: [(pc, node, slot, {reg: origins}, set mask, tail)]."""
        b = self.w.bytes
        f, _p, _w = self.t.func(a, b["sizes"][a])
        s, slot = b["S"][a], b["slot"].get(a, {})
        seen = {pc: o for pc, _k, t, o in s["calls"] if t is None}
        out = [(c[2], i, slot.get(c[2]), seen[c[2]], s["set"][c[2]], False) for i, c in f.calls if c[1] is None and c[2] in seen]
        ends = {pc: o for pc, t, o in s["tails"] if t is None}
        out += [(f.nodes[i][0], i, slot.get(f.nodes[i][0] - 4), ends[f.nodes[i][0]], s["set"][f.nodes[i][0]], True)
                for i, e in enumerate(f.ends) if e == "itail" and f.nodes[i][0] in ends]
        return sorted(out, key=lambda x: x[0])

    def plan_indirect(self, ed):
        """Calls through pointers pass every register that holds a value there and that some implementation of
        the vtable slot reads, or that is set for nothing but the call."""
        reads = mips.slot_reads(self.w.bytes["impl"], self.w.bytes["reads"])
        ptr_at = defaultdict(int)  # slot -> registers some implementation takes as a pointer
        for k, fs in self.w.bytes["impl"].items():
            for t in fs:
                if t in self.w.def_of:
                    p = self.w.def_of[t][1]["p"]
                    ptr_at[k] |= sum(1 << s[0] for x, s in zip(p, slots(p)) if x["c"] == "ptr" and s)
        names = self.typedefs()
        groups = defaultdict(list)
        done = Counter()
        for file in sorted(self.w.files):
            a, d = self.addr_of_file.get(file), self.main_def(file)
            if d is None or self.w.manifest.get(a) != file or a not in self.w.bytes["S"]:
                continue
            cs = [c for c in self.w.files[file]["calls"] if "n" not in c and d["ba"] <= c["a"] < d["bb"]]
            bs = self.indirect_sites(a)
            if not cs and not bs:
                continue
            pairs = self.pair_indirect(cs, bs)
            if pairs is None:
                self.manual.append(("indirect-sites", a, file, d["n"], f"{len(cs)} C calls, {len(bs)} byte sites", [file]))
                continue
            declared = mask(d["p"]) | sum(1 << r for r, _n, _c in self.new_params.get(file, (None, [], None))[1])
            for c, (pc, node, k, o, sets, tail) in pairs:
                want = reads.get(k, 0) if k is not None else mips.ARG_MASK
                hard = sets
                for r in ARGS:
                    if o[r] == mips.ENTRY and declared >> r & 1 and want >> r & 1 and r not in (10, 11):
                        hard |= 1 << r
                soft = sum(1 << r for r in ARGS if k is not None and want >> r & 1 and r not in (10, 11) and not hard >> r & 1
                           and all(x != "entry" and x[0] == "w" for x in o[r]))
                cast = re.match(r"\(+\s*\w+[\s*]*\(\s*\*\s*\)\s*\(([^()]*)\)", c["head"])
                if cast and source(file)[c["a"]:].startswith(c["head"][:cast.end()].encode()):  # the type is spelled in a cast
                    here = [(file, c["a"] + cast.start(1), c["a"] + cast.end(1))]
                    groups[("cast", here[0])].append((file, c, node, k, hard, soft, tail, a, here))
                    continue
                words = re.findall(r"\w+", c["head"])
                name = next((w for w in words if w in names), None)
                if name is None and len(words) == 1:  # a local holding the function
                    m = re.search(rf"\b(\w+)\s+{words[0]}\s*[=;]", source(file)[d["ba"]:d["bb"]].decode())
                    name = m and m.group(1) if m and m.group(1) in names else None
                if name is None or c["fn"]["p"] is None:
                    groups[(file, c["a"])].append((file, c, node, k, hard, soft, tail, a, None))
                    continue
                here = [x for x in names[name] if x[0] == file or Path(x[0]).parent == Path(file).parent] or names[name]
                groups[(name, here[0])].append((file, c, node, k, hard, soft, tail, a, here))
        for key, sites in sorted(groups.items(), key=str):
            if not any(self.pick(s[7]) for s in sites):
                continue
            p = sites[0][1]["fn"]["p"]
            have = p if p is not None else sites[0][1]["args"]
            ni, nf = len(native_seq(have)[0]), len(native_seq(have)[1])
            if any(x["s"] == 8 and x["c"] == "int" for x in have):
                continue
            top = lambda regs, m: max((i + 1 for i, r in enumerate(regs) if m >> r & 1), default=0)
            hard, soft = 0, 0
            for s in sites:
                hard |= s[4]
                soft |= s[5]
            wi, wf = max(top(INT_ARGS, hard), top(INT_ARGS, soft)), max(top(FLT_ARGS, hard), top(FLT_ARGS, soft))
            add = INT_ARGS[ni:wi] + FLT_ARGS[nf:wf]
            if not add:
                continue
            types = {}
            for r in add:
                ptr = any(s[3] is not None and ptr_at[s[3]] >> r & 1 for s in sites)
                types[r] = "float" if r >= F0 else "ptr" if ptr else "int"
            plans, weak, fails = [], [], []
            for file, c, node, k, h, so, tail, a, here in sites:
                args = []
                for r in add:
                    size = self.w.bytes["sizes"][a]
                    v = self.t.value(a, size, node, r, own=tail)
                    e, why = (None, "unset") if v[0] == "garbage" or not (h | so) >> r & 1 else self.expr(file, dict(c, node=node), v, types[r])
                    if e is None:
                        if h >> r & 1:
                            fails.append(f"{Path(file).name}:{c['line']} {NAMES[r]}: {why}")
                        elif so >> r & 1:
                            weak.append(f"{Path(file).name}:{c['line']} {NAMES[r]}: {why}")
                        e = "0.0f" if types[r] == "float" else "0"
                    args.append(e)
                plans.append((file, c, args))
            # registers after the last one some site can really pass are dropped again
            real = [any(pl[2][j] not in ("0", "0.0f") or s[4] >> r & 1 for pl, s in zip(plans, sites)) for j, r in enumerate(add)]
            keep = [j for j, r in enumerate(add) if any(real[x] and (add[x] >= F0) == (r >= F0) for x in range(j, len(add)))]
            files = [s[0] for s in sites]
            if weak:
                self.manual.append(("indirect-weak", sites[0][7], files[0], str(key[0]), " | ".join(weak[:6]), files))
            if fails:
                self.manual.append(("indirect", sites[0][7], files[0], str(key[0]), " | ".join(fails[:6]), files))
                continue
            if not keep:
                continue
            here = sites[0][8]
            if here is None and p is not None:
                self.manual.append(("indirect", sites[0][7], files[0], sites[0][1]["head"][:40], "no typedef to extend", files))
                continue
            spell = {"ptr": "void *", "int": "u32", "float": "float"}
            if here is not None:
                for hf, ha, hb in {x for s in sites for x in s[8]}:
                    cur = source(hf)[ha:hb].decode().strip()
                    text = ", ".join(spell[types[add[j]]] for j in keep)
                    ed.add(hf, ha, hb, text) if cur in ("", "void") else ed.add(hf, hb, hb, ", " + text)
            for file, c, args in plans:
                end = c["b"] - 1
                ed.add(file, end, end, (", " if c["args"] else "") + ", ".join(args[j] for j in keep))
                done["indirect calls"] += 1
            done["typedefs"] += 1
        return done

    @staticmethod
    def pair_indirect(cs, bs):
        """C calls through pointers next to their byte sites: in order when the counts agree and the slots
        named in the C agree with the bytes, else by slot."""
        def slot(c):
            m = re.findall(r"->\w*?_([0-9a-f]+)\)*$", c["head"].strip())
            return int(m[-1], 16) if m else None
        if len(cs) == len(bs) and all(slot(c) is None or b[2] is None or slot(c) == b[2] for c, b in zip(cs, bs)):
            return list(zip(cs, bs))
        out = []
        for c in cs:
            k = slot(c)
            same = [b for b in bs if b[2] == k]
            if k is None or not same or len({(tuple(sorted((r, tuple(sorted(map(str, x)))) for r, x in b[3].items())), b[4]) for b in same}) != 1 \
                    and [slot(x) for x in cs].count(k) != len(same):
                return None
            twins = [x for x in cs if slot(x) == k]
            out.append((c, same[twins.index(c)] if len(twins) == len(same) else same[0]))
        return out

    def add_fpu_includes(self, ed):
        for file in self.need_fpu:
            src = source(file).decode(errors="replace")
            if "gt_fpu.h" not in src and "gt_fpu.h" not in self.folder_text(str(Path(file).parent)):
                at = [m.end() for m in re.finditer(r'^#include .*\n', src, re.M)]
                if at:
                    at = len(src[:at[-1]].encode())
                    ed.add(file, at, at, '#include "../include/gt_fpu.h"\n')

    # -------------------------------------------------------------- verification
    def verify(self):
        """Constants and forwarded parameters already passed, against the bytes."""
        out = []
        for file, fx in self.w.files.items():
            a, d = self.addr_of_file.get(file), None
            if a is None or self.w.manifest.get(a) != file or not self.pick(a):
                continue
            d = self.main_def(file)
            if d is None:
                continue
            regs = slots(d["p"])
            for c in fx["calls"]:
                if "n" not in c or not d["ba"] <= c["a"] < d["bb"]:
                    continue
                t = self.w.callee(c["n"])
                if t is None:
                    continue
                need = self.w.reads(t)
                for i, (arg, s) in enumerate(zip(c["args"], slots([dict(x, c=y["c"], s=y["s"]) for x, y in
                                                                    zip(c["args"], (fx["decls"][c["n"]]["p"] or c["args"]) + c["args"][len(fx["decls"][c["n"]]["p"] or c["args"]):])]))):
                    if len(s) != 1 or not need >> s[0] & 1:
                        continue
                    vals = set(self.reg_values(a, t, s[0]))
                    if not vals:
                        continue
                    if "const" in arg:
                        ok = any(v[0] != "const" or v[1] == arg["const"] & 0xFFFFFFFF for v in vals)
                    elif "param" in arg and not d["p"][arg["param"]]["w"] and regs[arg["param"]]:
                        ok = any(v[0] not in ("param", "const", "load", "add", "sp") or v == ("param", regs[arg["param"]][0]) for v in vals)
                    else:
                        ok = any(v[0] != "param" for v in vals) or re.fullmatch(rb"[\w.]+", source(file)[arg["a"]:arg["b"]])
                    if not ok:
                        out.append((a, file, c["line"], c["n"], i, source(file)[arg["a"]:arg["b"]].decode(errors="replace"),
                                    NAMES[s[0]], sorted(map(str, vals))))
        return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("mode", choices=["returns", "fix", "widths", "verify"])
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--only")
    ap.add_argument("--reached", action="store_true")
    ap.add_argument("--keep-narrow", action="store_true", help="widths: leave u8/u16 results alone")
    args = ap.parse_args()
    u = Unify({int(x, 16) for x in args.only.split(",")} if args.only else None, args.reached)
    if args.mode == "verify":
        rows = u.verify()
        with open(LANE / "verify.tsv", "w") as f:
            for r in rows:
                f.write(f"0x{r[0]:08x}\t{'R' if r[0] in u.w.reached else '-'}\t" + "\t".join(map(str, r[1:])) + "\n")
        print(len(rows), "arguments differ from the bytes;", sum(r[0] in u.w.reached for r in rows), "in reached functions")
        return
    ed = Edits()
    if args.mode == "widths":
        floats = u.plan_float_returns(ed)
        print("float results:", len(floats), "pointer types:", u.plan_indirect_class(ed, floats))
        print("narrow results widened:", 0 if args.keep_narrow else u.plan_narrow(ed), "stack pointers:", u.plan_stack_pointers(ed), "files:", len(ed.by_file))
        u.add_fpu_includes(ed)
        if args.apply:
            print("\n".join(ed.apply()))
        return
    if args.mode == "returns":
        n = u.plan_returns(ed)
        print("definitions given a return value:", n)
        if not n:
            n = u.plan_void(ed)
            print("definitions made void:", n)
        if not n:
            n = u.plan_result_class(ed)
            print("declarations made float:", n)
            u.add_fpu_includes(ed)
        if not n:
            n = u.plan_wide_result(ed)
            print("declarations made 64 bits wide:", n)
        if not n:  # declarations follow the definitions, so only once those are settled
            print("declarations:", dict(u.plan_decl_returns(ed)))
        report(u, "returns_manual.tsv")
        if args.apply:
            print("\n".join(ed.apply()))
        return
    n = 0
    for file in sorted(u.w.files):
        a = u.addr_of_file.get(file)
        if a is not None and u.pick(a):
            n += bool(u.plan_def(file, ed))
    done = u.plan_calls(ed)
    done.update(u.plan_indirect(ed))
    u.finish_defs(ed, u.used)
    u.add_fpu_includes(ed)
    print(f"definitions extended: {n}; {dict(done)}; files edited: {len(ed.by_file)}")
    report(u, "unify_manual.tsv")
    if args.apply:
        print("\n".join(ed.apply()))


def report(u, name):
    with open(LANE / name, "w") as f:
        for kind, t, dfile, name, why, files in u.manual:
            r = any(u.addr_of_file.get(x) in u.w.reached for x in files)
            f.write(f"{kind}\t{'R' if r else '-'}\t0x{t:08x}\t{dfile}\t{name}\t{why}\n")
    print("manual:", Counter((m[0], any(u.addr_of_file.get(x) in u.w.reached for x in m[5])) for m in u.manual))


if __name__ == "__main__":
    main()
