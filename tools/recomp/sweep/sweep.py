#!/usr/bin/env python3
"""Load every car or every track in the recompiled or native build and record what happens.

  sweep.py cars|tracks --exe EXE --save MEMSTICK --out DIR [--first N] [--last N] [--step N] [--ge-threads N] [--fresh]
  sweep.py sheet cars|tracks --out DIR [--tags b,d] [--cols 10] [--width 160]

One session boots to Single Player with mod.mjs's scripts, then each item runs in a forked child, one at a
time: OK, Starting Grid, Start, first seconds of the race. DIR gets sweep.tsv (kind, index, label, result, notes)
and img/KIND_INDEX_TAG.jpg: m Starting Grid, a the player's car before the start, n the same without the cars'
bodies, b the start, c and d later.
"ok" means the race started and ran without a fault and, for cars, that the player's car is in the picture:
a and n must differ in BODY. "invisible": they do not. The pictures still need a look.
MEMSTICK is a copy of a memory stick whose save can press OK in Single Player (any car and track chosen).
--fresh boots every item in a process of its own, for a program that cannot fork (gt_native, through
tools/native/scenario_exe.sh). Needs Pillow.
"""
import argparse
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageStat

REPO = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(REPO / "tools/recomp"))
from ctl import Ctl  # noqa: E402

TABLE = {"cars": "GENERIC_CAR", "tracks": "COURSE"}
FIELD = ["c12_03", "rs6_02", "n360_67", "_120d_04"]  # the cars of a track run, player last
CAR_TRACK = "seoul_ps2"
MAGIC = [0x5A170001 + i for i in range(5)]
# main menu -> Single Player; START skips the opening movie
INPUTS = "25237097 25337197 start\n47843008 47943108 left\n48944107 49044207 left\n50045207 50145307 cross\n"
MENU_READY_US = 58_700_000
BODY = (190, 108, 300, 128)  # picture a: bonnet and windscreen; without a body the driver stands above it, the shadow lies below
BODY_MIN = 20  # percent of BODY that must change
START_BUTTON = (140, 250, 156, 262)  # Starting Grid: dark while loading, bright green when Start works


def labels(kind):
    """Row labels in the order of MSpecDB's code lists (the .idi index file)."""
    d = (REPO / "extracted/vol/specdb/GT_PSP_JP2817" / (TABLE[kind] + ".idi")).read_bytes()
    n = struct.unpack_from("<I", d, 4)[0]
    base = 16 + 8 * n
    out = []
    for i in range(n):
        off = base + struct.unpack_from("<I", d, 16 + 8 * i)[0]
        out.append(d[off + 2:off + 1 + struct.unpack_from("<H", d, off)[0]].decode("ascii"))
    return out


class Sweep:
    def __init__(self, args):
        self.args, self.out = args, Path(args.out).resolve()
        (self.out / "img").mkdir(parents=True, exist_ok=True)
        (self.out / "logs").mkdir(parents=True, exist_ok=True)
        self.tmp = Path(tempfile.mkdtemp(prefix="run_", dir=self.out))
        self.cars, self.tracks = labels("cars"), labels("tracks")
        self.car_sizes = {f.stat().st_size for f in (REPO / "extracted/vol/car/race").iterdir()}
        root = self.tmp / "root"  # the executable reads mods/ and the game data from its working directory
        root.mkdir()
        for entry in REPO.iterdir():
            if entry.name not in (".git", "mods"):
                (root / entry.name).symlink_to(entry)
        subprocess.run(["node", str(REPO / "tools/recomp/sweep/mod.mjs"), str(root / "mods/sweep")], check=True)
        (self.tmp / "in.txt").write_text(INPUTS)
        self.root = root
        if not args.fresh:
            self.boot()

    def boot(self):
        """Start the game and bring it to Single Player."""
        args = self.args
        self.log = self.tmp / "boot.log"
        (self.tmp / "s").unlink(missing_ok=True)
        shutil.rmtree(self.tmp / "ms", ignore_errors=True)
        shutil.copytree(args.save, self.tmp / "ms")
        self.proc = subprocess.Popen(
            [os.path.abspath(args.exe), "--no-pace", "--keep-running", "--ge-backend", "exact", "--ge-threads",
             str(args.ge_threads), "--mods", "--save-dir", str(self.tmp / "ms"), "--log", str(self.log),
             "--dump-dir", str(self.tmp), "--control", str(self.tmp / "s"), "--input-script", str(self.tmp / "in.txt")],
            cwd=self.root, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        self.parent = Ctl(str(self.tmp / "s"), timeout=30)
        self.parent.s.settimeout(120)
        self.parent.cmd("render off")
        self.parent.run(MENU_READY_US)
        self.parent.cmd(f"ram {self.tmp / 'ram'}")
        ram = (self.tmp / "ram").read_bytes()
        self.slots = []
        for m in MAGIC:
            at = [x.start() for x in re.finditer(re.escape(struct.pack("<I", m)), ram)]
            if len(at) != 1:
                sys.exit(f"constant {m:#x} found {len(at)} times: the Single Player script is not loaded")
            self.slots.append(0x08000000 + at[0])
        self.known = set(re.findall(r"unimplemented\] (\S+)", self.log.read_text(errors="replace")))

    def ready(self, image):
        return ImageStat.Stat(image.crop(START_BUTTON)).mean[1] > 65

    def car_draws(self, c):
        """(address, word) of the GE PRIM commands in the race models of the cars, as they lie in guest RAM."""
        c.cmd(f"ram {self.tmp / 'ram'}")
        ram = (self.tmp / "ram").read_bytes()
        found = []
        for m in re.finditer(b"3LDM", ram):
            size, _, flags = struct.unpack_from("<3I", ram, m.start() + 4) if m.start() + 16 <= len(ram) else (0, 0, 0)
            if size in self.car_sizes and flags >> 31:  # bit 31: relocated, so in use
                words = struct.unpack_from(f"<{size // 4}I", ram, m.start())
                found += [(0x08000000 + m.start() + 4 * k, w) for k, w in enumerate(words)
                          if w & 0xFFF80000 == 0x04000000 and w & 0xFFFF]
        return found

    def car_drawn(self, c, shot):
        """Percent of BODY that changes when the cars' models draw nothing for a moment."""
        draws = self.car_draws(c)
        if not draws:
            raise RuntimeError("no car model found in guest RAM")
        before = shot(us=50000)
        for addr, _ in draws:
            c.cmd(f"poke {addr:#x} 00000000")
        without = shot("n", us=50000)
        for addr, w in draws:
            c.cmd(f"poke {addr:#x} {struct.pack('<I', w).hex()}")
        changed = ImageChops.difference(before.crop(BODY), without.crop(BODY)).convert("L").point(lambda v: 255 * (v > 12))
        return round(ImageStat.Stat(changed).mean[0] / 2.55)

    def faults(self, log):
        return [m[:160] for m in re.findall(r"^.*(?:\[error\]|\[crash\] (?:SIG|#[0-3] )|alloc \w+ failed).*$", log, re.M)[:5]]

    def item(self, kind, i):
        if kind == "tracks":
            codes = [self.cars.index(c) for c in FIELD] + [i]
        else:
            codes = [(i + k) % len(self.cars) for k in (1, 2, 3, 0)] + [self.tracks.index(CAR_TRACK)]
        notes = []
        if self.args.fresh:
            try:
                self.boot()
            except (RuntimeError, OSError) as e:
                self.proc.kill()
                self.proc.wait()
                text = self.log.read_text(errors="replace") if self.log.exists() else ""
                self.save_log(kind, i, text)
                return "crash", [f"before Single Player: {e}"] + self.faults(text)
            c, log = self.parent, self.log
        else:
            sock, log = self.tmp / "c", self.tmp / "c.log"
            for f in (sock, log):
                f.unlink(missing_ok=True)
            self.parent.cmd(f"fork {sock} {log}")
            c = Ctl(str(sock))

        def shot(tag=None, us=200000):
            c.cmd("render on")
            c.run(us)
            c.cmd(f"shot {self.tmp / 'shot.png'}")
            c.cmd("render off")
            with Image.open(self.tmp / "shot.png") as im:
                im = im.convert("RGB")
            if tag:
                im.save(self.out / "img" / f"{kind}_{i:03d}_{tag}.jpg", quality=88)
            return im

        try:
            for addr, v in zip(self.slots, codes):
                c.cmd(f"poke {addr:#x} {struct.pack('<I', v).hex()}")
            c.tap("cross", 100000, 14_000_000)
            waited = 14
            while not self.ready(shot("m")):
                c.run(1_800_000)
                waited += 2
                if waited > 80:
                    raise TimeoutError("still loading after 80 s")
            notes.append(f"loaded in {waited} s")
            c.tap("cross", 100000, 2_800_000)
            shot("a")
            drawn = self.car_drawn(c, shot) if kind == "cars" else 100
            if kind == "cars":
                notes.append(f"car {drawn} %")
            c.run(3_500_000)
            start = shot("b")
            c.cmd("pad r")
            c.run(6_000_000 if kind == "tracks" else 1_500_000)
            later = shot("c")
            if kind == "tracks":
                c.run(6_000_000)
                shot("d")
            moved = sum(ImageStat.Stat(ImageChops.difference(start, later)).mean)
            result = "hang" if moved <= 1.0 else "invisible" if drawn < BODY_MIN else "ok"
        except TimeoutError as e:
            result = "hang"
            notes.append(str(e))
        except (RuntimeError, OSError) as e:
            result = "crash"
            notes.append(str(e))
        if result == "hang" and self.args.fresh:
            try:
                self.proc.send_signal(signal.SIGSEGV)
                self.proc.wait(timeout=5)
            except (OSError, subprocess.TimeoutExpired):
                pass
        c.quit()
        if self.args.fresh:
            try:
                self.proc.wait(timeout=30)
            except subprocess.TimeoutExpired:
                self.proc.kill()
                self.proc.wait()
        text = log.read_text(errors="replace") if log.exists() else ""
        self.save_log(kind, i, text)
        notes += ["unimplemented " + n for n in sorted(set(re.findall(r"unimplemented\] (\S+)", text)) - self.known)]
        notes += self.faults(text)
        return result, notes

    def save_log(self, kind, i, text):
        (self.out / "logs" / f"{kind}_{i:03d}.log").write_text(text, errors="replace")

    def close(self):
        if not self.args.fresh:
            self.parent.quit()
            self.proc.wait(timeout=30)
        shutil.rmtree(self.tmp)


def run(args):
    names = labels(args.what)
    sweep = Sweep(args)
    try:
        with open(sweep.out / "sweep.tsv", "a") as tsv:
            for i in range(args.first, min(args.last, len(names)), args.step):
                result, notes = sweep.item(args.what, i)
                line = "\t".join([args.what, str(i), names[i], result, "; ".join(notes)])
                print(line, flush=True)
                tsv.write(line + "\n")
                tsv.flush()
    finally:
        sweep.close()


def sheet(args):
    w, h, out = args.width, args.width * 272 // 480, Path(args.out)
    cells = [(f"{i} {name.removesuffix('_ps2')}", p) for i, name in enumerate(labels(args.kind)) for t in args.tags.split(",")
             if (p := out / "img" / f"{args.kind}_{i:03d}_{t}.jpg").exists()]
    canvas = Image.new("RGB", (w * args.cols, (h + 12) * -(-len(cells) // args.cols)))
    draw = ImageDraw.Draw(canvas)
    for n, (text, path) in enumerate(cells):
        x, y = w * (n % args.cols), (h + 12) * (n // args.cols)
        with Image.open(path) as im:
            canvas.paste(im.resize((w, h)), (x, y + 12))
        draw.text((x + 2, y), text, fill=(255, 255, 0))
    canvas.save(out / f"{args.kind}_sheet.png")
    print(out / f"{args.kind}_sheet.png", canvas.size, len(cells), "frames")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", choices=["cars", "tracks", "sheet"])
    p.add_argument("kind", nargs="?", choices=["cars", "tracks"])
    p.add_argument("--out", required=True)
    p.add_argument("--exe")
    p.add_argument("--save")
    p.add_argument("--first", type=int, default=0)
    p.add_argument("--last", type=int, default=1 << 30)
    p.add_argument("--step", type=int, default=1)
    p.add_argument("--fresh", action="store_true")
    p.add_argument("--ge-threads", type=int, default=4)
    p.add_argument("--tags", default="b")
    p.add_argument("--cols", type=int, default=10)
    p.add_argument("--width", type=int, default=160)
    args = p.parse_args()
    if args.what == "sheet":
        if not args.kind:
            p.error("sheet needs cars or tracks")
        sheet(args)
    else:
        if not (args.exe and args.save):
            p.error("--exe and --save are required")
        run(args)


if __name__ == "__main__":
    main()
