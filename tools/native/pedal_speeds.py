#!/usr/bin/env python3
"""What the analogue pedals do in a race: starts race_suzuka_east_native once per value and prints the speed.

  pedal_speeds.py OUT accel|brake VALUE...    VALUE: 0..255, or a PSP button to compare with (R, L)

accel: the value is held from the grid on, speed after the green light. brake: full throttle first, then
only the value. GT_NATIVE and GT_RECOMP_LIST as in play.sh. OUT/<pedal>_<value>/ keeps log, picture and inputs."""
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/recomp"))
from ctl import Ctl  # noqa: E402

GRID = 74_600_000
RACE_DISPLAY = 0x09CFFC00  # spd.py says how the speed is found from here


def speed(c):
    def word(a):
        return struct.unpack("<I", c.peek(a, 4))[0]
    data = word(word(RACE_DISPLAY + 4))
    return struct.unpack("<f", c.peek(data + 0x38 + c.peek(data + 1, 1)[0] * 0x14C + 0x10, 4))[0]


def main():
    out, pedal, values = Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3:]
    script = ROOT / "tools/diff/scenarios/race_suzuka_east_native.txt"
    menu = [line for line in script.read_text().splitlines() if line[:1] != "#" and int(line.split()[1]) < GRID]
    for value in values:
        run = out / f"{pedal}_{value}"
        shutil.rmtree(run, ignore_errors=True)
        run.mkdir(parents=True)
        shutil.copytree(ROOT / "work/diff/scenario_saves/day331", run / "ms0")
        (run / "menu.txt").write_text("\n".join(menu) + "\n")
        game = subprocess.Popen([ROOT / "tools/native/scenario_exe.sh", "--no-pace", "--save-dir", run / "ms0",
                                 "--log", run / "run.log", "--input-script", run / "menu.txt", "--control", run / "sock"],
                                cwd=ROOT, stdout=open(run / "out", "w"), stderr=subprocess.STDOUT)
        c = Ctl(str(run / "sock"), 60)
        c.cmd("render off")
        c.run(GRID)
        pad = f"{pedal}={value}" if value.isdigit() else value
        speeds = []
        if pedal == "accel":
            c.cmd("pad " + pad)
            for _ in range(12):
                c.run(1_000_000)
                speeds.append(speed(c))
        else:
            c.cmd("pad accel=255")
            c.run(6_000_000)
            speeds.append(speed(c))
            c.cmd("pad " + pad)
            for _ in range(6):
                c.run(500_000)
                speeds.append(speed(c))
        c.cmd("render on")
        c.run(40_000)
        c.cmd(f"shot {run}/end.png")
        c.cmd(f"script {run}/inputs.txt")
        c.quit()
        game.wait(60)
        print(f"{pad:10}", " ".join(f"{v:6.1f}" for v in speeds), flush=True)


if __name__ == "__main__":
    main()
