#!/usr/bin/env python3
"""Direct calls (jal, tail jumps) where the EBOOT passes an argument that our C declaration has no parameter for.

direct_args.py LINK_DIR [--all]: for every canonical function, each call the function reaches is paired with the
externs its C calls that resolve to the same address. A row is printed when the callee's machine code reads an argument
register, our definition of the callee uses the parameter in it, and the declaration the caller sees does not fill it.
  SET    the EBOOT sets the register right before the call, or passes its own argument on
  LIVE   it is set further up
  PRINTF the callee stores its registers for a va_list: only the format decides
  UNPAIRED (--all) no C call resolves to that address: inlined, or missing
LINK_DIR is a tools/native/build_link.py output: gen/gt_native_aliases.ld and report/comment_aliases.tsv name the externs.
Registers follow the o32-eabi rules of the EBOOT: eight integer, eight float, 64-bit values in even pairs.
"""
import collections, os, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from indirect_args import ROOT, ARGS, NAME, code, rows, rw, sites

sys.setrecursionlimit(9000)
MAN = {int(r[0], 16): r[1] for r in rows}
INTS = frozenset([4] + ARGS); FLOATS = range(12, 20); FULL = INTS | {100 + x for x in FLOATS}
name = lambda x: NAME[x] if x < 100 else f"f{x - 100}"
read = lambda f: re.sub(r"/\*.*?\*/|//[^\n]*", " ", (ROOT / f).read_text(encoding="latin1"), flags=re.S)

def frw(w):
    """float registers (read, written)"""
    op, rs, ft, fs, fd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    if op == 49: return [], ft
    if op == 57: return [ft], None
    if op == 17:
        if rs == 0: return [fs], None
        if rs == 4: return [], fs
        if rs == 16: return ([fs, ft] if fn < 4 or fn >= 48 else [fs]), (None if fn >= 48 else fd)
        if rs == 20: return [fs], fd
    return [], None

def flow(w):
    """(is jr, is jalr, is a conditional branch, branch-likely)"""
    op = w >> 26; fp = op in (17, 18) and w >> 21 & 31 == 8
    return op == 0 and w & 63 == 8, op == 0 and w & 63 == 9, op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or fp, op in (20, 21, 22, 23) or (fp and w >> 17 & 1)

rel = lambda i, w: i + 1 + ((w & 0xffff) ^ 0x8000) - 0x8000
jump = lambda w: (w & 0x3ffffff) << 2
always = lambda w: w >> 26 == 4 and w >> 16 & 1023 == 0

LIVE = {}
def live(a, depth=0):
    """argument registers the function at a reads before writing them, through its own direct calls"""
    if a in LIVE: return LIVE[a]
    LIVE[a] = frozenset(); ws = code(a); n = len(ws); out = set(); st = {}; work = [(0, FULL)]
    def step(i, s):
        r, d, *_ = rw(ws[i]); fr, fd = frw(ws[i])
        out.update(x for x in r if x in s); out.update(100 + x for x in fr if 100 + x in s)
        return s - {d or -1} - {100 + fd if fd is not None else -1}
    while work:
        i, s = work.pop()
        if not 0 <= i < n or not s or (i in st and s <= st[i]): continue
        st[i] = s = s | st.get(i, frozenset()); w = ws[i]; op = w >> 26; jr, jalr, cond, likely = flow(w)
        if not (jr or jalr or cond or op in (2, 3)): work.append((i + 1, step(i, s))); continue
        out.update(x for x in rw(w)[0] if x in s)
        al = step(i + 1, s) if i + 1 < n else s
        if op in (2, 3):
            t = jump(w)
            if op == 2 and a <= t < a + 4 * n: work.append(((t - a) // 4, al)); continue
            if t in MAN and depth < 60: out.update(al & live(t, depth + 1))
            if op == 3: work.append((i + 2, frozenset()))
            continue
        if jr or jalr: continue
        work.append((rel(i, w), al))
        if not always(w): work.append((i + 2, s if likely else al))
    LIVE[a] = frozenset(out); return LIVE[a]

def intact(a, ws):
    """per reached word: the argument registers that still hold the caller's own arguments on every path"""
    n = len(ws); st = {}; work = [(0, INTS)]
    step = lambda i, s: s - {rw(ws[i])[1]}
    while work:
        i, s = work.pop()
        if not 0 <= i < n: continue
        if i in st:
            s = s & st[i]
            if s == st[i]: continue
        st[i] = s; w = ws[i]; op = w >> 26; jr, jalr, cond, likely = flow(w)
        if not (jr or jalr or cond or op in (2, 3)): work.append((i + 1, step(i, s))); continue
        al = step(i + 1, s) if i + 1 < n else s
        if op == 2: work.append(((jump(w) - a) // 4, al))
        elif op == 3 or jalr: work.append((i + 2, frozenset()))
        elif not jr:
            work.append((rel(i, w), al))
            if not always(w): work.append((i + 2, s if likely else al))
    return st

def calls(a, ws):
    """(index, target, registers set in the block of the call) of each jal and tail jump"""
    n = len(ws); w2 = list(ws); at = []
    for i, w in enumerate(ws):
        if w >> 26 == 3 or (w >> 26 == 2 and not a <= jump(w) < a + 4 * n): w2[i] = 9; at.append(i)   # shown to sites() as jalr $0
    order = [i for i, w in enumerate(w2) if w >> 26 == 0 and w & 63 == 9]
    return [(i, jump(ws[i]), set(d)) for i, d in zip(order, sites(tuple(w2), False)) if i in at]

def thunk(t):
    for _ in range(12):
        w = code(t)[:2]
        if len(w) != 2 or w[0] >> 26 != 2 or w[1]: break
        t = jump(w[0])
    return t

variadic = lambda t: sum(w >> 26 == 43 and w >> 21 & 31 == 29 and w >> 16 & 31 in (9, 10, 11) for w in code(t)[:20]) >= 3

# ---- names
DEFN = re.compile(r"^(?!static|typedef|extern|#|\s)[A-Za-z_][\w \*]*?\b(\w+)\s*\(([^;{}]*)\)\s*\{", re.M)
SYM = {}
for _a, _f in MAN.items():
    for m in DEFN.finditer(read(_f)): SYM.setdefault(m[1], _a)
def load_names(link):
    for l in open(ROOT / "config/native_symbol_map.tsv", encoding="latin1"):
        p = l.split("\t")
        if len(p) > 1 and re.fullmatch(r"0x[0-9a-fA-F]{8}", p[1].strip()): SYM.setdefault(p[0], int(p[1], 16))
    for l in open(link / "report/comment_aliases.tsv", encoding="latin1"):
        p = l.split("\t")
        if len(p) > 1 and p[1].startswith("0x"): SYM.setdefault(p[0], int(p[1], 16))
    for m in re.finditer(r"PROVIDE\((\w+) = (\w+)\)", (link / "gen/gt_native_aliases.ld").read_text()):
        if address(m[1]) is None and address(m[2]) is not None: SYM[m[1]] = address(m[2])
def address(sym):
    if sym in SYM: return SYM[sym]
    m = re.findall(r"(?<![0-9a-f])(00[0-9a-f]{6})(?![0-9a-f])", sym)
    return int(m[-1], 16) if m else None

# ---- C side
PROTO = re.compile(r"^[ \t]*(?:extern\s+)?(?!typedef|return|else)([A-Za-z_][\w \*]*?[ \*])(\w+)\s*\(([^;{}]*?)\)\s*(?:__attribute__\(\([^;]*\)\)\s*)?;", re.M)
SEEN = {}
def decls(path):
    """name -> parameter list of every prototype a file sees"""
    path = os.path.normpath(path)
    if path in SEEN: return SEEN[path]
    SEEN[path] = d = {}
    if not os.path.exists(path): return d
    s = re.sub(r"/\*.*?\*/|//[^\n]*", " ", open(path, encoding="latin1").read(), flags=re.S)
    for i in re.findall(r'#\s*include\s+"([^"]+)"', s):
        for r in (os.path.dirname(path), str(ROOT / "rewrite/include")):
            if os.path.exists(os.path.join(r, i)): d.update(decls(os.path.join(r, i))); break
    for m in PROTO.finditer(s): d[m[2]] = m[3]
    for m in re.finditer(r"^#\s*define\s+(\w+)\s+(\w+)\s*$", s, re.M):
        if m[1] in d: d.setdefault(m[2], d[m[1]])
    return d

def split(p):
    out, depth, cur = [], 0, ""
    for c in p:
        depth += (c == "(") - (c == ")")
        if c == "," and not depth: out.append(cur); cur = ""
        else: cur += c
    return [q.strip() for q in out + [cur] if q.strip()]

def regs(params):
    """registers a parameter list fills; None when variadic"""
    n, f, out = 4, 112, set()
    for q in params:
        if q == "...": return None
        if q == "void": break
        if re.search(r"[*([]", q): out.add(n); n += 1
        elif re.search(r"\b(float|f32)\b", q): out.add(f); f += 1
        elif re.search(r"\b(u64|s64|double|f64|uint64_t|int64_t|long long)\b", q): n += n & 1; out |= {n, n + 1}; n += 2
        else: out.add(n); n += 1
    return out

USED = {}
def used(t):
    """registers whose parameter our definition of t uses"""
    if t not in USED:
        USED[t] = frozenset(); s = read(MAN[t])
        for m in DEFN.finditer(s):
            if SYM.get(m[1]) != t: continue
            body = re.sub(r"\(void\)\s*\w+\s*;", "", s[m.end():]); P = split(m[2]); base = set(); got = set()
            for k in range(len(P)):
                g = regs(P[:k + 1])
                if g is None: break
                nm = re.search(r"\(\s*\*\s*(\w+)|(\w+)\s*(?:\[[^\]]*\])?$", P[k]); nm = nm and (nm[1] or nm[2])
                if nm and re.search(rf"\b{nm}\b", body): got |= g - base
                base = g
            USED[t] = frozenset(got); break
    return USED[t]

def one(a, f, everything):
    ws = code(a); ok = intact(a, ws); need = collections.defaultdict(list)
    for i, t, setr in calls(a, ws):
        if i not in ok or t not in MAN: continue
        own = ok[i] - {rw(ws[i + 1])[1] if i + 1 < len(ws) else -1}
        need[t].append((a + 4 * i, (setr | own) & live(t)))
    if not need: return
    D = decls(str(ROOT / f)); ours = collections.defaultdict(set)
    for y in set(re.findall(r"\b(\w+)\s*\(", read(f))):
        t = address(y) if y in D else None
        if t is not None: ours[thunk(t)].add(y)
    for t, at in need.items():
        names = ours.get(thunk(t))
        if not names:
            if everything: yield "UNPAIRED", a, t, at, "", set().union(*(q for _, q in at)), f
            continue
        for y in sorted(names):
            g = regs(split(D[y]))
            if g is None: continue
            miss = (live(t) & used(t)) - g
            if not miss: continue
            near = miss & set().union(*(q for _, q in at))
            yield "PRINTF" if variadic(t) else "SET" if near else "LIVE", a, t, at, y, near or miss, f

def main():
    load_names(Path(sys.argv[1])); everything = "--all" in sys.argv; count = collections.Counter()
    for a, f in MAN.items():
        for kind, a, t, at, y, miss, f in one(a, f, everything):
            count[kind] += 1
            if kind != "PRINTF" or everything:
                print(kind, f"0x{a:08x}", f"0x{t:08x}", y, ",".join(map(name, sorted(miss))), ",".join(f"{x:x}" for x, _ in at), f, sep="\t")
    print(dict(count), file=sys.stderr)

if __name__ == "__main__":
    main()
