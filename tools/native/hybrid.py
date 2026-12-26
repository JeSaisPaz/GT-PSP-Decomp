#!/usr/bin/env python3
"""Hybrid native runs (runtime/native/recomp_bridge.hpp): run, compare, bisect.

Guest time does not depend on the host, so two runs differ only through the functions that run natively: the reference
is the same gt_native with every function recompiled, and a run fails when it ends early or its HLE trace
leaves the reference (call, thread, guest time, arguments, result).

  hybrid.py run OUT [--native FILE...] [--stop-at-us N] [-- gt_native args]
        one run with everything recompiled except the functions listed in FILEs; writes OUT/{list,trace.jsonl,
        log,out,reached}
  hybrid.py verify OUT --reached FILE [--every] [--stop-at-us N] [--jobs N]
        checks the native bodies of FILE's functions against their recompiled versions while everything runs
        recompiled (gt_native --verify-native), split over --jobs runs; writes OUT/verify.tsv, failures
        first, and OUT/{pass,fail}: functions
  hybrid.py compare REF CAND
        first divergence of two run directories' traces; exit 1 when they diverge
  hybrid.py bisect OUT --ref REF --native FILE [--good FILE...]
        the smallest set of FILE's functions to recompile so that a run with the others native gets past its first
        divergence (ddmin; parallel), then again without that set until the rest passes; writes OUT/culprits.tsv.
Function files: one ELF address per line, "#" comments. --gt-native picks the binary.
"""
import argparse
import json
import re
import shutil
import signal
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
STALL = 15  # seconds without an HLE call
FIBERS = range(0x08100000, 0x08800000)  # native locals; the reference has a guest stack address there


def arg_slots_by_nid():
    """nid -> which of the four traced argument registers the import reads (a 64-bit argument skips to an even one)."""
    out = {}
    for r in json.loads((ROOT / "tools/native/imports.json").read_text())["imports"]:
        slots = []
        reg = 0
        for p in r["params"]:
            words = 2 if p["type"] in ("s64", "u64") else 1
            reg += reg & (words - 1)
            slots += range(reg, reg + words)
            reg += words
        out[int(r["nid"], 16)] = [s for s in slots if s < 4]
    return out


def functions(paths):
    out = []
    for p in paths or []:
        for line in Path(p).read_text().splitlines():
            a = line.split("#")[0].split("\t")[0].strip()
            if a:
                out.append(int(a, 16))
    return sorted(set(out))


def run(args, out, native, trace=True, extra=(), stop_at_us=None):
    """Runs gt_native with `native` native and everything else recompiled -> its stop reason."""
    out = Path(out)
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    out = out.resolve()
    # The runtime reads these relative to its working directory and writes work/recomp/logs there.
    (out / "work/recomp/logs").mkdir(parents=True)
    for name in ("work/hw", "work/psp-fonts", "build"):
        (out / name).symlink_to(ROOT / name)
    if args.save:
        shutil.copytree(args.save, out / "ms0")
    (out / "list").write_text("all\n" + "".join(f"!0x{a:08x}\n" for a in native))
    cmd = [str(args.gt_native), "--ram", "32M", "--elf", str(ROOT / "build/EBOOT.dec.BIN"),
           "--game", str(ROOT / "ISO/Gran Turismo.iso"), "--no-pace",
           "--stop-at-us", str(stop_at_us or args.stop_at_us), "--max-seconds", str(args.max_seconds),
           "--ms0", str(out / "ms0"), "--log", str(out / "log"),
           "--recomp-list", str(out / "list"), "--recomp-reached", str(out / "reached")]
    if trace:
        cmd += ["--trace", str(out / "trace.jsonl")]
    if args.input_script:
        cmd += ["--input-script", str(Path(args.input_script).resolve())]
    with open(out / "out", "w") as f:
        p = subprocess.Popen(cmd + list(extra) + args.extra, cwd=out, stdout=f, stderr=subprocess.STDOUT)
        # A run without a call for STALL seconds spins: the crash report of the SIGSEGV shows where.
        # Time counts in the steps of this loop: play.sh stops the game and this process together.
        size, since, now = -1, 0.0, 0.0
        while p.poll() is None:
            time.sleep(0.05)
            now += 0.05
            if trace and (out / "trace.jsonl").exists() and (n := (out / "trace.jsonl").stat().st_size) != size:
                size, since = n, now
            if trace and now - since > STALL or now > args.max_seconds + 10:
                p.send_signal(signal.SIGSEGV)
                try:
                    p.wait(60)
                except subprocess.TimeoutExpired:
                    p.kill()
                f.write("\nhybrid.py: spins\n" if now - since > STALL else "\nhybrid.py: too slow\n")
                break
    text = (out / "out").read_text(errors="replace").splitlines()
    crash = [l for l in text if l.startswith(("hybrid.py:", "[crash] SIG", "[crash] #0"))]
    return " ".join(crash) or next((l for l in text if l.startswith("stop_reason")), text[-1] if text else "no output")


def verify(args):
    out, todo = Path(args.out), functions([args.reached])
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)

    def part(i):
        only = (out / f"only{i}").resolve()
        only.write_text("".join(f"0x{a:08x}\n" for a in todo[i::args.jobs]))
        report = (out / f"verify{i}.tsv").resolve()
        return run(args, out / f"run{i}", [], trace=False,
                   extra=("--verify-native", str(report), "--verify-only", str(only), *["--verify-every"] * args.every))

    with ThreadPoolExecutor(args.jobs) as pool:
        for i, why in enumerate(pool.map(part, range(args.jobs))):
            print(f"part {i}: {why}")
    rows = [l.split("\t", 3) for i in range(args.jobs) for l in (out / f"verify{i}.tsv").read_text().splitlines()]
    failed = {r[0] for r in rows if r[2] not in ("PASS", "LONG")}
    rows.sort(key=lambda r: (r[2] == "PASS", r[2], r[0]))
    (out / "verify.tsv").write_text("".join("\t".join(r) + "\n" for r in rows))
    (out / "fail").write_text("".join(a + "\n" for a in sorted(failed)))
    (out / "pass").write_text("".join(a + "\n" for a in sorted({r[0] for r in rows if r[2] == "PASS"} - failed)))
    checked = {int(r[0], 16) for r in rows}
    counts = {}
    for r in rows:
        if r[2] != "PASS":
            counts[r[2]] = counts.get(r[2], 0) + 1
    print(f"{len(rows)} checks of {len(checked)} functions: {len(failed)} fail {counts}; "
          f"{len(todo) - len(checked)} of the list never checked")
    return int(bool(failed))


def calls(trace):
    with open(trace) as f:
        for line in f:
            if line.startswith('{"type":"call"') and line.endswith("}\n"):  # a crash can cut the last one short
                yield line


def first_divergence(ref, cand, until_us=None):
    """(guest time, description) of the first difference between two run directories' traces up to until_us,
    or None. Pointers into one guest thread's stack match: native frames do not take guest stack space."""
    slots = arg_slots_by_nid()
    a, b = calls(ref / "trace.jsonl"), calls(cand / "trace.jsonl")
    stacks = [(int(lo, 16), int(hi, 16)) for lo, hi in
              re.findall(r"\[thread\] create .* bottom=(0x\w+) top=(0x\w+)", (ref / "log").read_text(errors="replace"))]

    def same_arg(p, q):
        return p == q or q in FIBERS or any(lo <= p < hi and lo <= q < hi for lo, hi in stacks)

    def parse(line):
        r = line and json.loads(line)
        return r if r and (until_us is None or r["t_us"] < until_us) else None

    last = None
    while True:
        lx, ly = next(a, None), next(b, None)
        if lx is not None and lx == ly:
            last = lx
            continue
        x, y = parse(lx), parse(ly)
        if x is None or y is None:
            return None if x is y else ((x or y)["t_us"],
                                        f"{'got' if x else 'ref'} ends after {describe(last and json.loads(last))}")
        if any(x.get(k) != y.get(k) for k in ("name", "thread", "t_us", "strs", "ret")) or not all(
                same_arg(x["args"][s], y["args"][s]) for s in slots.get(int(x["nid"], 16), range(4))):
            return x["t_us"], f"ref {describe(x)}\n      got {describe(y)}"
        last = lx


def describe(r):
    if r is None:
        return "nothing"
    return (f"t={r['t_us']} {r.get('thread_name')} {r['name']}({', '.join(hex(v) for v in r['args'])}) = "
            f"{hex(r['ret'] or 0)} {r['strs'] or ''}")


def bisect(args):
    out, good, todo = Path(args.out), functions(args.good), functions([args.native[0]])
    out.mkdir(parents=True, exist_ok=True)
    (out / "culprits.tsv").write_text("")
    todo = without(todo, good)
    serial = iter(range(10 ** 9))
    culprits = []

    def divergence(subset, until_us=None):
        d = out / f"run{next(serial)}"
        why = run(args, d, good + subset, stop_at_us=until_us and until_us + 1000)
        div = first_divergence(Path(args.ref), d, until_us or args.stop_at_us)
        if not args.keep:
            shutil.rmtree(d, ignore_errors=True)
        return div, why

    with ThreadPoolExecutor(args.jobs) as pool:
        while True:
            div, why = divergence(todo)
            if div is None:
                break
            print(f"{len(todo)} functions diverge at {div[0]} us: {why[:160]}\n   {div[1]}", flush=True)
            found = smallest(todo, pool, args.jobs,
                             lambda subset: divergence(without(todo, subset), div[0] + 1)[0] is None)
            print("   culprits: " + " ".join(f"0x{f:08x}" for f in found), flush=True)
            culprits += found
            with open(out / "culprits.tsv", "a") as tsv:
                for f in found:
                    tsv.write(f"0x{f:08x}\t{div[0]}\t{why[:200]}\t{' / '.join(div[1].split(chr(10)))}\n")
            todo = without(todo, found)
    print(f"{len(todo)} functions pass native; {len(culprits)} culprits")
    return int(bool(culprits))


def without(items, drop):
    drop = set(drop)
    return [i for i in items if i not in drop]


def smallest(todo, pool, jobs, enough):
    """ddmin: the smallest subset of todo that is enough, jobs runs at a time."""
    parts = jobs
    while len(todo) > 1:
        size = -(-len(todo) // min(parts, len(todo)))
        chunks = [todo[i:i + size] for i in range(0, len(todo), size)]
        hit = next((c for c, f in zip(chunks, pool.map(enough, chunks)) if f), None)
        if hit is None and len(chunks) > 2:
            rest = [without(todo, c) for c in chunks]
            hit = next((r for r, f in zip(rest, pool.map(enough, rest)) if f), None)
        if hit is not None:
            todo, parts = hit, jobs
        elif size == 1:
            break
        else:
            parts = min(len(todo), len(chunks) * 2)
    return todo


def main():
    argv, extra = sys.argv[1:], []
    if "--" in argv:
        argv, extra = argv[:argv.index("--")], argv[argv.index("--") + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("command", choices=("run", "verify", "compare", "bisect"))
    ap.add_argument("paths", nargs="+")
    ap.add_argument("--gt-native", type=lambda p: Path(p).resolve(), default=ROOT / "work/lanes/bridge/link/cmake/gt_native")
    ap.add_argument("--native", nargs="*", default=[])
    ap.add_argument("--good", nargs="*", default=[])
    ap.add_argument("--ref")
    ap.add_argument("--reached")
    ap.add_argument("--stop-at-us", type=int, default=190000000)
    ap.add_argument("--max-seconds", type=int, default=900)
    ap.add_argument("--save", help="memory stick to start from (copied)")
    ap.add_argument("--input-script", default=str(ROOT / "work/verify/recomp10/input_right_184.txt"))
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--every", action="store_true", help="verify: check every call of each function")
    ap.add_argument("--keep", action="store_true", help="bisect: keep every run directory")
    args = ap.parse_args(argv)
    args.extra, args.out = extra, args.paths[0]
    if args.command == "run":
        print(run(args, args.out, functions(args.native)))
    elif args.command == "verify":
        return verify(args)
    elif args.command == "compare":
        div = first_divergence(Path(args.paths[0]), Path(args.paths[1]))
        print("identical" if div is None else f"{div[0]} us: {div[1]}")
        return int(div is not None)
    else:
        return bisect(args)
    return 0


if __name__ == "__main__":
    sys.exit(main())
