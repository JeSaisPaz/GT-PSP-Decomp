#!/usr/bin/env python3
"""Joins the canonical C (gt-ptr32 facts) with the EBOOT bytes (mips_abi.py).

Def problems: a canonical definition that does not name a register its bytes read, or returns the wrong
class. Call problems: a call that passes fewer registers of a class than the native callee reads, or uses
a return value the callee's C does not produce. These are what r9 cannot see (it runs the original callee
and psp-gcc leaves the forwarded registers alone) and what breaks the x86-64 build.
"""
import json
import os
import re
import subprocess
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mips_abi as mips  # noqa: E402
from mips_abi import ARGS, F0, FLT_ARGS, INT_ARGS, NAMES, ROOT, V0, V1  # noqa: E402

ADDR_RE = re.compile(r"_([0-9a-fA-F]{8})$")
LANE = Path(os.environ.get("GT_ABI_LANE", ROOT / "work/lanes/calls"))  # caches and reports, one directory per worktree


def slots(params):
    """MIPS EABI register of each parameter: a list of register lists ([] = stack)."""
    out, gi, fi = [], 0, 0
    for p in params:
        c, s = p["c"], p["s"]
        if c == "float" and s == 4:
            out.append([FLT_ARGS[fi]] if fi < 8 else [])
            fi += 1
        elif s == 8 and c in ("int", "float"):
            gi += gi & 1
            out.append(INT_ARGS[gi:gi + 2])
            gi += 2
        else:
            out.append([INT_ARGS[gi]] if gi < 8 else [])
            gi += 1
    return out


def mask(params):
    return sum(1 << r for s in slots(params) for r in s)


def native_seq(params):
    """x86-64 argument sequences: ([int classes], [float classes])."""
    return ([p for p in params if p["c"] != "float"], [p for p in params if p["c"] == "float"])


def ret_class(t):
    if t["c"] == "void":
        return "void"
    return "float" if t["c"] == "float" and t["s"] == 4 else "int"


def refresh(facts=LANE / "facts.jsonl", jobs=4):
    """Re-extracts the facts of the rewrite files changed since the last extraction (a changed header
    re-extracts its folder, rewrite/include the tree)."""
    since = facts.stat().st_mtime if facts.exists() else 0
    todo, keep = [], {}
    if facts.exists():
        for line in open(facts):
            keep[json.loads(line)["file"]] = line
    shared = any(h.stat().st_mtime > since for h in (ROOT / "rewrite/include").rglob("*.h"))
    seen = set()
    for folder in sorted((ROOT / "rewrite").iterdir()):
        if folder.name == "include" or not folder.is_dir():
            continue
        every = shared or any(h.stat().st_mtime > since for h in folder.glob("*.h"))
        for c in folder.glob("*.c"):
            rel = str(c.relative_to(ROOT))
            seen.add(rel)
            if every or rel not in keep or c.stat().st_mtime > since:
                todo.append(rel)
    if not todo and seen == set(keep):
        return 0
    start = time.time()
    if todo:
        lst, part = facts.with_suffix(".todo.tsv"), facts.with_suffix(".part")
        lst.write_text("".join(f"0\t{f}\n" for f in todo))
        subprocess.check_call([str(ROOT / "rust/target/release/gt-ptr32"), "facts", str(lst), "--out", str(part),
                               "--jobs", str(jobs)], cwd=ROOT)
        for line in open(part):
            keep[json.loads(line)["file"]] = line
        part.unlink()
    facts.write_text("".join(keep[f] for f in sorted(seen)))
    os.utime(facts, (start, start))
    return len(todo)


def load_manifest(path=ROOT / "config/link_manifest.tsv"):
    out = {}
    for line in open(path):
        if line.strip() and not line.startswith("#"):
            a, src, *_ = line.rstrip("\n").split("\t")
            out[int(a, 16)] = src
    return out


class World:
    def __init__(self, facts=LANE / "facts.jsonl", aliases=LANE / "link/gen/gt_native_aliases.ld"):
        refresh(facts)
        self.bytes = mips.load()
        self.manifest = load_manifest()
        self.files = {}
        for line in open(facts):
            d = json.loads(line)
            self.files[d["file"]] = d
        self.def_of, self.sym_addr = {}, {}
        imports = {int(r["stub_va"], 16): r for r in json.loads((ROOT / "tools/native/imports.json").read_text())["imports"]}
        for addr, src in self.manifest.items():
            fx = self.files.get(src)
            pub = [d for d in (fx or {}).get("defs", []) if not d["static"]]
            if not pub:
                continue
            exact = [d for d in pub if (m := ADDR_RE.search(d["n"])) and int(m.group(1), 16) == addr]
            d = exact[0] if len(exact) == 1 else (pub[0] if len(pub) == 1 else
                                                  next((x for x in pub if x["n"] == Path(src).stem), pub[-1]))
            self.def_of[addr] = (src, d)
            self.sym_addr[d["n"]] = addr
        # Import stubs: the generated HLE shim is the definition.
        shim = {"ptr": ("ptr", 8, "void *"), "cptr": ("ptr", 8, "void *"), "cstr": ("ptr", 8, "void *"),
                "fnptr": ("ptr", 8, "void *"), "void": ("void", 0, "void"), "s32": ("int", 4, "s32"),
                "u32": ("int", 4, "u32"), "s64": ("int", 8, "s64"), "u64": ("int", 8, "u64")}
        self.imports = {}
        for addr, r in imports.items():
            v = lambda t: dict(zip("cst", shim[t]))
            d = {"n": r["symbol"], "r": v(r["ret"]), "p": [dict(v(p["type"]), n=p["name"], u=1, w=0) for p in r["params"]],
                 "v": bool(r.get("variadic")), "static": False}
            self.imports[addr] = r["name"]
            self.def_of[addr] = ("tools/native/imports.json", d)
            self.sym_addr[r["symbol"]] = addr
        self.alias = {}
        for m in re.finditer(r"PROVIDE\((\w+) = (\w+)\);", Path(aliases).read_text()):
            self.alias[m.group(1)] = m.group(2)
        self.reached = {int(l.split()[0], 16) for l in open(ROOT / "work/diff/lists/g0sweep_r26.txt") if l.strip()}

    def callee(self, name):
        """ELF address of a called symbol, or None (host library, HLE shim by SDK name)."""
        t = self.alias.get(name, name)
        if t in self.sym_addr:
            return self.sym_addr[t]
        m = ADDR_RE.search(name)
        return int(m.group(1), 16) if m else None

    def reads(self, addr):
        return self.bytes["reads"].get(addr, 0)


def def_problems(w):
    rows = []
    for addr, (src, d) in sorted(w.def_of.items()):
        if addr in w.imports:
            continue
        have, need = mask(d["p"]), w.reads(addr)
        out = {}
        if need & ~have and not d["v"]:
            out["missing"] = need & ~have
        extra = [i for i, (p, s) in enumerate(zip(d["p"], slots(d["p"]))) if s and p["u"] and not any(need >> r & 1 for r in s)]
        if extra:
            out["extra"] = extra
        used = w.bytes["consumed"].get(addr, 0)
        rc = ret_class(d["r"])
        if used >> F0 & 1 and not used >> V0 & 1 and rc != "float":
            out["ret"] = "float"
        elif used >> V0 & 1 and not used >> F0 & 1 and rc != "int":
            out["ret"] = "int"
        if out:
            rows.append((addr, src, d, out))
    return rows


def call_problems(w):
    """Break-severity call bindings, per call site: (caller addr, src, call, callee addr, problems)."""
    rows = []
    for addr, (src, _d) in sorted(w.def_of.items()):
        if addr in w.imports:
            continue
        fx = w.files[src]
        for c in fx["calls"]:
            if "n" not in c:
                continue
            t = w.callee(c["n"])
            if t is None or t not in w.def_of:
                continue
            cd, decl = w.def_of[t][1], fx["decls"][c["n"]]
            prob = []
            ai, af = native_seq(decl["p"] if decl["p"] is not None else [a for a in c["args"]])
            di, df = native_seq(cd["p"])
            if len(ai) < len(di) and not decl["v"]:
                prob.append("few-int")
            if len(af) < len(df) and not decl["v"]:
                prob.append("few-float")
            dr, cr = ret_class(cd["r"]), ret_class(decl["r"])
            if cr != "void" and cr != dr:
                prob.append(f"ret-{cr}-from-{dr}" + ("" if c["used"] else "-unused"))
            if prob:
                rows.append((addr, src, c, t, prob))
    return rows


def main():
    w = World()
    dp, cp = def_problems(w), call_problems(w)
    for label, sel in (("all", lambda a: True), ("reached", lambda a: a in w.reached)):
        k = Counter(x for a, _s, _d, o in dp if sel(a) for x in o)
        print(label, "definitions:", dict(k), "of", sum(1 for a in w.def_of if sel(a)))
        k = Counter(p for a, _s, _c, _t, o in cp if sel(a) for p in o)
        print(label, "calls:", sum(1 for r in cp if sel(r[0])), dict(k.most_common()))
    with open(LANE / "def_problems.tsv", "w") as f:
        for a, s, d, o in dp:
            f.write(f"0x{a:08x}\t{'R' if a in w.reached else '-'}\t{s}\tmissing={mips.names(o.get('missing', 0))}\t"
                    f"extra={o.get('extra', '')}\tret={o.get('ret', '')}\t{d['r']['t']} ({', '.join(p['t'] for p in d['p'])})\n")
    with open(LANE / "call_problems.tsv", "w") as f:
        for a, s, c, t, o in cp:
            f.write(f"0x{a:08x}\t{'R' if a in w.reached else '-'}\t{s}:{c['line']}\t{c['n']}\t0x{t:08x}\t{','.join(o)}\n")


if __name__ == "__main__":
    main()
