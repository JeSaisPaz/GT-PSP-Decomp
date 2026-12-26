#!/usr/bin/env python3
"""Authoritative set of EBOOT code addresses the native build needs but no canonical rewrite provides.

Union of three sources, each an address with no row in config/link_manifest.tsv (import stubs excluded):
  call     the rewrite calls it (build_link report/unresolved.tsv, callee-address-has-no-canonical-function)
  address  the rewrite takes its address (build_link report/code_data_uses.tsv, a-address-of-non-entry)
  data     a relocated code-pointer word in EBOOT data points at it (gt_native --dump-code-pointers: the
           loader's own list of R_MIPS_32 words in allocated non-executable sections)

Each target is classified against the Ghidra function ranges (decomp/functions.jsonl):
  function-start   outside every Ghidra range (a start Ghidra missed) or a Ghidra start without a rewrite
  label            strictly inside a Ghidra function. A label needs a native entry only if something calls
                   it or takes its address from outside its function's own jump table: rewrite calls,
                   rewrite address-taken uses, or data words that are not jump-table entries. Jump-table
                   entries (recompiler seed computed_jump_table_target, or a run of consecutive words whose
                   targets all lie in one function) serve that function's own switch: no entry.

Outputs (--out, default work/g2/missing/): targets.tsv (one row per address with the evidence and the
explanation), function_starts.txt and label_entries.txt (ELF VAs, one per line, for the decompilation
pipeline and for build_link.py --missing-targets), summary.json.
"""
import argparse
import bisect
import json
import struct
import subprocess
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOAD_BASE = 0x08804000


def manifest_addresses(path):
    out = set()
    for line in Path(path).read_text().splitlines():
        if line and not line.startswith("#") and line.startswith("0x"):
            out.add(int(line.split("\t")[0], 16))
    return out


def elf_sections(path):
    data = Path(path).read_bytes()
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    secs = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    stroff = secs[shstrndx][4]
    out = []
    for s in secs:
        if s[2] & 0x2 and s[5]:
            name = data[stroff + s[0]: data.index(b"\0", stroff + s[0])].decode()
            out.append((s[3], s[3] + s[5], name, bool(s[2] & 0x4)))
    return sorted(out)


def section_of(sections, va):
    for lo, hi, name, _x in sections:
        if lo <= va < hi:
            return name
    return "?"


def load_ghidra(path):
    fns = {}
    for line in Path(path).read_text().splitlines():
        rec = json.loads(line)
        fns[int(rec["addr"], 16)] = (rec["name"], rec["size"])
    return fns, sorted(fns)


def recomp_seeds(path):
    out = {}
    if Path(path).exists():
        for line in Path(path).read_text().splitlines()[1:]:
            parts = line.split(",")
            out[int(parts[1], 16) - LOAD_BASE] = parts[-1]
    return out


def tsv_rows(path):
    lines = Path(path).read_text().splitlines()
    return [l.split("\t") for l in lines[1:] if l]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--link-report", default=str(ROOT / "build/native-g2/link/report"))
    ap.add_argument("--code-pointers", default=str(ROOT / "work/g2/missing/code_pointers.tsv"),
                    help="gt_native --dump-code-pointers output")
    ap.add_argument("--gt-native", default=str(ROOT / "build/native-g2/gt_native"),
                    help="used to write --code-pointers when it does not exist")
    ap.add_argument("--manifest", default=str(ROOT / "config/link_manifest.tsv"))
    ap.add_argument("--imports", default=str(ROOT / "tools/native/imports.json"))
    ap.add_argument("--ghidra", default=str(ROOT / "decomp/functions.jsonl"))
    ap.add_argument("--recomp", default=str(ROOT / "work/recomp/logs/baseline_report_functions_auto.csv"))
    ap.add_argument("--elf", default=str(ROOT / "build/EBOOT.dec.BIN"))
    ap.add_argument("--out", default=str(ROOT / "work/g2/missing"))
    args = ap.parse_args()
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)

    cp_path = Path(args.code_pointers)
    if not cp_path.exists():
        subprocess.check_call([args.gt_native, "--elf", args.elf, "--log", str(out / "dump.log"),
                               "--ms0", str(out / "ms0"), "--dump-code-pointers", str(cp_path)])
    canon = manifest_addresses(args.manifest)
    stubs = {int(r["stub_va"], 16) for r in json.loads(Path(args.imports).read_text())["imports"]}
    stub_lo, stub_hi = min(stubs), max(stubs) + 8
    sections = elf_sections(args.elf)
    fns, starts = load_ghidra(args.ghidra)
    seeds = recomp_seeds(args.recomp)

    evidence = defaultdict(lambda: defaultdict(list))  # addr -> source -> [detail]
    for kind, sym, addr, refs in tsv_rows(Path(args.link_report) / "unresolved.tsv"):
        if kind.startswith("callee-address") and addr:
            evidence[int(addr, 16)]["call"].append(f"{sym} ({refs} objects)")
    for row in tsv_rows(Path(args.link_report) / "code_data_uses.tsv"):
        if row[0] == "a-address-of-non-entry":
            evidence[int(row[2], 16)]["address"].append(f"{row[1]} ({row[6]} objects)")
    words = []
    for address, target in tsv_rows(cp_path):
        site, tgt = int(address, 16) - LOAD_BASE, int(target, 16) - LOAD_BASE
        words.append((site, tgt))
    words.sort()

    def containing(addr):
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0:
            return None
        s = starts[i]
        return s if addr < s + fns[s][1] else None

    # Jump tables: maximal runs of consecutive words (4-byte stride) whose targets lie in one function.
    in_table = set()
    run = []
    for site, tgt in words + [(None, None)]:
        f = containing(tgt) if tgt is not None else None
        if run and site == run[-1][0] + 4 and f is not None and f == run[-1][2]:
            run.append((site, tgt, f))
            continue
        if len(run) >= 2:
            in_table.update(s for s, _t, _f in run)
        run = [(site, tgt, f)] if f is not None else []
    for site, tgt in words:
        if tgt in canon or stub_lo <= tgt < stub_hi:
            continue
        evidence[tgt]["data"].append((site, section_of(sections, site), site in in_table))

    rows, counts = [], Counter()
    for addr in sorted(evidence):
        if addr in canon or stub_lo <= addr < stub_hi:
            continue
        ev = evidence[addr]
        cont = containing(addr)
        seed = seeds.get(addr, "")
        data = ev.get("data", [])
        table_words = [d for d in data if d[2]]
        other_words = [d for d in data if not d[2]]
        if cont is None or cont == addr:
            shape = "function-start"
            ctx = fns[addr][0] if addr in fns else _gap_context(addr, fns, starts)
            needs = True
            why = ("Ghidra start without a rewrite" if addr in fns else "outside every Ghidra range: a start Ghidra missed")
        else:
            shape = "label"
            ctx = f"{fns[cont][0]}@0x{cont:x}+0x{addr - cont:x}"
            reasons = []
            if ev.get("call"):
                reasons.append("called by rewrite code: needs a native entry")
            if ev.get("address"):
                reasons.append("address taken by rewrite code: needs a native entry")
            if other_words:
                secs = sorted({d[1] for d in other_words})
                reasons.append(f"{len(other_words)} code-pointer word(s) outside jump tables in {','.join(secs)}: "
                               "needs a native entry")
            needs = bool(reasons)
            if not needs:
                why = (f"jump-table case label of its function ({len(table_words)} word(s)"
                       f"{', recompiler seed ' + seed if seed else ''}): its function's switch, no entry")
            else:
                why = "; ".join(reasons)
        sources = "+".join(s for s in ("call", "address", "data") if ev.get(s))
        detail = "; ".join(ev.get("call", [])[:2] + ev.get("address", [])[:2] +
                           [f"word 0x{s:08x} {sec}{' (jump table)' if t else ''}" for s, sec, t in data[:3]])
        counts[(shape, needs, sources)] += 1
        rows.append((addr, shape, needs, sources, ctx, seed, len(data), why, detail))

    with open(out / "targets.tsv", "w") as f:
        f.write("address\tshape\tneeds native entry\tevidence\tghidra context\trecompiled build seed\t"
                "code-pointer words\texplanation\tdetail\n")
        for addr, shape, needs, sources, ctx, seed, nwords, why, detail in rows:
            f.write(f"0x{addr:08x}\t{shape}\t{'yes' if needs else 'no'}\t{sources}\t{ctx}\t{seed}\t{nwords}\t"
                    f"{why}\t{detail}\n")
    (out / "function_starts.txt").write_text("".join(f"0x{a:08x}\n" for a, s, *_ in rows if s == "function-start"))
    (out / "label_entries.txt").write_text("".join(f"0x{a:08x}\n" for a, s, n, *_ in rows if s == "label" and n))
    summary = {
        "code_pointer_words": len(words),
        "code_pointer_words_without_native_target": sum(1 for _s, t in words if t not in canon and not stub_lo <= t < stub_hi),
        "targets": len(rows),
        "function_starts": sum(1 for r in rows if r[1] == "function-start"),
        "labels_needing_entry": sum(1 for r in rows if r[1] == "label" and r[2]),
        "jump_table_labels": sum(1 for r in rows if r[1] == "label" and not r[2]),
        "by_shape_need_evidence": {f"{s}:{'entry' if n else 'no-entry'}:{e}": c for (s, n, e), c in counts.most_common()},
        "function_starts_known_to_recompiled_build": sum(1 for r in rows if r[1] == "function-start" and r[5]),
    }
    (out / "summary.json").write_text(json.dumps(summary, indent=1) + "\n")
    print(json.dumps(summary, indent=1))


def _gap_context(addr, fns, starts):
    i = bisect.bisect_right(starts, addr) - 1
    if i < 0:
        return "before the first Ghidra function"
    s = starts[i]
    nxt = starts[i + 1] if i + 1 < len(starts) else s + fns[s][1]
    return f"after {fns[s][0]}@0x{s:x} (ends 0x{s + fns[s][1]:x}, next 0x{nxt:x})"


if __name__ == "__main__":
    main()
