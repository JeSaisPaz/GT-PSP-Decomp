#!/usr/bin/env python3
"""The PC's mouse over the dealerships, in the real game (your own disc, so CI does not run it).

  mouse_dealer.py --game gt_native --disc DISC.iso --save SAVE [--builtin DIR] [--elf EBOOT] [--fonts DIR] --out DIR

SAVE is tools/diff/scenarios' day331, whose dealers of the day are four brands of which three fit. The pointer
goes over each of them: the brand under it has to be the selected and highlighted one, the row must not move,
also while the mouse rests; the wheel and the arrow scroll it; a click opens the brand under the pointer.
"""
import argparse
import shutil
import struct
import subprocess
import tempfile
import time
from pathlib import Path

from ctl import Ctl

BASE = 0x08804000
RAM = 0x08000000
GRID = BASE + 0x4c53b0  # MIconBox
BRANDS = ("AC Cars", "Blitz", "Land Rover", "Nismo")
Y = 150


class Game(Ctl):
    def word(self, at):
        return struct.unpack("<I", self.peek(at, 4))[0]

    def real(self, at):
        return struct.unpack("<f", self.peek(at, 4))[0]

    def wait(self, seconds):
        self.run(int(seconds * 1e6))

    def pad(self, buttons, wait):
        self.tap(buttons, 100000, int(wait * 1e6))

    def point(self, x, y=Y, wait=1.0, extra=""):
        self.cmd(f"mouse {x} {y} {extra}".strip())
        self.wait(wait)

    def click(self, x, y=Y, wait=4.0):
        self.point(x, y, 0.3)
        self.point(x, y, 0.1, "left")
        self.point(x, y, wait)

    def shot(self, out, name):
        self.cmd(f"shot {out / name}.png")


def entries(game, box):
    """How many entries the grid has: the vector of its records (0x1e2b00)."""
    vector = box + 0x160 + 12 * game.word(box + 0x180)
    return (game.word(vector + 12) - game.word(vector + 8)) // 4


def dealers_grid(game, out):
    """The grid of the brands: 4 columns, 1 row, cells 140 wide."""
    dump = out / "ram.bin"
    game.cmd(f"ram {dump}")
    ram = dump.read_bytes()
    dump.unlink()
    at, found = ram.find(struct.pack("<I", GRID)), []
    while at >= 0:
        if at % 4 == 0 and at + 0x200 <= len(ram):
            owners, = struct.unpack_from("<I", ram, at + 4)
            columns, rows = struct.unpack_from("<II", ram, at + 0x154)
            width, = struct.unpack_from("<f", ram, at + 0x160)
            if owners and (columns, rows, width) == (4, 1, 140.0):
                found.append(RAM + at)
        at = ram.find(struct.pack("<I", GRID), at + 4)
    assert len(found) == 1, f"the grid of the brands: {found}"
    return found[0]


def middle(game, box, brand):
    """Where the middle of a brand's cell is on the screen: the grid starts at 18, its cells are 142 apart."""
    return round(18 + game.real(box + 0x194) + 142 * brand + 70)


def selected(game, box):
    """The selected brand, which also has to be the highlighted one: the focus is on its cell."""
    index = game.word(box + 0x19c)
    records = game.word(box + 0x160 + 12 * game.word(box + 0x180) + 8)
    cell = game.word(game.word(records + 4 * index) + 0xc)
    root = game.word(box + 0x4c)
    focus = game.word(root + 0x144)
    while focus and focus != cell:
        focus = game.word(focus + 0x4c)
    assert focus == cell, f"{BRANDS[index]} is selected, but the highlight is elsewhere"
    return index


def over(game, box, brand, out, name):
    x, before = middle(game, box, brand), game.real(box + 0x194)
    game.point(x)
    game.shot(out, name)
    assert BRANDS[selected(game, box)] == BRANDS[brand], f"over {BRANDS[brand]} at {x}: {BRANDS[selected(game, box)]}"
    game.wait(2.0)  # a resting mouse: nothing moves, nothing else is selected
    assert (selected(game, box), game.real(box + 0x194)) == (brand, before), f"over {BRANDS[brand]}: the row ran away"
    print(f"over {BRANDS[brand]:<10} at x {x}: selected, the row at {before:g}")


def drive(game, out):
    game.run(25_400_000)
    game.pad("start", 23.0)
    game.pad("cross", 4.0)  # the save leaves the main menu on Car Dealerships
    box = dealers_grid(game, out)
    assert entries(game, box) == len(BRANDS)
    game.point(240, 40)

    for brand in (0, 1, 2, 1, 0, 2):
        over(game, box, brand, out, f"over_{brand}")
    game.point(240, 150, extra="wheel=-1")  # one brand on
    game.wait(1.0)
    assert game.real(box + 0x194) < 0, "the wheel did not scroll"
    over(game, box, 3, out, "over_3")
    over(game, box, 2, out, "after_wheel")
    game.point(240, 150, extra="wheel=5")
    game.wait(1.0)
    assert game.real(box + 0x194) == 0, "the wheel did not scroll back"
    over(game, box, 0, out, "wheel_back")

    before = selected(game, box)
    game.point(458, 152)  # the arrow at the right end
    assert selected(game, box) == before and game.real(box + 0x194) == 0, "hovering the arrow moved something"
    game.click(458, 152, 1.0)
    game.shot(out, "arrow")
    assert entries(game, box) == len(BRANDS), "the arrow opened a brand"
    assert game.real(box + 0x194) < 0, "the arrow did not scroll"

    over(game, box, 3, out, "before_click")
    game.click(middle(game, box, 3))
    game.shot(out, "opened")
    # Nismo sells 7 cars, shown as 4 by 2 with one place empty.
    assert entries(game, box) == 8, f"not Nismo's cars opened: {entries(game, box)} entries"
    print("click on Nismo: its 7 cars")
    game.point(240, 40, 2.0, "right")
    game.point(240, 40, 2.0)
    game.pad("left", 1.5)  # the pad takes the row back and centres its brand as ever
    assert game.real(box + 0x140) == 0.5, "the pad did not get the row back"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ("game", "disc", "save", "out"):
        ap.add_argument("--" + name, type=Path, required=True)
    for name in ("builtin", "elf", "fonts"):
        ap.add_argument("--" + name, type=Path)
    a = ap.parse_args()
    out = a.out.resolve()
    shutil.rmtree(out, ignore_errors=True)
    (out / "builtin").mkdir(parents=True)
    shutil.copytree(a.save, out / "save")
    with tempfile.TemporaryDirectory(prefix="gtmouse") as short:  # a socket path has 107 bytes at most
        sock = Path(short) / "s"
        command = [a.game.resolve(), "--game", a.disc.resolve(), "--save-dir", out / "save", "--builtin",
                   (a.builtin or out / "builtin").resolve(), "--log", out / "game.log", "--control", sock, "--no-pace"]
        for flag, value in (("--elf", a.elf), ("--font-dir", a.fonts)):
            if value:
                command += [flag, value.resolve()]
        with open(out / "out.log", "w") as log:
            process = subprocess.Popen([str(c) for c in command], stdout=log, stderr=subprocess.STDOUT)
        try:
            while not sock.exists():
                assert process.poll() is None, (out / "out.log").read_text()[-2000:]
                time.sleep(0.1)
            game = Game(str(sock))
            game.s.settimeout(120)
            drive(game, out)
            game.quit()
            process.wait(30)
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()
    print("ok")


if __name__ == "__main__":
    main()
