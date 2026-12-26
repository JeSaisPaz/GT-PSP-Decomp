#!/usr/bin/env python3
"""The Ad hoc entry of the main menu says that online play comes later, and closes back to the menu.

  adhoc.py --exe <gt_native> --builtin <dir> --out <dir>

Run from the repository root, like shot.py. Look at the pictures: each language, and the menu after it.
"""
import argparse
import tempfile
from pathlib import Path

from shot import ROOT, Game


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True, type=Path)
    ap.add_argument("--builtin", required=True, type=Path)
    ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--save", type=Path, default=ROOT / "work/diff/scenario_saves/day331")
    args = ap.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    for name, language in (("gb", "1"), ("fr", "2"), ("es", "3")):
        with tempfile.TemporaryDirectory() as tmp:
            game = Game(args.exe.resolve(), args.builtin.resolve(), args.save, args.out.resolve(), Path(tmp),
                        "--psp-language", language)
            try:
                game.boot()
                game.tap("left", 1)     # from Garage: Ad hoc
                game.shot(f"{name}_1_menu")
                for visit in (1, 2):
                    game.tap("cross", 2)
                    game.shot(f"{name}_2_message_{visit}")
                    game.tap("cross", 2)
                    game.shot(f"{name}_3_menu_{visit}")
                game.tap("right", 1)
                game.tap("cross", 5)
                game.shot(f"{name}_4_next_entry")
                game.c.quit()
                assert game.proc.wait(60) == 0
            except Exception:
                print(game.log.read_text(errors="replace")[-3000:])
                raise
            finally:
                if game.proc.poll() is None:
                    game.proc.kill()


if __name__ == "__main__":
    main()
