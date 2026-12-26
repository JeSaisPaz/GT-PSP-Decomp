#!/usr/bin/env python3
"""The Game, Controls, Sound and Display pages in English, French and Spanish, press-to-set
and "Restore default", with a save that has a key map of its own.

  pages.py --exe <gt_native> --builtin <dir> --out <dir>

Run from the repository root, like shot.py.
"""
import argparse
import tempfile
from pathlib import Path

from shot import ROOT, Game, pick


def binding(path, button):
    return next(l.split("=", 1)[1].strip() for l in path.read_text().splitlines() if l.startswith(button + " "))


def tab(game, index):
    """From the freshly opened screen, with the cursor on the first tab."""
    game.run(3)
    for _ in range(index):
        game.tap("right")
    game.tap("cross")


def cancel(game):
    game.tap("circle")
    game.tap("cross", 6)


def run(exe, builtin, save, out, tmp, language):
    out.mkdir(parents=True, exist_ok=True)
    controls = out / "controls.ini"
    controls.unlink(missing_ok=True)
    game = Game(exe, builtin, save, out, tmp, "--controls", str(controls), "--psp-language", language)
    try:
        game.boot()
        game.open_options()
        game.run(3)
        game.shot("game")
        for _ in range(4):
            game.tap("down")
        game.shot("game_scrolled")
        cancel(game)
        game.open_options()
        game.run(3)
        game.tap("right")
        game.tap("cross")
        game.shot("controls")
        game.tap("down")          # the row below the tab: Brake
        game.tap("cross")
        game.tap("down", 1)       # "Change"
        game.tap("cross")
        game.shot("waiting")
        game.c.cmd("key W")
        game.run(1)
        game.shot("bound")
        # This save's own key map brakes with L, so that is the button the key goes to.
        assert binding(controls, "l") == "PadLeftShoulder, W", controls.read_text()
        cancel(game)
        assert binding(controls, "l") == "Q, PadLeftShoulder", controls.read_text()

        # Bound again and kept with OK, with another dead zone.
        game.open_options()
        tab(game, 1)
        game.shot("after_cancel")
        game.tap("down")
        game.tap("cross")
        game.tap("down", 1)
        game.tap("cross")
        game.c.cmd("key W")
        game.run(1)
        for _ in range(3):
            game.tap("down")      # Pause
        game.tap("right")         # Stick dead zone
        pick(game, 1)             # 25%
        game.tap("down")
        game.tap("left")          # Full pedal at
        pick(game, 5, "pedal")    # 50%
        game.shot("controls_scrolled")
        game.tap("circle")
        game.tap("left")
        game.tap("cross", 3)      # OK
        game.tap("cross", 25)     # "save?" yes
        assert binding(controls, "l") == "PadLeftShoulder, W", controls.read_text()
        assert game.settings()["pad_deadzone"] == 25, game.settings()
        assert game.settings()["pedal_full_at"] == 50, game.settings()

        # "Restore default" gives the keys and the PSP's own key map: square brakes.
        game.open_options()
        tab(game, 1)
        game.shot("kept")
        for _ in range(5):
            game.tap("down")
        game.tap("left")
        game.tap("left")
        game.tap("down")          # Keys and buttons, the last row
        pick(game, 1, "restore")
        game.tap("circle")
        game.tap("left")
        game.tap("cross", 3)      # OK
        game.tap("cross", 25)
        assert binding(controls, "l") == "Q, PadLeftShoulder", controls.read_text()
        game.open_options()
        tab(game, 1)
        game.shot("restored")
        cancel(game)

        game.open_options()
        tab(game, 2)
        game.shot("sound")
        for _ in range(4):
            game.tap("down")
        game.shot("sound_scrolled")
        cancel(game)
        game.open_options()
        tab(game, 3)
        game.shot("display")
        for _ in range(4):
            game.tap("down")
        game.shot("display_scrolled")
        cancel(game)
        game.c.quit()
        game.proc.wait(60)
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
    for name, language in (("gb", "1"), ("fr", "2"), ("es", "3")):
        with tempfile.TemporaryDirectory() as tmp:
            run(args.exe.resolve(), args.builtin.resolve(), args.save, args.out.resolve() / name, Path(tmp), language)


if __name__ == "__main__":
    main()
