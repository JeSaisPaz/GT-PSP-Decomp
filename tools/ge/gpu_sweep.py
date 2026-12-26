#!/usr/bin/env python3
"""Compares the GPU backend with the exact renderer all over the game. The recompiled build plays; at many moments it
records the GE work of a few frames (control command gerec), which gpu_compare then draws both ways.

usage: gpu_sweep.py scenario NAME... [--every 4]   tools/diff/scenarios/NAME.txt from start to end
       gpu_sweep.py tracks [--first N] [--last N]  a race on each track: before the start, after it, further on
  --exe GT_HEADLESS --compare GPU_COMPARE --out DIR [--driver dzn|lavapipe] [--limit 0.3]

OUT/results.tsv gets a line per moment: name, moment, share of pixels off by more than 16 and by more than 48 of 255.
OUT/NAME.jpg shows them all, exact beside GPU. Recordings with more than --limit % clearly wrong pixels are kept.
Draw states missing from gpu_ge_pipelines.inc are printed. Needs Pillow.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from PIL import Image, ImageDraw

REPO = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(REPO / "tools/recomp"), str(REPO / "tools/recomp/sweep")]
from ctl import Ctl  # noqa: E402

FRAMES = 3


def record(ctl, path):
    """The next frames' GE work; drawing is on before that so that the framebuffers hold what they should."""
    ctl.cmd("render on")
    ctl.run(120_000)
    ctl.cmd(f"gerec {path} {FRAMES}")
    ctl.run(80_000)
    ctl.cmd("render off")


class Compare:
    def __init__(self, a):
        self.a, self.missing = a, set()
        self.tsv = open(a.out / "results.tsv", "a")

    def draw(self, path):  # one process each: dzn crashes when a process opens a second device
        return subprocess.run([str(REPO / "tools/ge/vulkan_env.sh"), self.a.driver, str(self.a.compare), "--frames", str(FRAMES), "--out",
                               str(self.a.tmp), str(path)], cwd=REPO, capture_output=True, text=True, errors="replace")

    def __call__(self, name, moments):
        """moments: [(label, recording)]; compares, reports and deletes them."""
        moments = [(label, p) for label, p in moments if p.exists() and p.stat().st_size > 0]
        if not moments:
            print(f"{name}: nothing recorded", flush=True)
            return
        found = {}
        with ThreadPoolExecutor(3) as pool:
            for (label, path), run in zip(moments, pool.map(self.draw, [p for _, p in moments])):
                for state in set(re.findall(r"not in gpu_ge_pipelines.inc: (.*)", run.stderr)) - self.missing:
                    self.missing.add(state)
                    print(f"{name}\t{label}\tmissing from gpu_ge_pipelines.inc: {state}", flush=True)
                if m := re.search(rf"frame {FRAMES}: .*?, ([\d.]+)% by more than 16, ([\d.]+)% by more than 48", run.stdout):
                    found[path.name] = float(m[1]), float(m[2])
                else:
                    print(f"{name}\t{label}\tgpu_compare ended with {run.returncode}: {run.stderr.strip().splitlines()[-1:]}", flush=True)
        cells = []
        for label, path in moments:
            pictures = {k: self.a.tmp / f"{path.name}.{FRAMES}.{k}.png" for k in ("exact", "gpu", "diff")}
            if path.name not in found:
                path.unlink()
                continue
            near, wrong = found[path.name]
            self.tsv.write(f"{name}\t{label}\t{near}\t{wrong}\n")
            cells.append((label, near, wrong, *(Image.open(pictures[k]).convert("RGB") for k in ("exact", "gpu"))))
            if wrong > self.a.limit:
                print(f"{name}\t{label}\tover 16: {near} %\tover 48: {wrong} %", flush=True)
                keep = self.a.out / "bad"
                keep.mkdir(exist_ok=True)
                shutil.move(path, keep / f"{name}.{label}.gerec")
                for k, p in pictures.items():
                    shutil.copy(p, keep / f"{name}.{label}.{k}.png")
            path.unlink(missing_ok=True)
            for p in pictures.values():
                p.unlink()
        self.tsv.flush()
        if not cells:
            return
        cols, w, h = 5, 384, 122
        sheet = Image.new("RGB", (w * cols, h * -(-len(cells) // cols)))
        draw = ImageDraw.Draw(sheet)
        for i, (label, near, wrong, exact, gpu) in enumerate(cells):
            x, y = w * (i % cols), h * (i // cols)
            sheet.paste(exact.resize((191, 108)), (x, y + 13))
            sheet.paste(gpu.resize((191, 108)), (x + 191, y + 13))
            draw.text((x + 2, y), f"{label}: {near} / {wrong} %", fill=(255, 90, 90) if wrong > self.a.limit else (255, 255, 0))
        sheet.save(self.a.out / f"{name}.jpg", quality=88)
        print(f"{name}: {len(cells)} moments, worst {max(c[2] for c in cells)} % clearly wrong", flush=True)


def scenario(a, compare, name):
    base = REPO / "tools/diff/scenarios" / name
    text = Path(f"{base}.txt").read_text()
    head = Path(f"{base}.checkpoints.tsv").read_text() if Path(f"{base}.checkpoints.tsv").exists() else ""
    save = (re.findall(r"^# save: (\S+)", head, re.M) or ["day331"])[0]
    end = max(int(line.split()[1]) for line in text.splitlines() if line and line[0] != "#")
    d = a.tmp / name
    shutil.rmtree(d, ignore_errors=True)
    d.mkdir()
    if save == "none":
        (d / "ms").mkdir()
    else:
        shutil.copytree(REPO / "work/diff/scenario_saves" / save, d / "ms")
    game = subprocess.Popen([str(a.exe), "--no-pace", "--keep-running", "--ge-backend", "exact", "--ge-threads", "4", "--save-dir", str(d / "ms"),
                             "--log", str(d / "log"), "--dump-dir", str(d), "--control", str(d / "s"), "--input-script", f"{base}.txt"],
                            cwd=REPO, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    ctl = Ctl(str(d / "s"), timeout=60)
    ctl.cmd("render off")
    now, moments = 0, []
    try:
        for t in range(int(a.first * 1e6) or 3_000_000, end + 6_000_000, int(a.every * 1e6)):
            if t > now:
                now = ctl.run(t - now)
            path = d / f"{name}.{t // 1000}.gerec"
            record(ctl, path)
            now = ctl.run(0)
            moments.append((f"{t / 1e6:g}s", path))
            if len(moments) == 40:  # 35 MB each
                compare(f"{name}.{moments[0][0]}", moments)
                moments = []
    except RuntimeError as e:
        print(f"{name}: stopped at {now / 1e6:.1f} s: {e}", flush=True)
    game.kill()
    game.wait()
    if moments:
        compare(f"{name}.{moments[0][0]}", moments)
    shutil.rmtree(d)


def tracks(a, compare):
    import sweep
    s = sweep.Sweep(argparse.Namespace(exe=str(a.exe), save=str(a.save), out=str(a.tmp), ge_threads=4))
    for i in range(int(a.first), min(a.last, len(s.tracks))):
        sock, log = s.tmp / "c", s.tmp / "c.log"
        for f in (sock, log):
            f.unlink(missing_ok=True)
        s.parent.cmd(f"fork {sock} {log}")
        c = Ctl(str(sock), timeout=60)
        name, moments = f"{i:02d}_{s.tracks[i]}", []

        def moment(label):
            path = a.tmp / f"track{i:02d}_{label}.gerec"
            record(c, path)
            moments.append((label, path))

        def ready():
            c.cmd("render on")
            c.run(200_000)
            c.cmd(f"shot {s.tmp / 'shot.png'}")
            c.cmd("render off")
            with Image.open(s.tmp / "shot.png") as im:
                return s.ready(im.convert("RGB"))

        try:
            for address, code in zip(s.slots, [s.cars.index(x) for x in sweep.FIELD] + [i]):
                c.cmd(f"poke {address:#x} {code.to_bytes(4, 'little').hex()}")
            c.tap("cross", 100_000, 14_000_000)
            for _ in range(35):
                if ready():
                    break
                c.run(1_800_000)
            else:
                raise RuntimeError("still loading after 80 s")
            c.tap("cross", 100_000, 2_800_000)
            moment("grid")
            c.run(3_500_000)
            c.cmd("pad r")
            for k in range(a.moments):
                c.run(int(a.every * 1e6))
                moment(f"drive{k + 1}")
        except (RuntimeError, OSError) as e:
            print(f"{name}: {e}", flush=True)
        try:
            c.quit()
        except (RuntimeError, OSError):
            pass
        compare(name, moments)
    s.close()


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", choices=["scenario", "tracks"])
    p.add_argument("names", nargs="*")
    p.add_argument("--exe", type=Path, required=True)
    p.add_argument("--compare", type=Path, required=True)
    p.add_argument("--out", type=Path, required=True)
    p.add_argument("--driver", default="dzn")
    p.add_argument("--limit", type=float, default=0.3)
    p.add_argument("--every", type=float, default=4, help="seconds between moments")
    p.add_argument("--first", type=float, default=0, help="track number, or second of the scenario")
    p.add_argument("--last", type=int, default=1 << 30)
    p.add_argument("--moments", type=int, default=3, help="per track, after the start")
    p.add_argument("--save", type=Path, default=REPO / "work/diff/scenario_saves/day331")
    a = p.parse_args()
    for k in ("exe", "compare", "out", "save"):
        setattr(a, k, getattr(a, k).absolute())
    a.tmp = a.out / "tmp"
    a.tmp.mkdir(parents=True, exist_ok=True)
    compare = Compare(a)
    if a.what == "tracks":
        tracks(a, compare)
    else:
        for name in a.names:
            scenario(a, compare, name)


if __name__ == "__main__":
    main()
