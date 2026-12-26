#!/usr/bin/env python3
"""Replay a recorded scenario and compare the frames at its checkpoints.

  run.py NAME [--exe PATH] [--out DIR] [--save DIR] [--update] [-- extra game flags]

NAME.txt is the input script, NAME.checkpoints.tsv lists `<us> <label> <sha256 of the RGBA frame>`. Its
`# save:` line names the memory stick to start from (copied, never written): a directory under
work/diff/scenario_saves, or `none` for a new game. Guest time does not depend on the host, so the frames
match exactly in the build the scenario was recorded with; --update rewrites the hashes. A session recorded
with drive.py contains per-frame steering, so only a build with the same frame timing replays it.
"""
import argparse
import hashlib
import shutil
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def frame_hash(path):
    """Hash of the decoded pixels, so it does not depend on the PNG encoder."""
    data, at, idat = path.read_bytes(), 8, b""
    while at < len(data):
        n, kind = struct.unpack_from(">I4s", data, at)
        if kind == b"IHDR":
            w, h, _, colour = struct.unpack_from(">IIBB", data, at + 8)
        if kind == b"IDAT":
            idat += data[at + 8 : at + 8 + n]
        at += 12 + n
    raw, bpp = zlib.decompress(idat), {2: 3, 6: 4}[colour]
    rows = [raw[y * (w * bpp + 1) :][: w * bpp + 1] for y in range(h)]
    if any(r[0] for r in rows):
        raise SystemExit(f"{path}: filtered PNG rows are not supported")
    return hashlib.sha256(b"".join(r[1:] for r in rows)).hexdigest()[:16]


def main():
    argv, extra = sys.argv[1:], []
    if "--" in argv:
        i = argv.index("--")
        argv, extra = argv[:i], argv[i + 1 :]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name")
    ap.add_argument("--exe", default=str(ROOT / "work/recomp/build/gt_headless"))
    ap.add_argument("--out", type=Path)
    ap.add_argument("--save", type=Path)
    ap.add_argument("--update", action="store_true")
    a = ap.parse_args(argv)
    out = a.out or ROOT / "work/diff/scenario_runs" / a.name
    tsv = HERE / f"{a.name}.checkpoints.tsv"
    head = [line for line in tsv.read_text().splitlines() if line.startswith("#")]
    marks = [line.split("\t") for line in tsv.read_text().splitlines() if line and not line.startswith("#")]
    save = a.save or next(line.split(":", 1)[1].strip() for line in head if line.startswith("# save:"))
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    ms0 = out / "ms0"
    if str(save) == "none":
        ms0.mkdir()
    else:
        shutil.copytree(save if a.save else ROOT / "work/diff/scenario_saves" / save, ms0)
    shots = [out / f"{int(m[0]) / 1e6:07.1f}_{m[1]}.png" for m in marks]
    cmd = [a.exe, "--no-pace", "--keep-running", "--ge-backend", "exact", "--save-dir", str(ms0),
           "--log", str(out / "run.log"), "--dump-dir", str(out), "--input-script", str(HERE / f"{a.name}.txt"),
           "--stop-at-us", str(int(marks[-1][0]) + 100000)]
    for m, p in zip(marks, shots):
        cmd += ["--dump-frame-at", f"{m[0]}:{p}"]
    t = time.time()
    rc = subprocess.run(cmd + extra, cwd=ROOT).returncode
    wall = time.time() - t
    bad = 0
    for m, p in zip(marks, shots):
        got = frame_hash(p) if p.exists() else "missing"
        ok = got == (m + [""])[2]
        bad += not ok
        print(f"{'ok  ' if ok else 'DIFF'} {int(m[0]) / 1e6:7.1f}s {m[1]}  {got}" + ("" if ok else f" expected {(m + ['-'])[2]}"))
        m[2:] = [got]
    print(f"exit {rc}, {len(marks) - bad}/{len(marks)} checkpoints, {int(marks[-1][0]) / 1e6 / wall:.2f}x real time, frames in {out}")
    if a.update:
        tsv.write_text("\n".join(head + ["\t".join(m) for m in marks]) + "\n")
        return rc
    return 1 if rc or bad else 0


if __name__ == "__main__":
    sys.exit(main())
