#!/usr/bin/env python3
"""The mouse alone, from the opening movie on: pointer, lists, sliders, OK and right click, a grid of cars, the
Manual's contents, the mouse switched off, and Options over a race.

  mouse.py --exe <gt_native> --builtin <dir> --out <dir>

Run from the repository root, like shot.py. Look at the pictures too.
"""
import argparse
import tempfile
from pathlib import Path

from PIL import Image, ImageChops

from pause import drive_a_while
from shot import ROOT, Game


class Mouse(Game):
    def move(self, x, y, wait=0.5):
        self.c.cmd(f"mouse {x} {y}")
        self.run(wait)

    def click(self, x, y, wait=2, button="left"):
        self.c.cmd(f"mouse {x} {y} {button}")
        self.run(0.05)
        self.c.cmd(f"mouse {x} {y}")
        self.run(wait)

    def wheel(self, steps, x=240, y=136):
        self.c.cmd(f"mouse {x} {y} wheel={steps}")
        self.run(1 + abs(steps) * 0.15)

    def picture(self, name):
        self.shot(name)
        return Image.open(self.out / f"{name}.png").convert("RGB")


def movie(game):
    """A click ends the opening movie: the main menu comes, as Start does it in Game.boot."""
    game.c.cmd("render off")
    game.run(25.237)
    game.click(240, 136, 22)
    game.c.cmd("render on")
    game.run(1)


def pointer(game):
    """The pointer is where the mouse is, up to the corners."""
    points = [(0, 0), (470, 0), (0, 262), (470, 262), (240, 136)]
    shots = []
    for n, point in enumerate(points):
        game.move(*point)
        shots.append(game.picture(f"1_at_{n}"))
    for n, (x, y) in enumerate(points):
        box = (x, y, x + 10, y + 10)
        others = [s.crop(box) for m, s in enumerate(shots) if m != n]
        assert all(ImageChops.difference(shots[n].crop(box), o).getbbox() for o in others), points[n]


def options(game):
    game.click(240, 250)           # nothing there: no tile opens
    game.shot("2_still_menu")
    game.click(270, 160, 8)        # Options
    game.click(407, 22)            # Display
    game.click(100, 130)           # Resolution
    game.move(100, 162)
    game.shot("3_list")
    game.click(100, 186)           # 1600 x 900
    game.click(420, 90)            # Monitor
    game.click(100, 200)           # beside its list: closes it
    game.shot("4_chosen")
    game.click(302, 22)            # Controls
    game.wheel(-4)
    game.shot("5_wheel")


def slider(game):
    """The time limit: a press sets its slider, a drag moves it, the wheel steps it, a click beside it takes it."""
    game.click(270, 160, 8)        # Options
    game.click(430, 95)
    value = [game.picture("9_slider_open")]
    game.c.cmd("mouse 360 120 left")
    game.run(0.5)
    value.append(game.picture("9_slider_pressed"))
    game.c.cmd("mouse 420 200 left")   # off the slider, still held
    game.run(0.5)
    value.append(game.picture("9_slider_dragged"))
    game.c.cmd("mouse 360 120 left")
    game.run(0.5)
    game.move(400, 120)                # let go: the value stays
    game.wheel(1, 400, 120)
    value.append(game.picture("9_slider_wheel"))
    game.wheel(-1, 400, 120)
    value.append(game.picture("9_slider_back"))
    numbers = [v.crop((258, 112, 288, 128)).tobytes() for v in value]
    assert len(set(numbers[:4])) == 4 and numbers[4] == numbers[1], "the slider's values"
    game.click(100, 200)
    game.shot("9_slider_taken")
    game.click(260, 250, 3)            # Cancel
    game.shot("9_slider_question")
    game.click(218, 220, 10)           # leave without saving


def manual(game):
    game.click(380, 160, 8)
    game.click(300, 150, 4)            # chapter 4 of the contents
    game.shot("a_manual_4")
    game.click(445, 20, 8)             # out
    game.shot("a_manual_left")


def switch_off(game):
    """The row stores it. The window does the switching, and the commands used here pass it by."""
    game.boot()
    game.click(270, 160, 8)            # Options
    game.click(302, 22)                # Controls
    game.wheel(-16)
    game.click(390, 172)               # Mouse in menus
    game.click(390, 157)               # Off
    game.shot("b_off")
    confirm(game)
    assert game.settings()["mouse_menu"] is False, game.settings()


def confirm(game):
    game.click(218, 250, 3)        # OK
    game.shot("6_question")
    game.click(218, 220, 20)       # Yes


def dealer(game):
    game.click(290, 100, 10)
    game.move(380, 140, 2)
    game.click(230, 140, 6)        # the maker under the pointer, wherever the row went
    game.move(195, 110, 1)
    game.shot("7_cars")
    game.click(240, 20, 4, "right")
    game.click(240, 20, 4, "right")
    game.click(240, 20, 10)        # nothing there
    game.shot("8_after_back")


def play(args, name, steps):
    out = args.out.resolve() / name
    out.mkdir(parents=True, exist_ok=True)
    (out / "controls.ini").unlink(missing_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        game = Mouse(args.exe.resolve(), args.builtin.resolve(), ROOT / "work/diff/scenario_saves/day331", out,
                     Path(tmp), "--controls", str(out / "controls.ini"))
        try:
            steps(game)
            game.c.quit()
            game.proc.wait(60)
            assert game.proc.returncode == 0, game.proc.returncode
        except Exception:
            print(game.log.read_text(errors="replace")[-3000:])
            raise
        finally:
            if game.proc.poll() is None:
                game.proc.kill()


def menus(game):
    movie(game)
    pointer(game)
    options(game)
    confirm(game)
    stored = game.settings()
    assert (stored["resolution"], stored["monitor"]) == (900, 0), stored
    slider(game)
    manual(game)
    dealer(game)


def race(game):
    drive_a_while(game)
    game.c.cmd("render on")
    game.click(240, 136, 1)        # the race takes no clicks
    game.click(240, 136, 1, "right")
    game.tap("start", 2)
    game.move(270, 214, 1)
    game.shot("1_paused")
    game.click(270, 214, 6)        # Options
    game.click(407, 22)
    game.click(420, 130)           # Look
    game.click(420, 158)           # Enhanced
    game.shot("2_look")
    game.click(218, 250, 3)
    game.click(218, 220, 4)
    game.shot("3_paused_again")
    assert game.settings()["renderer"] == "gpu", game.settings()
    game.click(150, 214, 3)        # Continue
    game.shot("4_race")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True, type=Path)
    ap.add_argument("--builtin", required=True, type=Path)
    ap.add_argument("--out", required=True, type=Path)
    args = ap.parse_args()
    play(args, "menus", menus)
    play(args, "off", switch_off)
    play(args, "race", race)


if __name__ == "__main__":
    main()
