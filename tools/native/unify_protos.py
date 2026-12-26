#!/usr/bin/env python3
"""Prototype unification plan for the native rewrite link (G2). Dry run: writes the diff it would apply and
the residue that needs humans; it never edits rewrite/. Meant for the rewrite freeze window with the G1
GT_PTR32 transform.

Input: <link-dir>/report/prototype_mismatches.jsonl from tools/native/build_link.py (proto_gate.py): every
(declaration site, symbol, linked definition) binding whose prototypes differ.

Rules
  * The canonical definition is the truth only when its latest real-context verdict (harness r9 or later,
    contexts recomp/ppsspp/captured, not synthetic) is PASS or PASS-LOW-COVERAGE; otherwise the binding is
    residue "definition-unverified".
  * void vs value is decided from the original callers: a caller reads $v0/$f0 after the call (or returns
    it), or the original function tail-calls a function Ghidra types as returning a value. Evidence of a
    value with a void definition is residue (the definition must be strengthened by a human); no
    evidence turns the declaration void. A definition is never weakened to match callers.
  * Automatic edits only change the declaration and keep every existing call site valid C: integer
    widths, void -> value returns, value -> void returns without caller evidence. Changes that need call
    sites edited are residue by kind: argument count, variadic, float/int class (callers hold bit
    patterns), pointer vs integer (the G1 transform owns those call sites), struct by value.

Output (<out>/): unify.diff, residue.tsv, edits.tsv, summary.json.
"""
import argparse
import bisect
import difflib
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BASE_TYPES = {"void", "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64", "float", "double",
              "char", "short", "int", "long", "unsigned", "signed", "GT_PTR32", "size_t", "uintptr_t",
              "uint8_t", "int8_t", "uint16_t", "int16_t", "uint32_t", "int32_t", "uint64_t", "int64_t", "const"}
INT_SPELLING = {(1, False): "u8", (2, False): "u16", (4, False): "u32", (8, False): "u64"}


# ---------------------------------------------------------------- verdicts
def harness_round(version):
    m = re.search(r"-r(\d+)", version or "")
    return int(m.group(1)) if m else 0


def load_verdicts(results_dir, min_round):
    """Latest real-context verdict per address: {addr: (status, harness, source file)}."""
    best = {}
    for path in sorted(Path(results_dir).glob("*.jsonl"), key=lambda p: p.stat().st_mtime):
        for line in path.read_text(errors="replace").splitlines():
            try:
                rec = json.loads(line)
            except ValueError:
                continue
            if rec.get("synthetic_only") or rec.get("contexts_source") in (None, "synthetic"):
                continue
            if harness_round(rec.get("harness_version")) < min_round or "addr" not in rec:
                continue
            best[int(rec["addr"], 16)] = (rec.get("status"), rec.get("harness_version"), rec.get("source"))
    return best


# ---------------------------------------------------------------- caller evidence (original MIPS)
class Eboot:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        shoff, = struct.unpack_from("<I", self.data, 32)
        shentsize, shnum = struct.unpack_from("<HH", self.data, 46)
        self.text = []
        for i in range(shnum):
            s = struct.unpack_from("<10I", self.data, shoff + i * shentsize)
            if s[2] & 0x4 and s[5]:  # executable
                self.text.append((s[3], s[3] + s[5], s[4]))

    def word(self, va):
        for lo, hi, off in self.text:
            if lo <= va < hi:
                return struct.unpack_from("<I", self.data, off + va - lo)[0]
        return None

    def call_sites(self, targets):
        """{target: [call site VA]} for jal; {target: [site]} for j (tail calls)."""
        jal, jmp = defaultdict(list), defaultdict(list)
        for lo, hi, off in self.text:
            for va in range(lo, hi - 3, 4):
                w = struct.unpack_from("<I", self.data, off + va - lo)[0]
                op = w >> 26
                if op in (2, 3):
                    t = ((w & 0x3FFFFFF) << 2) | (va & 0xF0000000)
                    if t in targets:
                        (jal if op == 3 else jmp)[t].append(va)
        return jal, jmp

    def reads_return(self, site, limit=24):
        """After 'jal' at site: 'read' ($v0/$v1/$f0 read or returned), 'ignored' (overwritten first),
        or 'unknown' (control flow before a decision, undecodable instruction)."""
        V0, V1, F0 = "r2", "r3", "f0"
        va = site + 8
        live = {V0, V1, F0}
        for _ in range(limit):
            w = self.word(va)
            dec = decode_regs(w) if w is not None else None
            if dec is None:
                return "unknown"
            reads, writes, flow = dec
            if live & reads:
                return "read"
            if w == 0x03E00008:  # jr $ra: the value goes back to this function's caller
                return "read"
            if flow:
                slot = self.word(va + 4)
                sdec = decode_regs(slot) if slot is not None else None
                if sdec is not None and live & sdec[0]:
                    return "read"
                return "unknown"
            live -= writes
            if V0 not in live and F0 not in live:
                return "ignored"
            va += 4
        return "unknown"


def decode_regs(w):
    """(registers read, registers written, control flow) of a MIPS/Allegrex word, GPRs as 'rN' and FPU
    registers as 'fN'; None for encodings this decoder does not model (VFPU and the like)."""
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    fn, fd = w & 63, (w >> 6) & 31
    g = lambda *r: {f"r{x}" for x in r if x}
    f = lambda *r: {f"f{x}" for x in r}
    if op == 0:
        if fn in (0, 2, 3):
            return g(rt), g(rd), False
        if fn in (8, 9):
            return g(rs), g(rd) if fn == 9 else set(), True
        if fn in (10, 11):
            return g(rs, rt, rd), g(rd), False
        if fn in (12, 13, 15):
            return set(), set(), fn != 15
        if fn in (16, 18):
            return set(), g(rd), False
        if fn in (17, 19):
            return g(rs), set(), False
        if 24 <= fn <= 27 or fn in (28, 29, 46, 47):  # mult/div, Allegrex madd/msub
            return g(rs, rt), set(), False
        return g(rs, rt), g(rd), False
    if op == 1:
        return g(rs), set(), True
    if op in (2, 3):
        return set(), g(31) if op == 3 else set(), True
    if op in (4, 5, 20, 21):
        return g(rs, rt), set(), True
    if op in (6, 7, 22, 23):
        return g(rs), set(), True
    if 8 <= op <= 14:
        return g(rs), g(rt), False
    if op == 15:
        return set(), g(rt), False
    if 32 <= op <= 38:
        return g(rs, rt if op in (34, 38) else 0), g(rt), False
    if 40 <= op <= 46:
        return g(rs, rt), set(), False
    if op == 49:  # lwc1
        return g(rs), f(rt), False
    if op == 57:  # swc1
        return g(rs) | f(rt), set(), False
    if op in (50, 54, 58, 62, 53, 61):  # VFPU loads/stores: base GPR only
        return g(rs), set(), False
    if op == 17:  # COP1
        if rs == 0:
            return f(rd), g(rt), False   # mfc1
        if rs == 4:
            return g(rt), f(rd), False   # mtc1
        if rs in (2, 6):
            return set(), g(rt) if rs == 2 else set(), False
        if rs == 8:
            return set(), set(), True    # bc1
        if rs in (16, 20):
            if fn >= 48:
                return f(rd, rt), set(), False
            if fn in (0, 1, 2, 3):
                return f(rd, rt), f(fd), False
            return f(rd), f(fd), False
        return None
    if op == 28:
        return g(rs, rt), g(rd), False
    if op == 31:
        if fn == 0:
            return g(rs), g(rt), False   # ext
        if fn == 4:
            return g(rs, rt), g(rt), False  # ins
        if fn == 32:
            return g(rt), g(rd), False   # seb/seh/wsbh/bitrev
        return None
    return None


def ghidra_returns_value(addr, cache={}):
    if addr not in cache:
        hits = list((ROOT / "decomp/c").glob(f"{addr:08x}_*.c"))
        value = None
        if hits:
            for line in hits[0].read_text(errors="replace").splitlines()[1:6]:
                m = re.match(r"\s*([A-Za-z_][\w\s\*]*?)\s*\b\w+\s*\(", line)
                if m:
                    value = m.group(1).strip() != "void"
                    break
        cache[addr] = value
    return cache[addr]


# ---------------------------------------------------------------- rendering
def portable(spelling, cls):
    """A spelling valid in any rewrite header for a value of class cls, or None."""
    s = re.sub(r"\s+", " ", spelling.strip())
    words = set(re.findall(r"[A-Za-z_]\w*", s)) - {"const", "volatile"}
    if cls[0] == "ptr":
        if words <= BASE_TYPES and "(" not in s:
            return s
        return "const void *" if s.startswith("const ") else "void *"
    if words <= BASE_TYPES:
        return s
    if cls[0] == "int":
        return INT_SPELLING.get((cls[1], False))
    if cls[0] == "float":
        return {4: "float", 8: "double"}.get(cls[1])
    return None


def render(name, ret, params, variadic):
    p = ", ".join(params) if params else "void"
    if variadic:
        p += ", ..."
    star = "" if ret.endswith("*") else " "
    return f"{ret}{star}{name}({p})"


def rewrite_line(line, name, new_proto, new_ret=None):
    """Replaces the declaration of name on one source line; None when it is not a one-line declaration.
    With new_ret (parameters unchanged) only the return type is replaced, keeping parameter names."""
    m = re.search(rf"\b{re.escape(name)}\s*\(", line)
    if not m:
        return None
    depth, end = 0, None
    for i in range(m.end() - 1, len(line)):
        if line[i] == "(":
            depth += 1
        elif line[i] == ")":
            depth -= 1
            if depth == 0:
                end = i + 1
                break
    if end is None or not re.match(r"\s*;", line[end:]):
        return None
    head = line[:m.start()]
    lead = re.match(r"(\s*(?:extern\s+)?)", head).group(1)
    if new_ret is not None:
        return lead + new_ret + ("" if new_ret.endswith("*") else " ") + line[m.start():]
    return lead + new_proto + line[end:]


# ---------------------------------------------------------------- planning
def plan(rows, verdicts, eboot):
    void_targets = {r["addr"] for r in rows if r["addr"] is not None and "ret-void-vs-value" in r["kinds"]}
    jal, jmp = eboot.call_sites(void_targets | set())
    evidence = {}
    for addr in void_targets:
        votes = Counter(eboot.reads_return(s) for s in jal.get(addr, []))
        evidence[addr] = votes
    edits, residue = [], []
    for r in rows:
        b = r["binding"]
        d, t = b["decl"], b["defn"]
        addr = r["addr"]
        kinds = {k for k, _sev, _txt in b["diffs"]}
        verdict = verdicts.get(addr) if addr is not None else None
        if r["target"].startswith("gen_callee_") and t["params"] is None:
            residue.append((r, "import-shim-prototype", "declaration vs tools/native/imports.json"))
            continue
        if verdict is None or verdict[0] not in ("PASS", "PASS-LOW-COVERAGE"):
            residue.append((r, "definition-unverified", f"verdict {verdict[0] if verdict else 'none'}"))
            continue
        reasons = []
        if "argcount" in kinds:
            more = len(d["params"] or []) < len(t["params"] or [])
            reasons.append("callers-pass-fewer-args" if more else "callers-pass-extra-args")
        if "variadic" in kinds or "unprototyped-declaration" in kinds or "implicit-declaration" in kinds:
            reasons.append("variadic-or-unprototyped")
        if {"arg-class", "ret-class"} & kinds:
            reasons.append("float-int-class")
        new_ret = d["ret"]
        if "ret-void-vs-value" in kinds:
            if t["ret_cls"][0] == "void":
                votes = evidence.get(addr, Counter())
                tail_value = any(ghidra_returns_value(x) for x in tail_targets(eboot, addr))
                if votes["read"] or tail_value:
                    why = f"callers read v0 at {votes['read']} of {sum(votes.values())} sites" if votes["read"] \
                        else "original tail-calls a value function"
                    reasons.append("definition-void-but-value-used")
                    r["evidence"] = why
                elif votes["ignored"] and not votes["unknown"]:
                    new_ret = "void"
                    r["evidence"] = f"all {votes['ignored']} original call sites overwrite v0 before reading it"
                else:
                    reasons.append("void-vs-value-undecided")
                    r["evidence"] = f"call sites {dict(votes) or 'none (reached only by tail jump or pointer)'}"
            else:
                new_ret = portable(t["ret"], t["ret_cls"])
        elif "ret-width" in kinds:
            if "ptr" in (d["ret_cls"][0], t["ret_cls"][0]):
                reasons.append("ptr-vs-int (G1 call sites)")
            else:
                new_ret = portable(t["ret"], t["ret_cls"])
        new_params = list(d["params"] or [])
        if "arg-width" in kinds and not {"argcount"} & kinds:
            for i, (dc, tc) in enumerate(zip(d["param_cls"] or [], t["param_cls"] or [])):
                if dc == tc:
                    continue
                if "ptr" in (dc[0], tc[0]):
                    reasons.append("ptr-vs-int (G1 call sites)")
                    break
                new_params[i] = portable(t["params"][i], tc)
        if any(x is None for x in [new_ret] + new_params):
            reasons.append("struct-by-value-or-unknown-type")
        if reasons:
            residue.append((r, sorted(set(reasons))[0] if len(set(reasons)) == 1 else "+".join(sorted(set(reasons))),
                            r.get("evidence", "")))
            continue
        same_params = new_params == list(d["params"] or [])
        edits.append((r, render(r["symbol"], new_ret, new_params, d["variadic"]), new_ret if same_params else None))
    return edits, residue, evidence


def tail_targets(eboot, addr, cache={}):
    """Targets of 'j' instructions in the original function at addr (up to its first 'jr $ra' + slot)."""
    if addr not in cache:
        out, va = [], addr
        for _ in range(4096):
            w = eboot.word(va)
            if w is None:
                break
            if w >> 26 == 2:
                out.append(((w & 0x3FFFFFF) << 2) | (va & 0xF0000000))
            if w == 0x03E00008:  # jr ra
                break
            va += 4
        cache[addr] = out
    return cache[addr]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--link-dir", default=str(ROOT / "build/native-g2/link"))
    ap.add_argument("--out", default=None)
    ap.add_argument("--results", default=str(ROOT / "work/diff/results"))
    ap.add_argument("--min-harness-round", type=int, default=9)
    ap.add_argument("--elf", default=str(ROOT / "build/EBOOT.dec.BIN"))
    args = ap.parse_args()
    link = Path(args.link_dir)
    out = Path(args.out) if args.out else link / "unify"
    out.mkdir(parents=True, exist_ok=True)
    rows = [json.loads(l) for l in (link / "report/prototype_mismatches.jsonl").read_text().splitlines()]
    verdicts = load_verdicts(args.results, args.min_harness_round)
    edits, residue, evidence = plan(rows, verdicts, Eboot(args.elf))

    # one edit per declaration site
    by_file = defaultdict(dict)
    unapplied = []
    for r, proto, ret_only in edits:
        path, line = r["decl_site"].rsplit(":", 1)
        prev = by_file[path].get(int(line))
        if prev and prev[1] != proto:
            unapplied.append((r, "conflicting-edits-for-one-declaration", f"{prev[1]} vs {proto}"))
            continue
        by_file[path][int(line)] = (r, proto, ret_only)
    diff_lines, applied = [], []
    for path, per_line in sorted(by_file.items()):
        src = (ROOT / path).read_text(errors="replace").splitlines(True)
        new = list(src)
        for lno, (r, proto, ret_only) in per_line.items():
            text = rewrite_line(src[lno - 1], r["symbol"], proto, ret_only)
            if text is None:
                unapplied.append((r, "multi-line-or-unmatched-declaration", src[lno - 1].strip()[:120]))
                continue
            new[lno - 1] = text if text.endswith("\n") else text + "\n"
            applied.append((r, proto))
        diff_lines += difflib.unified_diff(src, new, f"a/{path}", f"b/{path}")
    residue += unapplied
    (out / "unify.diff").write_text("".join(diff_lines))
    with open(out / "edits.tsv", "w") as f:
        f.write("declaration site\tsymbol\ttarget\taddress\tkinds\tnew declaration\tevidence\n")
        for r, proto in sorted(applied, key=lambda x: x[0]["decl_site"]):
            f.write(f"{r['decl_site']}\t{r['symbol']}\t{r['target']}\t0x{r['addr']:08x}\t{','.join(r['kinds'])}\t"
                    f"{proto}\t{r.get('evidence', '')}\n")
    with open(out / "residue.tsv", "w") as f:
        f.write("residue kind\tseverity\tdeclaration site\tsymbol\ttarget\taddress\tkinds\tnote\n")
        for r, kind, note in sorted(residue, key=lambda x: (x[1], x[0]["decl_site"])):
            addr = "" if r["addr"] is None else f"0x{r['addr']:08x}"
            f.write(f"{kind}\t{r['severity']}\t{r['decl_site']}\t{r['symbol']}\t{r['target']}\t{addr}\t"
                    f"{','.join(r['kinds'])}\t{note}\n")
    summary = {
        "mismatching_bindings": len(rows),
        "verdicts_loaded": len(verdicts),
        "edits": len(applied), "edited_files": len({r['decl_site'].rsplit(':', 1)[0] for r, _p in applied}),
        "edits_by_kind": dict(Counter(k for r, _p in applied for k in r["kinds"]).most_common()),
        "residue": len(residue),
        "residue_by_kind": dict(Counter(k for _r, k, _n in residue).most_common()),
        "residue_by_kind_and_severity": dict(Counter(f"{k}:{r['severity']}" for r, k, _n in residue).most_common()),
        "void_value_evidence_targets": len(evidence),
    }
    (out / "summary.json").write_text(json.dumps(summary, indent=1) + "\n")
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    sys.exit(main())
