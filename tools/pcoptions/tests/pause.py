#!/usr/bin/env python3
"""Options from the pause menu of a race: OK with a changed setting in one race, Cancel in another. Both
races are then driven to the finish, through the results and back to the main menu.

  pause.py --exe <gt_native> --builtin <dir> --out <dir>

Run from the repository root, like shot.py.
"""
import argparse
import sys
import tempfile
from pathlib import Path

from shot import ROOT, Game, pick

sys.path[:0] = [str(ROOT / "tools/recomp"), str(ROOT / "tools/native")]
import drive  # noqa: E402
from drive_race import AFTER, SCENARIOS  # noqa: E402


LINE = str(SCENARIOS / "suzuka_east.line.json")


def quiet(_):
    pass


def controls_tab(game):
    game.tap("right")
    game.tap("cross")


def drive_a_while(game):
    """From power on into a race of the save day331, 20 s down the road."""
    game.c.cmd("render off")
    for line in (SCENARIOS / "race_suzuka_east_native.txt").read_text().splitlines():
        start, end, *pad = line.split() if line[0].isdigit() else (0, 0)
        if int(end) > 74_500_000:
            break
        if pad:
            game.c.run(int(start) - game.c.run(0))
            game.c.cmd("pad " + " ".join(pad))
            game.c.run(int(end) - game.c.run(0))
            game.c.cmd("pad")
    game.c.run(74_500_000 - game.c.run(0))
    drive.drive(game.c, LINE, 20, "R", "L", log=quiet)  # this save's keys


def run(exe, builtin, save, out, tmp, keep):
    out.mkdir(parents=True, exist_ok=True)
    (out / "controls.ini").unlink(missing_ok=True)
    game = Game(exe, builtin, save, out, tmp, "--controls", str(out / "controls.ini"))
    try:
        drive_a_while(game)
        game.c.cmd("render on")
        game.tap("start", 2)
        game.tap("right", 0.5)
        game.tap("right", 0.5)
        game.shot("1_paused")
        for visit in (1, 2):
            game.tap("cross", 6)
            game.shot(f"2_options_{visit}")
            game.tap("start")              # does not end the pause under the page
            controls_tab(game)
            for _ in range(4):
                game.tap("down")
            game.tap("right")
            pick(game, 2)                  # Stick dead zone or Full pedal at, as the cursor went
            game.shot(f"3_changed_{visit}")
            game.tap("circle")
            if keep and visit == 1:
                game.tap("left")
                game.tap("cross", 3)
                game.shot("4_question")
            game.tap("cross", 3)
            game.shot(f"5_menu_{visit}")
        changed = game.settings_file.exists() and game.settings()
        print(changed)
        assert bool(changed) == keep, "OK stores the settings, Cancel does not"
        game.tap("left", 0.5)
        game.tap("left", 0.5)
        game.tap("cross", 3)
        game.shot("6_continued")
        game.c.cmd("render off")
        drive.drive(game.c, LINE, 180, "R", "L", log=quiet)  # OK left the save's keys as they were
        finish = game.c.run(0)
        game.c.cmd("render on")
        for n, (wait, button) in enumerate(AFTER):
            game.run(wait)
            game.shot(f"7_after_{n:02}")
            game.tap(button, 0.1)
        game.run(11)
        game.shot("8_main_menu")
        print(f"finished at {finish / 1e6:.1f} s")
        game.c.quit()
        game.proc.wait(60)
        assert game.proc.returncode == 0, game.proc.returncode
    except Exception:
        print(game.log.read_text(errors="replace")[-3000:])
        raise
    finally:
        if game.proc.poll() is None:
            game.proc.kill()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True, type=Path)
    ap.add_argument("--builtin", required=True, type=Path)
    ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--save", type=Path, default=ROOT / "work/diff/scenario_saves/day331")
    args = ap.parse_args()
    for name, keep in (("ok", True), ("cancel", False)):
        with tempfile.TemporaryDirectory() as tmp:
            run(args.exe.resolve(), args.builtin.resolve(), args.save, args.out.resolve() / name, Path(tmp), keep)


if __name__ == "__main__":
    main()
