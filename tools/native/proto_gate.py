#!/usr/bin/env python3
"""Prototype gate of the native rewrite link.

Every function a rewrite object calls is bound through the prototype the object saw: the extern
declaration of the referenced symbol (folder header or a local declaration). The native link resolves
that symbol to the canonical definition of its address (often under another name: gen_callee_X ->
gen_r2_X), so mismatches are invisible to the compiler and to the LTO type check. This gate compares,
for every (declaration, referencing object) pair, the declaration against the definition it links to:
  argcount           parameter count (decl-fewer: the callee reads registers nobody set)
  variadic           one side variadic
  ret-void-vs-value  void vs value return (decl-value: the caller reads a garbage return register)
  ret-width/ret-class, arg-width/arg-class   x86-64 class and width of each value
  implicit/unprototyped declaration, unknown-type (a by-value type the gate could not classify)
Severity: break (wrong on x86-64 whatever the values), risky (the consumer reads bits the producer
does not define: narrower int or int32 producer for a ptr/int64 consumer), benign (consumer truncates
or ignores; ptr -> int32 relies on the low-4GB model).

Input: the -aux-info files build_link.py writes next to each object (<obj>.o.aux.gz), the nm scan of
the objects, the link's alias map and tools/native/imports.json (shim prototypes). By-value typedef
and struct types are classified by gcc itself (__builtin_classify_type/sizeof in the declaring file's
context). Standalone use: build_link.py runs it; see its --help.
"""
import gzip
import json
import os
import re
import subprocess
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import scan_cache

ROOT = Path(__file__).resolve().parents[2]
AUX_RE = re.compile(r"^/\* (.+?):(\d+):([INO])([CF]) \*/ (.*)$")
IDENT_RE = re.compile(r"[A-Za-z_]\w*")
INCLUDE_RE = re.compile(r"^\s*#\s*include\b.*$", re.M)
QUALIFIERS = {"const", "volatile", "register", "restrict", "__restrict", "__restrict__", "__const",
              "__volatile__", "__volatile", "extern", "static", "inline", "__inline", "__inline__",
              "__extension__"}
INT_KEYWORDS = {"char", "short", "int", "long", "unsigned", "signed", "_Bool", "__int128", "float",
                "double", "_Complex", "void"}
KNOWN = {
    "u8": ("int", 1), "s8": ("int", 1), "u16": ("int", 2), "s16": ("int", 2), "u32": ("int", 4),
    "s32": ("int", 4), "u64": ("int", 8), "s64": ("int", 8), "f32": ("float", 4), "f64": ("float", 8),
    "uint8_t": ("int", 1), "int8_t": ("int", 1), "uint16_t": ("int", 2), "int16_t": ("int", 2),
    "uint32_t": ("int", 4), "int32_t": ("int", 4), "uint64_t": ("int", 8), "int64_t": ("int", 8),
    "size_t": ("int", 8), "ssize_t": ("int", 8), "uintptr_t": ("int", 8), "intptr_t": ("int", 8),
    "ptrdiff_t": ("int", 8), "GT_PTR32": ("int", 4), "bool": ("int", 1),
}
SHIM_TYPES = {"s32": ("int", 4), "u32": ("int", 4), "s64": ("int", 8), "u64": ("int", 8), "void": ("void", 0),
              "ptr": ("ptr", 8), "cptr": ("ptr", 8), "cstr": ("ptr", 8), "fnptr": ("ptr", 8)}
TYPE_CLASS = {1: "int", 2: "int", 3: "int", 4: "int", 5: "ptr", 8: "float", 9: "complex", 12: "agg", 13: "agg"}


# ---------------------------------------------------------------- parsing
def split_top(s, sep=","):
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == sep and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur))
    return [x.strip() for x in out]


def parse_proto(text):
    """aux-info prototype -> (storage, name, ret, params|None, variadic, param_names) or None."""
    m = re.match(r"(extern|static)\s+(.*)$", text)
    if not m:
        return None
    storage, rest = m.groups()
    depth, end = 0, None
    for i, ch in enumerate(rest):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == ";" and depth == 0:
            end = i
            break
    if end is None:
        return None
    proto, tail = rest[:end].rstrip(), rest[end + 1:]
    if not proto.endswith(")"):
        return None
    depth = 0
    for i in range(len(proto) - 1, -1, -1):
        if proto[i] == ")":
            depth += 1
        elif proto[i] == "(":
            depth -= 1
            if depth == 0:
                start = i
                break
    else:
        return None
    head, params = proto[:start].rstrip(), proto[start + 1:-1]
    if head.endswith(")"):
        # function returning a function pointer: ret (*name (params))(fp params)
        m2 = re.match(r"(.*)\(\s*\*\s*([A-Za-z_]\w*)\s*\((.*)\)\s*\)$", head)
        if not m2:
            return None
        name, params, ret = m2.group(2), m2.group(3), "void *"
    else:
        m2 = re.search(r"([A-Za-z_]\w*)$", head)
        if not m2:
            return None
        name, ret = m2.group(1), head[:m2.start()].strip()
    names = []
    m3 = re.match(r"\s*/\*\s*\(([^)]*)\)", tail)
    if m3:
        names = [n.strip() for n in m3.group(1).split(",") if n.strip()]
    p = params.strip()
    variadic = False
    if p == "":
        plist = None
    elif p == "void":
        plist = []
    else:
        plist = split_top(p)
        if plist and plist[-1] == "...":
            variadic = True
            plist = plist[:-1]
        if names and len(names) == len(plist):
            plist = [strip_name(t, n) for t, n in zip(plist, names)]
        elif names:  # unnamed parameters are missing from the comment
            plist = [next((strip_name(t, n) for n in names if re.search(r"\b%s\s*$" % re.escape(n), t)), t)
                     for t in plist]
    return storage, name, ret, plist, variadic


def strip_name(spelling, name):
    if "(" in spelling or "[" in spelling:
        return spelling
    return re.sub(r"\b%s\s*$" % re.escape(name), "", spelling).strip() or spelling


def rel(path):
    p = os.path.normpath(path).removeprefix("src/")  # build_link.py compiles through out/src
    r = str(ROOT) + os.sep
    return p[len(r):] if p.startswith(r) else p


# ---------------------------------------------------------------- aux loading (worker)
def _load_chunk(items):
    """items: [(obj, referenced symbols)] -> per-object bindings, sites, definitions, names."""
    sites, uses, defs, names, unparsed = {}, [], {}, set(), 0
    for obj, refs in items:
        path = obj + ".aux.gz"
        try:
            with gzip.open(path, "rt", errors="replace") as f:
                lines = f.read().splitlines()
        except OSError:
            continue
        best = {}
        refs = set(refs)
        for line in lines:
            m = AUX_RE.match(line)
            if not m:
                continue
            fpath, lno, style, kind, text = m.groups()
            if not text.startswith("extern"):
                continue  # static helpers of the headers
            if kind == "C":
                # Cheap name before the full parse: only declarations of referenced symbols are bound.
                # Function-pointer declarators ("(*") always take the full parse.
                mm = re.match(r"extern\s+[^(]*?\b([A-Za-z_]\w*)\s*\(", text)
                if mm is not None:
                    names.add(mm.group(1))
                    if mm.group(1) not in refs and "(*" not in text:
                        continue
            parsed = parse_proto(text)
            if parsed is None:
                unparsed += 1
                continue
            _storage, name, ret, plist, variadic = parsed
            names.add(name)
            fr = rel(fpath)
            key = f"{fr}:{lno}"
            if kind == "F":
                if fr.endswith(".c"):
                    defs.setdefault(name, (key, ret, plist, variadic, text))
                continue
            if name not in refs:
                continue
            sites.setdefault(key, (name, style, ret, plist, variadic, text))
            rank = {"N": 2, "O": 1, "I": 0}[style]
            prev = best.get(name)
            if prev is None or rank >= prev[0]:
                best[name] = (rank, key)
        for name, (_r, key) in best.items():
            uses.append((obj, name, key))
    return sites, uses, defs, names, unparsed


class Protos:
    def __init__(self):
        self.sites = {}       # decl site -> (symbol, style, ret, params, variadic, text)
        self.uses = []        # (object, symbol, decl site)
        self.defs = {}        # symbol -> (def site, ret, params, variadic, text)
        self.names = set()    # every extern function name declared or defined
        self.unparsed = 0

    def function_names(self):
        return self.names


def load_aux(objs, scan, cache, jobs):
    items = [(o, sorted(scan.get(o, ({}, set()))[1])) for o in objs]
    p = Protos()
    for sites, uses, defs, names, unparsed in scan_cache.by_folder(_load_chunk, items, cache, jobs):
        p.sites.update(sites)
        p.uses.extend(uses)
        for k, v in defs.items():
            p.defs.setdefault(k, v)
        p.names |= names
        p.unparsed += unparsed
    return p


# ---------------------------------------------------------------- type classification
def textual_class(spelling):
    """(class, size) without compiling, or ('?', key) where key needs gcc."""
    s = spelling.strip()
    if "*" in s or "[" in s or "(" in s:
        return ("ptr", 8)
    toks = [t for t in IDENT_RE.findall(s) if t not in QUALIFIERS]
    if not toks:
        return ("unknown", 0)
    if toks[0] in ("struct", "union") and len(toks) >= 2:
        return ("?", f"{toks[0]} {toks[1]}")
    if toks[0] == "enum":
        return ("int", 4)
    if all(t in INT_KEYWORDS for t in toks):
        if toks == ["void"]:
            return ("void", 0)
        if "_Complex" in toks:
            return ("complex", 32 if "long" in toks else (16 if "double" in toks else 8))
        if "double" in toks:
            return ("float", 16 if "long" in toks else 8)
        if "float" in toks:
            return ("float", 4)
        if "_Bool" in toks or "char" in toks:
            return ("int", 1)
        if "short" in toks:
            return ("int", 2)
        if "__int128" in toks:
            return ("int", 16)
        if "long" in toks:
            return ("int", 8)
        return ("int", 4)
    if len(toks) == 1:
        if toks[0] in KNOWN:
            return KNOWN[toks[0]]
        return ("?", toks[0])
    return ("unknown", 0)


def _classify(folder, includes, keys):
    """{type name/tag: (class, size)} after the #include lines, as a file of folder sees them: one gcc
    compile that encodes __builtin_classify_type and sizeof of each type as array sizes, read back with
    nm. Entries that do not compile (not visible there, incomplete) are dropped and become unknown."""
    keys = sorted(keys)
    result = {k: ("unknown", 0) for k in keys}
    live = list(range(len(keys)))
    with tempfile.TemporaryDirectory(prefix="gt_pgate_") as tmp:
        src, obj = Path(tmp) / "c.c", Path(tmp) / "c.o"
        for _attempt in range(4):
            lines = list(includes)
            first = len(lines) + 1
            for i in live:
                t = keys[i]
                lines.append(f"char gt_pg_c{i}[__builtin_classify_type(*({t} *)0) + 2]; "
                             f"char gt_pg_s{i}[sizeof({t}) + 1];")
            src.write_text("\n".join(lines) + "\n")
            res = subprocess.run(["gcc", "-m64", "-std=gnu89", "-w", "-fno-pie", f"-iquote{folder}",
                                  f"-I{ROOT / 'rewrite/include'}", "-c", str(src), "-o", str(obj)], capture_output=True, text=True)
            if res.returncode == 0:
                break
            bad = {int(x) for x in re.findall(r"c\.c:(\d+):\d+: error", res.stderr)}
            drop = {live[b - first] for b in bad if 0 <= b - first < len(live)}
            if not drop:
                return result
            live = [i for i in live if i not in drop]
        else:
            return result
        sizes = {}
        out = subprocess.run(["nm", "-S", "-t", "d", str(obj)], capture_output=True, text=True).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) == 4 and parts[3].startswith("gt_pg_"):
                sizes[parts[3]] = int(parts[1], 10)
        for i, k in enumerate(keys):
            c, s = sizes.get(f"gt_pg_c{i}"), sizes.get(f"gt_pg_s{i}")
            if c is None or s is None:
                continue
            cls = TYPE_CLASS.get(c - 2, "unknown")
            result[k] = (cls, 8 if cls == "ptr" else s - 1)
    return result


def gcc_classify(ctx_names, jobs):
    """{ctx file: {type key}} -> {(ctx, key): (class, size)} using the compiler in the file's context.
    Files of a folder with the same #include lines share one compile; only the types a .c file
    declares itself need the file."""
    groups = defaultdict(list)
    for ctx in ctx_names:
        path = ROOT / ctx
        includes = tuple(INCLUDE_RE.findall(path.read_text(errors="replace"))) if ctx.endswith(".c") else ()
        groups[(path.parent, includes or (f'#include "{path}"',))].append(ctx)
    out = {}
    with ProcessPoolExecutor(max_workers=jobs) as ex:
        shared = {g: ex.submit(_classify, *g, set().union(*(ctx_names[c] for c in ctxs)))
                  for g, ctxs in groups.items()}
        own = {}
        for g, ctxs in groups.items():
            types = shared[g].result()
            for ctx in ctxs:
                out.update({(ctx, k): types[k] for k in ctx_names[ctx]})
                hidden = {k for k in ctx_names[ctx] if types[k][0] == "unknown"}
                if hidden and ctx.endswith(".c"):
                    path = ROOT / ctx
                    own[ctx] = ex.submit(_classify, path.parent, (f'#include "{path}"',), hidden)
        for ctx, types in own.items():
            out.update({(ctx, k): c for k, c in types.result().items()})
    return out


def signatures(protos, symbols, jobs):
    """{symbol: signature letters (GtNativeFnEntry::sig, runtime/native/gt_native_fn.h)} of the definition,
    or of one declaration for a symbol without one. Symbols nobody declares are left out."""
    source = {n: (d[0], d[1], d[2], d[3]) for n, d in protos.defs.items() if n in symbols}
    for key, (name, _style, ret, plist, variadic, _t) in sorted(protos.sites.items()):
        if name in symbols:
            source.setdefault(name, (key, ret, plist, variadic))
    needed, classes = defaultdict(set), {}
    for key, ret, plist, _v in source.values():
        ctx = key.rsplit(":", 1)[0]
        for sp in [ret] + (plist or []):
            c = classes[(ctx, sp)] = textual_class(sp)
            if c[0] == "?":
                needed[ctx].add(c[1])
    resolved = gcc_classify(needed, jobs) if needed else {}

    def letter(ctx, sp):
        c = classes[(ctx, sp)]
        kind, size = resolved.get((ctx, c[1]), ("unknown", 0)) if c[0] == "?" else c
        signed = bool(re.search(r"\b(s8|s16|int8_t|int16_t|signed|short|char)\b", sp)) and "unsigned" not in sp
        return {("void", 0): "v", ("ptr", 8): "p", ("int", 1): "b" if signed else "B",
                ("int", 2): "h" if signed else "H", ("int", 4): "i", ("int", 8): "l",
                ("float", 4): "f", ("float", 8): "d"}.get((kind, size), "?")

    out = {}
    for name, (key, ret, plist, variadic) in source.items():
        ctx = key.rsplit(":", 1)[0]
        out[name] = "".join(letter(ctx, sp) for sp in [ret] + (plist or [])) + ("i" * 22 if variadic else "")
    return out


def t_ret_spelling(row):
    return {"s32": "s32", "u32": "u32", "s64": "s64", "u64": "u64", "void": "void", "ptr": "void *"}.get(row["ret"], "u32")


# ---------------------------------------------------------------- comparison
def fmt(c):
    return "void" if c[0] == "void" else f"{c[0]}{c[1]}"


def value_diff(producer, consumer):
    """Classify a producer->consumer value mismatch: (kind suffix, severity) or None."""
    if producer == consumer:
        return None
    pc, ps = producer
    cc, cs = consumer
    if "unknown" in (pc, cc):
        return ("unknown-type", "unknown")
    if pc in ("int", "ptr") and cc in ("int", "ptr"):
        if ps == cs:
            return ("width", "benign")      # ptr <-> int64, or signedness-free same width
        return ("width", "risky" if ps < cs else "benign")
    return ("class", "break")


SEV_ORDER = {"break": 3, "risky": 2, "unknown": 1, "benign": 0}


def compare(decl, target):
    """decl/target: dict(ret=(c,s), params=[(c,s)]|None, variadic, style). -> [(kind, severity, detail)]"""
    out = []
    if decl.get("style") == "I":
        out.append(("implicit-declaration", "risky", "no prototype in scope at the call"))
    if decl["params"] is None:
        out.append(("unprototyped-declaration", "risky", "declared without a parameter list"))
    dr, tr = decl["ret"], target["ret"]
    if (dr[0] == "void") != (tr[0] == "void"):
        if dr[0] == "void":
            out.append(("ret-void-vs-value", "benign", f"decl void, def {fmt(tr)} (result ignored)"))
        else:
            out.append(("ret-void-vs-value", "break", f"decl {fmt(dr)}, def void (caller reads garbage)"))
    elif dr[0] != "void":
        d = value_diff(tr, dr)  # the callee produces the return value, the caller consumes it
        if d:
            out.append((f"ret-{d[0]}", d[1], f"ret decl {fmt(dr)} def {fmt(tr)}"))
    if decl["params"] is not None and target["params"] is not None:
        dp, tp = decl["params"], target["params"]
        if decl["variadic"] != target["variadic"]:
            out.append(("variadic", "risky", f"decl variadic={decl['variadic']} def variadic={target['variadic']}"))
        if len(dp) != len(tp):
            if len(dp) < len(tp) and not decl["variadic"]:
                out.append(("argcount", "break", f"decl {len(dp)} args, def {len(tp)} (callee reads unset args)"))
            elif len(dp) > len(tp) and not target["variadic"]:
                out.append(("argcount", "benign", f"decl {len(dp)} args, def {len(tp)} (extra args ignored)"))
        for i, (a, b) in enumerate(zip(dp, tp)):
            d = value_diff(a, b)  # the caller produces the argument, the callee consumes it
            if d:
                out.append((f"arg-{d[0]}", d[1], f"arg{i + 1} decl {fmt(a)} def {fmt(b)}"))
    return out


def run_gate(protos, provides, canon, import_rows, scan, out_path, jobs=4):
    shim = {}
    for addr, row in import_rows.items():
        shim[row["symbol"]] = dict(ret=SHIM_TYPES.get(row["ret"], ("unknown", 0)),
                                   params=[SHIM_TYPES.get(p["type"], ("unknown", 0)) for p in row["params"]],
                                   variadic=bool(row.get("variadic")), style="N",
                                   site="tools/native/imports.json", text=row.get("c_prototype", ""),
                                   addr=addr)
    canon_syms = {s: a for a, s in canon.items()}
    shim_rows_by_symbol = {row["symbol"]: row for row in import_rows.values()}
    defined = set()
    for _obj, (d, _u) in scan.items():
        defined.update(d)

    # bindings (declaration site, symbol) -> target symbol, referencing objects
    pairs = defaultdict(set)
    skipped = Counter()
    for obj, name, key in protos.uses:
        target = provides.get(name, name)
        if target.startswith("0x"):
            skipped["data symbol bound to a guest address"] += 1
            continue
        if target not in shim and target not in protos.defs:
            if target in defined:
                skipped["target defined without aux-info (generated or host object)"] += 1
            elif name in provides:
                skipped["alias to a symbol without a definition"] += 1
            else:
                skipped["unresolved or host-library symbol (unresolved.tsv)"] += 1
            continue
        pairs[(key, name, target)].add(obj)

    # classify every spelling once
    needed = defaultdict(set)
    spell_cls = {}

    def want(ctx, sp):
        c = textual_class(sp)
        spell_cls[(ctx, sp)] = c
        if c[0] == "?":
            needed[ctx].add(c[1])

    for (key, name, target) in pairs:
        site = protos.sites[key]
        ctx = key.rsplit(":", 1)[0]
        want(ctx, site[2])
        for sp in site[3] or []:
            want(ctx, sp)
        if target in protos.defs:
            dkey, ret, plist, _v, _t = protos.defs[target]
            dctx = dkey.rsplit(":", 1)[0]
            want(dctx, ret)
            for sp in plist or []:
                want(dctx, sp)
    resolved = gcc_classify(needed, jobs) if needed else {}

    def cls(ctx, sp):
        c = spell_cls[(ctx, sp)]
        return resolved.get((ctx, c[1]), ("unknown", 0)) if c[0] == "?" else c

    rows = []
    for (key, name, target), objs in pairs.items():
        _n, style, ret, plist, variadic, text = protos.sites[key]
        ctx = key.rsplit(":", 1)[0]
        decl = dict(ret=cls(ctx, ret), params=None if plist is None else [cls(ctx, p) for p in plist],
                    variadic=variadic, style=style)
        if target in shim:
            t = shim[target]
            tsite, ttext, addr = t["site"], t["text"], t["addr"]
        else:
            dkey, dret, dplist, dvar, dtext = protos.defs[target]
            dctx = dkey.rsplit(":", 1)[0]
            t = dict(ret=cls(dctx, dret), params=None if dplist is None else [cls(dctx, p) for p in dplist],
                     variadic=dvar)
            tsite, ttext, addr = dkey, dtext, canon_syms.get(target)
        diffs = compare(decl, t)
        if not diffs:
            continue
        worst = max(diffs, key=lambda d: SEV_ORDER[d[1]])[1]
        if target in shim:
            tspell = dict(ret=t_ret_spelling(shim_rows_by_symbol[target]), params=None, variadic=t["variadic"])
        else:
            tspell = dict(ret=dret, params=dplist, variadic=dvar)
        rows.append(dict(kinds=sorted({d[0] for d in diffs}), severity=worst, symbol=name, target=target,
                         addr=addr, refs=len(objs), decl_site=key, def_site=tsite,
                         details="; ".join(f"{d[0]}[{d[1]}] {d[2]}" for d in diffs),
                         decl=re.sub(r"\s+", " ", text.split(";")[0]),
                         defn=re.sub(r"\s+", " ", ttext.split(";")[0]),
                         binding=dict(decl=dict(ret=ret, params=plist, variadic=variadic, style=style,
                                                ret_cls=decl["ret"], param_cls=decl["params"]),
                                      defn=dict(tspell, ret_cls=t["ret"], param_cls=t["params"]),
                                      diffs=diffs, objects=sorted(objs)[:5])))
    rows.sort(key=lambda r: (-SEV_ORDER[r["severity"]], r["kinds"], r["decl_site"]))
    with open(Path(out_path).with_suffix(".jsonl"), "w") as f:
        for r in rows:
            f.write(json.dumps({k: v for k, v in r.items() if k not in ("decl", "defn", "details")}) + "\n")
    with open(out_path, "w") as f:
        f.write("severity\tkinds\tsymbol\ttarget\taddress\treferencing objects\tdeclaration site\tdefinition site\t"
                "details\tdeclaration\tdefinition\n")
        for r in rows:
            addr = "" if r["addr"] is None else f"0x{r['addr']:08x}"
            f.write(f"{r['severity']}\t{','.join(r['kinds'])}\t{r['symbol']}\t{r['target']}\t{addr}\t{r['refs']}\t"
                    f"{r['decl_site']}\t{r['def_site']}\t{r['details']}\t{r['decl']}\t{r['defn']}\n")
    by_kind = Counter(k for r in rows for k in r["kinds"])
    by_kind_sev = Counter(f"{k}:{d.split('[')[1].split(']')[0]}" for r in rows for d in r["details"].split("; ")
                          for k in [d.split("[")[0]])
    return {
        "checked_bindings": len(pairs), "cross_name_bindings": sum(1 for (_k, n, t) in pairs if n != t),
        "mismatching_bindings": len(rows),
        "by_severity": dict(Counter(r["severity"] for r in rows).most_common()),
        "by_kind": dict(by_kind.most_common()),
        "by_kind_and_severity": dict(by_kind_sev.most_common()),
        "mismatching_symbols": len({r["symbol"] for r in rows}),
        "gcc_classified_types": len(resolved),
        "unclassified_types": sum(1 for v in resolved.values() if v[0] == "unknown"),
        "skipped_references": dict(skipped), "unparsed_aux_lines": protos.unparsed,
        "list": str(out_path),
    }
