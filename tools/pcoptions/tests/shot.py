#!/usr/bin/env python3
"""Open Options in a headless game with the built-in mod and save a picture of each step.

  shot.py --exe <gt_headless or gt_native> --builtin <dir> --out <png dir> [--save <memstick dir>]

Run from the repository root (the game needs work/psp-fonts). One game, at low priority, on a
private copy of the save. gt_native runs all native.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools/recomp"))
from ctl import Ctl  # noqa: E402


class Game:
    def __init__(self, exe, builtin, save, out, tmp, *extra):
        self.out = out
        shutil.copytree(save, tmp / "ms")
        self.settings_file = out / "settings.json"
        self.settings_file.unlink(missing_ok=True)
        cmd = [str(exe), "--no-pace", "--ge-backend", "exact", "--log", str(tmp / "run.log"),
               "--control", str(tmp / "c.sock"), "--settings", str(self.settings_file)]
        if exe.name == "gt_native":
            # No --recomp-list: no recompiled code is loaded at all, as in the players' build.
            # 64M as the players have it: Options over a race does not fit into the PSP's 32.
            cmd += ["--ram", "64M", "--ms0", str(tmp / "ms")]
        else:
            cmd += ["--keep-running", "--ge-threads", "2", "--save-dir", str(tmp / "ms"),
                    "--dump-dir", str(tmp / "dump")]
        if builtin:
            cmd += ["--builtin", str(builtin)]
        cmd += extra
        self.log = tmp / "out.log"
        self.proc = subprocess.Popen(cmd, cwd=ROOT, stdout=self.log.open("w"), stderr=subprocess.STDOUT,
                                     preexec_fn=lambda: os.nice(19))
        self.c = Ctl(str(tmp / "c.sock"), timeout=60)
        self.c.s.settimeout(900)

    def settings(self):
        return json.loads(self.settings_file.read_text())

    def run(self, seconds):
        self.c.run(int(seconds * 1e6))

    def tap(self, buttons, wait=1.5):
        self.c.cmd("pad " + buttons)
        self.run(0.1)
        self.c.cmd("pad")
        self.run(wait)

    def shot(self, name):
        self.c.cmd(f"shot {self.out / (name + '.png')}")
        print(name, flush=True)

    def boot(self):
        """Title, Start, main menu."""
        self.c.cmd("render off")
        self.run(25.237)
        self.tap("start", 22)
        self.c.cmd("render on")
        self.run(1)

    def open_options(self):
        """From the main menu with the cursor on its first tile."""
        self.tap("down", 1)
        self.tap("cross", 8)


def display_tab(game):
    game.run(3)
    for _ in range(3):
        game.tap("right")
    game.tap("cross")


def pick(game, steps, shot=None):
    """Open the focused list, move `steps` entries, choose."""
    game.tap("cross")
    if shot:
        game.shot(shot)
    for _ in range(abs(steps)):
        game.tap("down" if steps > 0 else "up", 1)
    game.tap("cross")


def walk(game):
    game.boot()
    game.open_options()
    display_tab(game)
    game.shot("1_display")
    game.tap("down")   # Monitor, below the tab
    game.tap("left")   # Screen mode
    pick(game, 2, "2_modes")
    game.tap("right")
    pick(game, 1, "3_monitors")
    game.tap("down")   # Look
    game.tap("left")   # Resolution
    pick(game, 1, "4_resolutions")
    game.tap("right")
    pick(game, 1)      # Enhanced
    game.tap("down")   # Texture filter
    pick(game, 4, "5_filters")
    game.tap("left")   # Clear air
    pick(game, -1)     # Off
    game.tap("down")   # Frame rate
    pick(game, 2, "6_rates")
    game.tap("right")  # Sharp textures
    pick(game, 2, "6b_sharp")
    game.tap("down")   # Colour grading
    pick(game, 1)
    game.tap("left")   # Anti-aliasing
    pick(game, -1, "6c_aa")  # FXAA
    game.tap("down")   # Bloom
    pick(game, 1)
    game.tap("right")  # Vignette
    pick(game, 1)
    game.shot("7_changed")
    # OK: circle moves the focus to Cancel, left of it is OK; confirm.
    game.tap("circle")
    game.tap("left")
    game.tap("cross", 3)
    game.shot("8_save_prompt")
    game.tap("cross", 25)
    stored = game.settings()
    expected = {"renderer": "gpu", "screen_mode": "fullscreen", "monitor": 1, "resolution": 720,
                "anisotropy": 16, "clear_air": False, "fps": 144, "upscale_textures": 2,
                "antialiasing": 1, "colour_grade": 1, "bloom": 1, "vignette": 1}
    assert {k: stored.get(k) for k in expected} == expected, stored
    # Second visit: the page shows what was stored.
    game.tap("cross", 8)
    display_tab(game)
    game.shot("9_stored")
    # "Restore Default" is the last thing down the page; then Cancel leaves the file alone.
    for _ in range(7):
        game.tap("down")
    game.tap("cross")
    game.shot("10_restored")
    game.tap("circle")
    game.tap("cross", 25)
    game.shot("11_cancelled")   # no question: nothing of the game's own changed
    assert game.settings() == stored, game.settings()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True, type=Path)
    ap.add_argument("--builtin", type=Path)
    ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--save", type=Path, default=ROOT / "work/diff/scenario_saves/day331")
    args = ap.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    profiles = ROOT / "work/recomp/profiles"
    had_profiles = profiles.exists()
    with tempfile.TemporaryDirectory() as tmp:
        game = Game(args.exe.resolve(), args.builtin and args.builtin.resolve(), args.save, args.out.resolve(),
                    Path(tmp))
        try:
            walk(game)
            game.c.quit()
            game.proc.wait(60)
            print(*[l for l in (Path(tmp) / "run.log").read_text(errors="replace").splitlines()
                    if "[native]" in l], sep="\n")
        except Exception:
            sys.stderr.write(game.log.read_text(errors="replace")[-3000:])
            raise
        finally:
            if game.proc.poll() is None:
                game.proc.kill()
    if profiles.exists() and not had_profiles:
        sys.exit("the built-in mod moved the save folder: work/recomp/profiles appeared")


if __name__ == "__main__":
    main()
