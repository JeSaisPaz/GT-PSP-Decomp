#!/usr/bin/env python3
"""Cross-check the decoded title-card frame against PPSSPP's emu_title.png.

Runs avc_decode_tests to dump frames around the title card (3730 0-based in
the opening_us.pmf output order), then reports RGB PSNR / differing pixels.
Requires Pillow; game PSMF and reference image are local-only.
"""
import argparse
import math
import os
import subprocess
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
DEFAULT_PSMF = os.path.join(REPO, "extracted", "vol", "movie", "gt5m", "opening_us.pmf")
DEFAULT_REF = os.path.join(REPO, "obsidian", "assets", "screens", "emu_title.png")
TITLE_CANDIDATES = list(range(3728, 3735))
EXPECTED_BEST = 3730


def psnr(a, b):
    pa, pb = a.load(), b.load()
    w, h = a.size
    mse = 0
    mad = 0
    maxd = 0
    different = 0
    for y in range(h):
        for x in range(w):
            p = pa[x, y]
            q = pb[x, y]
            d0 = p[0] - q[0]
            d1 = p[1] - q[1]
            d2 = p[2] - q[2]
            mse += d0 * d0 + d1 * d1 + d2 * d2
            mad += abs(d0) + abs(d1) + abs(d2)
            md = max(abs(d0), abs(d1), abs(d2))
            maxd = max(maxd, md)
            if md:
                different += 1
    n = w * h * 3
    val = 99.0 if mse == 0 else 10.0 * math.log10(255.0 * 255.0 / (mse / n))
    return val, mad / n, maxd, different


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", default=os.path.join(REPO, "work", "avc", "avc_decode_tests"))
    ap.add_argument("--psmf", default=DEFAULT_PSMF)
    ap.add_argument("--ref", default=DEFAULT_REF)
    ap.add_argument("--dump-dir", default=os.path.join(REPO, "work", "avc", "title_frames"))
    ap.add_argument("--skip-run", action="store_true")
    args = ap.parse_args()

    if not os.path.exists(args.psmf):
        print("SKIP: PSMF not found:", args.psmf)
        return 77
    from PIL import Image  # a machine without the disc needs no Pillow to skip this
    os.makedirs(args.dump_dir, exist_ok=True)
    if not args.skip_run:
        cmd = [args.bin, "--psmf", args.psmf, "--dump-dir", args.dump_dir]
        for n in TITLE_CANDIDATES:
            cmd += ["--dump-frame", str(n)]
        proc = subprocess.run(cmd, capture_output=True, text=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL: decoder test exited", proc.returncode)
            return 1

    ref = Image.open(args.ref).convert("RGB")
    results = []
    for n in TITLE_CANDIDATES:
        p = os.path.join(args.dump_dir, f"frame_{n:04d}.ppm")
        if not os.path.exists(p):
            continue
        im = Image.open(p).convert("RGB")
        val, mad, maxd, diff = psnr(im, ref)
        results.append((val, n, mad, maxd, diff))
        print(f"frame {n}: PSNR {val:.2f} dB  MAD {mad:.3f}  max {maxd}  diffpx {diff}")
    if not results:
        print("FAIL: no dumped title frames found")
        return 1
    best = max(results, key=lambda r: r[0])
    print(f"best frame {best[1]}: PSNR {best[0]:.2f} dB (expected {EXPECTED_BEST})")
    # Threshold leaves margin for the provisional YUV->RGB/GE presentation
    # difference; the decoded bitstream frame is the title card.
    if best[1] != EXPECTED_BEST or best[0] < 45.0:
        print("FAIL: title frame mismatch")
        return 1
    print("PASS: title card matched")
    return 0


if __name__ == "__main__":
    sys.exit(main())
