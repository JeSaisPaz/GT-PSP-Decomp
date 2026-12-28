"""A saved replay of a mod's car in a colour the car no longer has, in the real game (your own disc, so CI does not
run it).

  replay_colour.py --game gt_native --disc DISC.iso --launcher gtlauncher --save MEMSTICK --mod PACKAGE --out DIR
                   [--code gt_game.bin] [--elf EBOOT] [--fonts DIR] [--right N]

MEMSTICK holds one Single Player replay, driven in a colour past the first of a car of PACKAGE's mod; PACKAGE is that
mod with one colour only. Theatre shows a folder per course; the replay's is the N-th press of "right" from the
first one, two back (the default is Suzuka East's). The game has to load the replay and go on; it ended here before.
"""
import argparse
import json
import os
import shutil
import subprocess
import tempfile
import time
import tomllib
from pathlib import Path

from ctl import Ctl


def install(a, out):
    """A preset with the mod and the save; the game's command line for it."""
    for sub in ("data/game", "state", "mods", "vanilla", "builtin"):
        (out / sub).mkdir(parents=True)
    (out / "data/disc").symlink_to(a.disc.resolve())
    launcher = [a.launcher.resolve(), "--data-root", out / "data", "--state-dir", out / "state", "--mods-dir",
                out / "mods", "--standard-memstick", out / "vanilla", "--game-exe", a.game.resolve(), "--profile",
                "replay"]

    def gtl(*words):
        return subprocess.run([str(w) for w in (*launcher, *words)], check=True, capture_output=True, text=True,
                              timeout=300).stdout

    mod_id = tomllib.loads((a.mod / "mod.toml").read_text())["id"]
    gtl("--create-preset", "replay")
    gtl("--install-mod", a.mod.resolve(), "--enable-mod", mod_id)
    plan = json.loads(gtl("--print-launch-plan"))
    shutil.copytree(a.save, plan["save_dir"], dirs_exist_ok=True)
    argv = [w for w in plan["argv"] if w != "--window"]
    if "--settings" in argv:  # the player's picture settings are not what is tested
        i = argv.index("--settings")
        del argv[i:i + 2]
    if "--builtin" not in argv:
        argv += ["--builtin", str(out / "builtin")]
    for flag, value in (("--code", a.code), ("--elf", a.elf), ("--font-dir", a.fonts)):
        if value:
            argv += [flag, str(value.resolve())]
    return argv, plan["cwd"], plan["env"]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ("game", "disc", "launcher", "save", "mod", "out"):
        ap.add_argument("--" + name, type=Path, required=True)
    for name in ("code", "elf", "fonts"):
        ap.add_argument("--" + name, type=Path)
    ap.add_argument("--right", type=int, default=30)
    a = ap.parse_args()
    out = a.out.resolve()
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    argv, cwd, env = install(a, out)
    with tempfile.TemporaryDirectory(prefix="gtreplay") as short:  # a socket path has 107 bytes at most
        sock = Path(short) / "s"
        with open(out / "out.log", "w") as log:
            process = subprocess.Popen([*argv, "--control", str(sock), "--no-pace"], cwd=cwd, stdout=log,
                                       stderr=subprocess.STDOUT, env={**os.environ, **env})
        try:
            while not sock.exists():
                assert process.poll() is None, (out / "out.log").read_text()[-2000:]
                time.sleep(0.1)
            game = Ctl(str(sock))
            game.s.settimeout(600)

            def press(buttons, seconds=1.5):
                for button in buttons.split():
                    game.tap(button, 100_000, int(seconds * 1e6))

            game.cmd("render off")
            game.run(40_000_000)
            press("start", 6.5)
            press("start", 9.5)
            press("down right")
            press("cross", 7.5)  # Theatre
            press("cross", 7.5)  # Single Player replays
            press("right " * a.right)
            press("left left")
            press("cross", 6.5)  # the course's folder
            press("cross", 30)   # its replay: read, then watched
            game.cmd("render on")
            game.run(500_000)
            game.cmd(f"shot {out / 'replay.png'}")
            game.quit()
            process.wait(30)
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()
    assert "the replay is not loaded" not in (out / "out.log").read_text(errors="replace"), "the replay was refused"
    print("ok:", out / "replay.png")


if __name__ == "__main__":
    main()
