#!/usr/bin/env python3
"""Argument registers the EBOOT function reads, and the C definitions and calls that drop them.

Live-in covers a0-a3, t0-t3 and f12-f19: registers read on some path before they are
written. A direct call or tail jump reads what its callee's live-in says; for the
sprintf/snprintf family that is what the format consumes, including 64-bit pairs and
their alignment. Indirect calls (jalr) count as reading nothing; argument registers
still holding the untouched entry value at a jalr/tail are listed separately. Stack
arguments are loads from the caller area at entry_sp+16.

Compared with the C definitions/calls in `gt-ptr32 facts`:
  def: register/stack arguments the bytes read that C parameters do not supply,
       parameters only cast to (void), parameters the bytes never read;
  call: call arguments that do not fill the callee's live-in registers/stack slots.

Usage: tools/native/live_args.py [--facts PATH] [--out TSV] [--only ADDR,...]
       [--cache PATH] [--show-passthrough] [--all]
"""
import argparse, json, pickle, re, struct, sys
from collections import defaultdict, deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mips_abi as m

ROOT = m.ROOT
INT = [4, 5, 6, 7, 8, 9, 10, 11]          # a0-a3, t0-t3
FLT = m.FLT_ARGS                          # f12-f19 (bits 44..51)
ARGS = INT + FLT
ARG_MASK = sum(1 << r for r in ARGS)
CLOBBER = m.CLOBBER & ARG_MASK
REG_NAMES = {**{r: n for r, n in zip(INT, ("a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3"))},
             **{r: f"f{12 + i}" for i, r in enumerate(FLT)}}
FORMAT_FUNCS = {0x333640: 1, 0x33367c: 2, 0x3775d8: 1, 0x377660: 2}
POINTER_FORMATS = {0x3775d8, 0x377660}  # scanf-like: a conversion consumes one pointer word
CONV = re.compile(rb"%(?:%|[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(hh|h|ll|l|L|q)?([diouxXcCsSpeEfgGn]))")


def sext(v):
    return v - 0x10000 if v & 0x8000 else v


def reg_names(mask):
    return ",".join(REG_NAMES[r] for r in ARGS if mask >> r & 1) or "-"


def stack_names(slots):
    if isinstance(slots, int):
        return ",".join(str(i) for i in range(slots.bit_length()) if slots >> i & 1) or "-"
    return ",".join(str(i) for i in sorted(slots)) or "-"


class Strings:
    def __init__(self, path=ROOT / "build/EBOOT.dec.BIN"):
        self.d = Path(path).read_bytes()
        phoff = struct.unpack_from("<I", self.d, 28)[0]
        phent = struct.unpack_from("<H", self.d, 42)[0]
        phnum = struct.unpack_from("<H", self.d, 44)[0]
        self.segs = []
        for i in range(phnum):
            p = struct.unpack_from("<8I", self.d, phoff + phent * i)
            if p[0] == 1 and p[4]:
                self.segs.append((p[2], p[1], p[4]))

    def get(self, addr):
        for va, off, size in self.segs:
            if va <= addr < va + size:
                a = off + addr - va
                end = self.d.find(b"\0", a)
                return self.d[a:end] if end >= 0 else None
        return None


def format_positions(fmt, first, pointer_only=False):
    """Set of argument word positions (0=a0, then a1..t3, 8=first stack word) a format consumes."""
    out, at = set(), first
    for match in CONV.finditer(fmt):
        if match.group(0) == b"%%":
            continue
        if pointer_only:
            out.add(at); at += 1
            continue
        if match.group(1) == b"*":
            out.add(at); at += 1
        if match.group(2) == b"*":
            out.add(at); at += 1
        wide = match.group(4) in b"eEfgG" or match.group(3) in (b"ll", b"q", b"L")
        if wide:
            at += at & 1
            out.add(at); out.add(at + 1); at += 2
        else:
            out.add(at); at += 1
    return out


def arg_slots(types):
    """Register mask and stack word slots of argument (char,size) pairs, MIPS EABI."""
    gi = fi = cur = 0
    regs, stack = 0, set()
    for c, size in types:
        if c == "float" and size == 4:
            if fi < 8:
                regs |= 1 << FLT[fi]; fi += 1
            else:
                stack.add(cur); cur += 1
        elif size == 8 and c in ("int", "float"):
            if gi < 8:
                gi += gi & 1
                if gi + 1 < 8:
                    regs |= (1 << INT[gi]) | (1 << INT[gi + 1]); gi += 2
                else:
                    gi = 8; cur += cur & 1
                    stack |= {cur, cur + 1}; cur += 2
            else:
                cur += cur & 1
                stack |= {cur, cur + 1}; cur += 2
        else:
            if gi < 8:
                regs |= 1 << INT[gi]; gi += 1
            else:
                stack.add(cur); cur += 1
    return regs, stack


def param_slots(params):
    """Per-parameter (register mask, stack slots)."""
    gi = fi = cur = 0
    out = []
    for p in params:
        c, size = p.get("c", "int"), p.get("s", 4)
        regs, stack = 0, set()
        if c == "float" and size == 4:
            if fi < 8:
                regs |= 1 << FLT[fi]; fi += 1
            else:
                stack.add(cur); cur += 1
        elif size == 8 and c in ("int", "float"):
            if gi < 8:
                gi += gi & 1
                if gi + 1 < 8:
                    regs |= (1 << INT[gi]) | (1 << INT[gi + 1]); gi += 2
                else:
                    gi = 8; cur += cur & 1
                    stack |= {cur, cur + 1}; cur += 2
            else:
                cur += cur & 1
                stack |= {cur, cur + 1}; cur += 2
        else:
            if gi < 8:
                regs |= 1 << INT[gi]; gi += 1
            else:
                stack.add(cur); cur += 1
        out.append((regs, stack))
    return out


def functions(eb):
    funcs = {}
    for line in open(ROOT / "decomp/functions.jsonl"):
        d = json.loads(line)
        if int(d.get("size") or 0) > 0:
            funcs[int(d["addr"], 16)] = int(d["size"])
    manifest = {int(x.split("\t")[0], 16) for x in open(ROOT / "config/link_manifest.tsv") if x.startswith("0x")}
    starts = sorted(manifest | set(funcs))
    for a, b in zip(starts, starts[1:]):
        if a not in funcs and any(lo <= a and b <= hi for lo, hi, _off in eb.text):
            funcs[a] = b - a
    return funcs


def _transfer(node, st, wordmap):
    pc, _r, _w, call = node
    if call is not None:
        return st
    w = wordmap.get(pc)
    if w is None:
        return st
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    fn = w & 63
    imm = sext(w & 0xFFFF)
    out = dict(st)
    if op == 15:
        out[rt] = (imm & 0xFFFF) << 16
    elif op in (8, 9):
        if rs == 0:
            out[rt] = imm & 0xFFFFFFFF
        elif rs in st:
            out[rt] = (st[rs] + imm) & 0xFFFFFFFF
        else:
            out.pop(rt, None)
    elif op == 13:
        if rs in st:
            out[rt] = st[rs] | (w & 0xFFFF)
        else:
            out.pop(rt, None)
    elif op == 0 and fn in (0x21, 0x25):      # addu / or: move when one side is zero
        if rt == 0 and rs in st:
            out[rd] = st[rs]
        elif rs == 0 and rt in st:
            out[rd] = st[rt]
        elif rs == 0 and rt == 0:
            out[rd] = 0
        else:
            out.pop(rd, None)
    elif op == 0 and fn == 0 and (w >> 6) & 31 == 0:  # nop
        pass
    else:
        wr = m.decode(w)[1] & ~1 & ~(1 << 31)
        for reg in range(32):
            if wr >> reg & 1:
                out.pop(reg, None)
    return out


def call_constant_states(f, wordmap):
    n = len(f.nodes)
    if not n:
        return []
    states = [None] * n
    states[0] = {}
    work = deque([0])
    inq = {0}
    while work:
        i = work.popleft(); inq.discard(i)
        out = _transfer(f.nodes[i], states[i], wordmap)
        for s in f.succ[i]:
            cur = states[s]
            if cur is None:
                ns = dict(out)
            else:
                ns = {k: v for k, v in cur.items() if k in out and out[k] == v}
            if cur is None or ns != cur:
                states[s] = ns
                if s not in inq:
                    inq.add(s); work.append(s)
    return states


def fmt_from_bytes(states, node, target, cstr):
    idx = FORMAT_FUNCS[target]
    val = states[node].get(INT[idx]) if states[node] else None
    return cstr.get(val) if val is not None else None


def stack_analysis(f, wordmap):
    """(live-in stack word slots, loads per node, stores per node) relative to entry_sp+16."""
    n = len(f.nodes)
    stored_regs = set()
    for w in wordmap.values():
        op, rt = w >> 26, (w >> 16) & 31
        if op in (40, 41, 42, 43, 44, 45, 46, 56, 57, 58, 61, 62):
            stored_regs.add(rt)
    sp = [None] * n
    unset = object()
    sp = [unset] * n
    sp[0] = 0
    loads, stores = [0] * n, [0] * n
    work = deque([0])
    inq = {0}
    while work:
        i = work.popleft(); inq.discard(i)
        pc, _r, _w, call = f.nodes[i]
        cur = sp[i]
        out = cur
        if call is None:
            w = wordmap.get(pc)
            if w is not None:
                op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
                imm = sext(w & 0xFFFF)
                if rs == 29 and cur is not None:
                    eff = cur + imm
                    if eff >= 16:
                        slot = 1 << ((eff - 16) // 4)
                        if op in (32, 33, 34, 35, 36, 37, 38, 48, 49):
                            # a saved-register restore in an epilogue fragment is not a stack argument
                            if rt in (16, 17, 18, 19, 20, 21, 22, 23, 31) and rt not in stored_regs:
                                pass
                            else:
                                loads[i] |= slot
                        elif op in (40, 41, 42, 43, 44, 45, 46, 56, 57, 58, 61, 62):
                            stores[i] |= slot
                if m.decode(w)[1] >> 29 & 1:
                    if op in (8, 9) and rs == 29 and rt == 29:
                        out = None if cur is None else cur + imm
                    else:
                        out = None
        for s in f.succ[i]:
            if sp[s] is unset:
                sp[s] = out
                if s not in inq:
                    inq.add(s); work.append(s)
            elif sp[s] != out and sp[s] is not None:
                sp[s] = None
                if s not in inq:
                    inq.add(s); work.append(s)
    live = [0] * n
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            out = 0
            for s in f.succ[i]:
                out |= live[s]
            v = loads[i] | (out & ~stores[i])
            if v != live[i]:
                live[i] = v; changed = True
    return (live[0] if n else 0), loads, stores


def analyze(eb, cache):
    if cache and Path(cache).exists() and Path(cache).stat().st_mtime >= Path(__file__).stat().st_mtime:
        with open(cache, "rb") as fh:
            return pickle.load(fh)
    cstr = Strings()
    funcs = functions(eb)
    F = {}
    wordmaps = {}
    for a, size in sorted(funcs.items()):
        f = m.Func(a, size, eb)
        F[a] = f
        ws = eb.words(a, a + size)
        wordmaps[a] = dict(zip(range(a, a + size, 4), ws))
    # format use at each call site of a format function (bytes constants)
    fmt_regs = defaultdict(int)
    fmt_stack = defaultdict(set)
    unknown_fmt = []
    for a, f in F.items():
        sites = [(i, n[3]) for i, n in enumerate(f.nodes) if n[3] and n[3][1] in FORMAT_FUNCS]
        if not sites:
            continue
        states = call_constant_states(f, wordmaps[a])
        for i, call in sites:
            kind, target, site = call
            fmt = fmt_from_bytes(states, i, target, cstr)
            if fmt is None:
                unknown_fmt.append((a, site, target))
                continue
            pos = format_positions(fmt, FORMAT_FUNCS[target] + 1, target in POINTER_FORMATS)
            regs = 0
            st = set()
            for p in pos:
                if p < 8:
                    regs |= 1 << INT[p]
                else:
                    st.add(p - 8)
            fmt_regs[site] |= regs
            fmt_stack[site] |= st
    # callers and callee graph
    callers = defaultdict(set)
    for a, f in F.items():
        for _i, c in f.calls:
            t = c[1]
            if t in F:
                callers[t].add(a)
        for _i, t in f.tails:
            if t in F:
                callers[t].add(a)
    takes = {a: m.TAKES.get(a, (ARG_MASK,))[0] for a in F}

    def live_in(f, reads):
        n = len(f.nodes)
        if not n:
            return 0
        live, gen, kill = [0] * n, [0] * n, [0] * n
        for i, (_pc, r, w, call) in enumerate(f.nodes):
            if call:
                grand = 0
                t = call[1]
                if t is not None:
                    grand = reads.get(t, 0) | fmt_regs.get(call[2], 0) if t in FORMAT_FUNCS else reads.get(t, 0)
                gen[i], kill[i] = grand & ARG_MASK, CLOBBER
            else:
                gen[i], kill[i] = r & ARG_MASK, w & ARG_MASK
            e = f.ends[i]
            if isinstance(e, tuple):
                t = e[1]
                if t is not None:
                    gen[i] |= reads.get(t, 0) & ARG_MASK & ~kill[i]
        changed = True
        while changed:
            changed = False
            for i in range(n - 1, -1, -1):
                out = 0
                for s in f.succ[i]:
                    out |= live[s]
                v = gen[i] | (out & ~kill[i])
                if v != live[i]:
                    live[i] = v; changed = True
        return live[0]

    reads = {a: 0 for a in F}
    queue = deque(F.keys())
    inq = set(F.keys())
    while queue:
        a = queue.popleft(); inq.discard(a)
        new = live_in(F[a], reads) & takes[a]
        if new != reads[a]:
            reads[a] = new
            for c in callers[a]:
                if c not in inq:
                    inq.add(c); queue.append(c)
    # stack live-in and indirect pass-through listing
    stack_live = {}
    passthrough = defaultdict(list)
    for a, f in F.items():
        sl, _l, _s = stack_analysis(f, wordmaps[a])
        stack_live[a] = sl
        ins = m.origins(f)
        if ins is None:
            continue
        for i, n in enumerate(f.nodes):
            pc, _r, _w, call = n
            if call and call[1] is None and ins[i] is not None:
                mask = sum(1 << r for r in ARGS if r in ins[i] and ins[i][r] == m.ENTRY)
                if mask:
                    passthrough[a].append((pc, mask, "jalr"))
        for i, e in enumerate(f.ends):
            if (e == "itail" or (isinstance(e, tuple) and e[1] is None)) and ins[i] is not None:
                st = m._after(f, i, ins[i])
                mask = sum(1 << r for r in ARGS if r in st and st[r] == m.ENTRY)
                if mask:
                    passthrough[a].append((f.nodes[i][0], mask, "tail"))
    data = dict(reads=reads, stack_live=stack_live, passthrough=dict(passthrough),
                unknown_fmt=unknown_fmt, sizes=funcs)
    if cache:
        Path(cache).parent.mkdir(parents=True, exist_ok=True)
        with open(cache, "wb") as fh:
            pickle.dump(data, fh, protocol=4)
    return data


def load_facts(path):
    facts = {}
    for line in open(path):
        try:
            d = json.loads(line)
        except Exception:
            continue
        facts[d.get("file")] = d
    manifest = {}
    for line in open(ROOT / "config/link_manifest.tsv"):
        if line.startswith("0x"):
            addr, src = line.rstrip("\n").split("\t")[:2]
            manifest[int(addr, 16)] = src
    def_of, sym_addr = {}, {}
    addr_re = re.compile(r"_([0-9a-fA-F]{8})$")
    for addr, src in manifest.items():
        fx = facts.get(src)
        if not fx:
            continue
        pub = [d for d in fx.get("defs", []) if not d.get("static")]
        if not pub:
            continue
        exact = [d for d in pub if (mm := addr_re.search(d["n"])) and int(mm.group(1), 16) == addr]
        d = exact[0] if len(exact) == 1 else (pub[0] if len(pub) == 1 else
            next((x for x in pub if x["n"] == Path(src).stem), pub[-1]))
        def_of[addr] = (src, d, fx)
        sym_addr[d["n"]] = addr
    return facts, manifest, def_of, sym_addr


def callee_addr(name, sym_addr):
    if name in sym_addr:
        return sym_addr[name]
    mm = re.search(r"_([0-9a-fA-F]{8})$", name)
    return int(mm.group(1), 16) if mm else None


def format_from_c(call, text, cstr):
    idx = FORMAT_FUNCS.get(callee_addr(call["n"], {}))
    return idx


def resolve_format_arg(call, idx, text, cstr):
    args = call.get("args") or []
    if idx >= len(args):
        return None
    a = args[idx]
    expr = text[a["a"]:a["b"]].strip()
    lit = re.fullmatch(r'"((?:[^"\\]|\\.)*)"', expr)
    if lit:
        try:
            return bytes(lit.group(1), "utf-8").decode("unicode_escape").encode("latin1")
        except Exception:
            return lit.group(1).encode()
    mm = re.search(r"_([0-9a-fA-F]{8})(?![0-9a-fA-F])", expr)
    if mm:
        return cstr.get(int(mm.group(1), 16))
    mm = re.fullmatch(r"\(?\s*0x([0-9a-fA-F]+)\s*\)?", expr)
    if mm:
        return cstr.get(int(mm.group(1), 16))
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--facts", default=str(ROOT / "work/lanes/pathsb/abi/facts.jsonl"))
    ap.add_argument("--source-dir", default="")
    ap.add_argument("--out", default=None)
    ap.add_argument("--cache", default=str(ROOT / "work/lanes/pathsb/abi/live_args.pkl"))
    ap.add_argument("--only", default="")
    ap.add_argument("--show-passthrough", action="store_true")
    ap.add_argument("--all", action="store_true", help="also list extra/unused parameters")
    ap.add_argument("--selftest", action="store_true")
    args = ap.parse_args()
    only = {int(x, 16) for x in args.only.split(",") if x}
    eb = m.Eboot()
    data = analyze(eb, args.cache)
    reads, stack_live, passthrough = data["reads"], data["stack_live"], data["passthrough"]
    cstr = Strings()
    _facts, manifest, def_of, sym_addr = load_facts(args.facts)
    texts = {}

    def source(path):
        if path not in texts:
            base = Path(args.source_dir) if args.source_dir else ROOT
            texts[path] = (base / path).read_text(errors="replace")
        return texts[path]

    rows = []
    counts = defaultdict(int)
    for addr, (src, d, fx) in sorted(def_of.items()):
        if only and addr not in only:
            continue
        params = d.get("p") or []
        pslots = param_slots(params)
        have_regs = 0
        have_stack = set()
        for regs, st in pslots:
            have_regs |= regs; have_stack |= st
        need_regs = reads.get(addr, 0) & ARG_MASK
        need_stack = stack_live.get(addr, 0)
        missing_regs = need_regs & ~have_regs
        missing_stack = [i for i in range(need_stack.bit_length()) if need_stack >> i & 1 and i not in have_stack]
        extra, unused = [], []
        for pi, (p, (regs, st)) in enumerate(zip(params, pslots)):
            if p.get("u", 0) == 0:
                unused.append(p.get("n") or str(pi))
            elif not (regs & need_regs) and not (st & set(i for i in range(need_stack.bit_length()) if need_stack >> i & 1)):
                # a parameter whose register/stack slots no path reads
                if not (missing_regs or missing_stack):
                    extra.append(p.get("n") or str(pi))
        if missing_regs or missing_stack:
            counts["def_missing"] += 1
            rows.append(("def", addr, src, d["n"], reg_names(need_regs), reg_names(have_regs),
                         reg_names(missing_regs), stack_names(missing_stack), "", "",
                         f"params={len(params)}"))
            if args.all and unused:
                rows.append(("def-unused", addr, src, d["n"], "", "", "", "", "", "", "unused=" + ",".join(unused)))
        elif args.all and (extra or unused):
            counts["def_extra"] += 1
            rows.append(("def-extra", addr, src, d["n"], reg_names(need_regs), reg_names(have_regs),
                         "", "", ",".join(extra), ",".join(unused), f"params={len(params)}"))
        # calls
        if not fx:
            continue
        text = source(src)
        for c in fx.get("calls", []):
            ca = callee_addr(c.get("n", ""), sym_addr)
            if ca is None or ca not in def_of:
                continue
            need_r = reads.get(ca, 0) & ARG_MASK
            need_s = stack_live.get(ca, 0)
            types = [(a.get("c", "int"), a.get("s", 4)) for a in (c.get("args") or [])]
            supplied_r, supplied_s = arg_slots(types)
            callee_fmt = FORMAT_FUNCS.get(ca)
            fmt_note = ""
            if callee_fmt is not None:
                fmt = resolve_format_arg(c, callee_fmt, text, cstr)
                if fmt is not None:
                    pos = format_positions(fmt, callee_fmt + 1, ca in POINTER_FORMATS)
                    extra_r = 0
                    extra_s = set()
                    for p in pos:
                        if p < 8:
                            extra_r |= 1 << INT[p]
                        else:
                            extra_s.add(p - 8)
                    need_r |= extra_r
                    need_s |= sum(1 << i for i in extra_s)
                    fmt_note = fmt.decode("latin1", "replace")
                else:
                    counts["call_fmt_unknown"] += 1
                    rows.append(("call-fmt-unknown", addr, src, f"{c.get('line')}:{c.get('n')}",
                                 "", "", "", "", "", "", "format argument not constant"))
                    continue
            missing_r = need_r & ~supplied_r
            need_slots = {i for i in range(need_s.bit_length()) if need_s >> i & 1}
            missing_s = sorted(need_slots - supplied_s)
            if missing_r or missing_s:
                counts["call_missing"] += 1
                rows.append(("call", addr, src, f"{c.get('line')}:{c.get('n')}",
                             f"{reg_names(need_r)} st={stack_names(need_s)}", reg_names(supplied_r),
                             reg_names(missing_r), stack_names(missing_s), "", "",
                             f"callee=0x{ca:08x}" + (f" fmt={fmt_note}" if fmt_note else "")))
    out = args.out or None
    header = ["kind", "addr", "file", "function_or_call", "bytes_live", "c_supplied",
              "missing_regs", "missing_stack", "extra_params", "unused_params", "note"]
    lines = ["\t".join(header)] + ["\t".join([r[0], f"0x{r[1]:08x}", r[2], r[3], r[4], r[5],
              r[6], r[7], r[8], r[9], r[10]]) for r in rows]
    text = "\n".join(lines) + "\n"
    if out:
        Path(out).write_text(text)
    if not out:
        sys.stdout.write(text)
    print(f"defs {len(def_of)} analyzed {len(reads)} rows {len(rows)} missing defs {counts['def_missing']} "
          f"call missing {counts['call_missing']} extra {counts['def_extra']} "
          f"unknown format calls {counts['call_fmt_unknown']} passthrough functions {len(passthrough)}", file=sys.stderr)
    if args.show_passthrough:
        for addr in sorted(passthrough):
            if only and addr not in only:
                continue
            for pc, mask, kind in passthrough[addr]:
                print(f"0x{addr:08x}\t{pc:08x}\t{kind}\t{reg_names(mask)}")
    if args.selftest:
        want = {0x29a650, 0x29a6a8, 0x2a7940, 0x2803a0}
        hits = {r[1] for r in rows if r[0] in ("def", "call") and (r[6] != "-" or r[7] != "-")}
        print("selftest", {hex(a): (a in hits) for a in sorted(want)})


if __name__ == "__main__":
    main()
