#!/usr/bin/env python3
"""native_boot_smoke: gt_native with the placeholder module_start boots the real EBOOT and disc,
runs the root thread on its fiber, and writes an HLE trace whose module_start calls match the
recompiled build's. Skips (77) without build/EBOOT.dec.BIN or the ISO."""
import argparse
import json
import subprocess
import sys
import tempfile
from pathlib import Path


def calls(path):
    out = []
    for line in Path(path).read_text().splitlines():
        rec = json.loads(line)
        if rec.get("type") == "call":
            out.append(rec)
    return out


def key(rec):
    return (rec["lib"], rec["nid"], rec["name"], rec["args"][0], rec["thread"], rec["thread_name"], rec["ret"])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--gt-native", required=True)
    ap.add_argument("--repo", required=True)
    args = ap.parse_args()
    repo = Path(args.repo).resolve()
    exe = str(Path(args.gt_native).resolve())
    elf, iso = repo / "build/EBOOT.dec.BIN", repo / "ISO/Gran Turismo.iso"
    if not elf.exists() or not iso.exists():
        print(f"native_boot_smoke: skipped (needs {elf} and {iso})")
        return 77
    failures = []
    with tempfile.TemporaryDirectory(prefix="gt_native_boot_") as tmp:
        tmp = Path(tmp)
        trace = tmp / "trace.jsonl"
        cmd = [exe, "--ram", "32M", "--elf", str(elf), "--game", str(iso), "--ms0", str(tmp / "ms0"),
               "--log", str(tmp / "run.log"), "--trace", str(trace), "--no-pace", "--max-seconds", "30"]
        proc = subprocess.run(cmd, cwd=tmp, capture_output=True, text=True, timeout=120)
        print(proc.stdout, end="")
        print(proc.stderr, end="", file=sys.stderr)
        if proc.returncode not in (0, 2):
            failures.append(f"exit code {proc.returncode}")
        if "stop_reason: deadlock: no ready threads" not in proc.stdout:
            failures.append("root thread did not complete normally")
        log = (tmp / "run.log").read_text()
        for needed in ("[boot] loaded", "placeholder module_start", "[boot] running from entry 0x0880410c"):
            if needed not in log:
                failures.append(f"run.log lacks {needed!r}")
        got = calls(trace)
        want = [("SysMemUserForUser", "0x91de343c", "SysMemUserForUser_0x91de343c", 0x5050010),
                ("SysMemUserForUser", "0xf77d77cb", "sceKernelSetCompilerVersion", 0x30306)]
        if [(c["lib"], c["nid"], c["name"], c["args"][0]) for c in got] != want:
            failures.append(f"unexpected trace calls: {got}")
        if any(c["thread_name"] != "root" or c["ret"] != 0 for c in got):
            failures.append("calls not on the root thread or non-zero result")
        ref = repo / "work/trace/boot_to_first_reads__runtime.jsonl"
        if ref.exists() and len(got) == 2:
            ref_calls = calls(ref)[:2]
            if [key(c) for c in got] != [key(c) for c in ref_calls]:
                failures.append("first two calls differ from the recompiled trace " + str(ref))
            else:
                print(f"native_boot_smoke: first two calls match {ref.name}")
            entry = [json.loads(l) for l in trace.read_text().splitlines() if '"name":"entry"' in l]
            ref_entry = [json.loads(l) for l in ref.read_text().splitlines()[:4] if '"name":"entry"' in l]
            if entry and ref_entry:
                same = entry[0].get("hashes") == ref_entry[0].get("hashes")
                print(f"native_boot_smoke: entry RAM/data hashes {'match' if same else 'differ from'} "
                      f"the recompiled trace (info: that trace may predate current boot code)")
    for f in failures:
        print("FAIL:", f)
    print("native_boot_smoke:", "ok" if not failures else "FAILED")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
