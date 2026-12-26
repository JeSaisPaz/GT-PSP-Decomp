#!/usr/bin/env python3
"""Compares the GPU backend with the exact renderer over a scripted run of the native game: the same emulated
moments from both, share of pixels that differ by more than 16 and 48 of 255, and OUT/worst.png (exact | GPU).

usage: tools/ge/gpu_route.py --exe GT_NATIVE --out DIR [--driver dzn|lavapipe] [--times 30,66,...]
Needs DISPLAY (an Xvfb will do) and Pillow. Exit status 1 when a moment has over 0.5 % clearly wrong pixels.
"""
import argparse
import os
import shutil
import subprocess
import sys

from PIL import Image, ImageChops

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TIMES = "4,10,22,30,45,53,59,66,70,74,80,100,125,150,165,178,189,203,216,230,232,234,242"

p = argparse.ArgumentParser()
p.add_argument("--exe", required=True)
p.add_argument("--out", required=True)
p.add_argument("--driver", default="dzn")
p.add_argument("--times", default=TIMES, help="emulated seconds")
p.add_argument("--script", default=ROOT + "/tools/diff/scenarios/race_suzuka_east_native.txt")
p.add_argument("--saves", default=ROOT + "/work/diff/scenario_saves/day331")
p.add_argument("--recomp-list", default=ROOT + "/build/native-g2/recomp.list")
a = p.parse_args()
times = sorted(float(t) for t in a.times.split(","))
out = os.path.abspath(a.out)


def run(kind, extra):
    d = f"{out}/{kind}"
    shutil.rmtree(d, ignore_errors=True)
    shutil.copytree(a.saves, d + "/ms0")
    cmd = [ROOT + "/tools/ge/vulkan_env.sh", a.driver, os.path.abspath(a.exe), "--ram", "32M", "--no-pace", "--ms0", d + "/ms0",
           "--log", d + "/log", "--recomp-list", a.recomp_list, "--input-script", a.script,
           "--stop-at-us", str(int(times[-1] * 1e6) + 200000), *extra]
    for t in times:
        cmd += ["--dump-frame-at", f"{int(t * 1e6)}:{d}/{t:g}.png"]
    with open(d + "/out", "w") as f:
        subprocess.run(cmd, cwd=ROOT, env=dict(os.environ, SDL_AUDIO_DRIVER="dummy"), stdout=f, stderr=subprocess.STDOUT, check=True)


run("exact", [])
run("gpu", ["--window", "--ge-backend", "gpu", "--scale", "1"])
found = []
for t in times:
    exact, gpu = (Image.open(f"{out}/{kind}/{t:g}.png").convert("RGB") for kind in ("exact", "gpu"))
    r, g, b = ImageChops.difference(exact, gpu).split()
    h = ImageChops.lighter(ImageChops.lighter(r, g), b).histogram()
    n = exact.size[0] * exact.size[1]
    wrong = 100 * sum(h[49:]) / n
    print(f"{t:6g} s  over 16: {100 * sum(h[17:]) / n:5.2f} %  over 48: {wrong:5.2f} %")
    found.append((wrong, t, exact, gpu))
found.sort(key=lambda f: -f[0])
sheet = Image.new("RGB", (960, 272 * min(4, len(found))))
for k, (_, _, exact, gpu) in enumerate(found[:4]):
    sheet.paste(exact, (0, 272 * k))
    sheet.paste(gpu, (480, 272 * k))
sheet.save(out + "/worst.png")
sys.exit(found[0][0] > 0.5)
