#!/usr/bin/env python3
"""Records a driving scenario for the native host: gt_native's guest time differs from gt_headless's, so the
per-frame steering of the committed script would miss the track. Takes that script's menu inputs, steers live
along the recorded line (tools/recomp/drive.py), then goes through the results as the script does.

  drive_race.py OUT [NAME]          NAME: of tools/diff/scenarios, default race_suzuka_east. Writes OUT/race.txt and a
                                    frame every 20 s; GT_NATIVE and GT_RECOMP_LIST as in play.sh
  drive_race.py OUT NAME --line S   writes the line an opponent takes in S seconds instead (<track>.line.json)

The inputs are for tools/diff/scenarios/NAME_native.txt; run.py --update hashes its checkpoints.
"""
import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/recomp"))
import drive  # noqa: E402
from ctl import Ctl  # noqa: E402

SCENARIOS = ROOT / "tools/diff/scenarios"
# After the finish: seconds to wait, button. Replay, prize, results, Exit on the quick menu, back, save.
AFTER = [(19, "start"), (5, "cross"), (4, "right"), *[(1, "right")] * 5, (1, "cross"), (27, "circle"), (1, "cross")]


def phases(name):
    """(line file, start of the driving in us, its longest duration in s, [(seconds to wait, button)] after it)"""
    if name == "race_suzuka_east":
        return "suzuka_east", 74_500_000, 180, AFTER
    inputs = [line.split() for line in (SCENARIOS / f"{name}.txt").read_text().splitlines() if line[:1] != "#"]
    steered = [k for k, i in enumerate(inputs) if "R" in i[2:] or "L" in i[2:] or any(w.startswith("lx=") for w in i)]
    first, last = int(inputs[steered[0]][0]), int(inputs[steered[-1]][1])
    track = re.sub(r"^(race|time_trial|drift_trial)_|_(beetle|88cv|golf)$", "", name)
    if "trial" not in name:
        return track, first, 300, AFTER
    ends = [last] + [int(i[1]) for i in inputs[steered[-1] + 1:]]
    after = [((int(i[0]) - end) / 1e6, " ".join(i[2:])) for i, end in zip(inputs[steered[-1] + 1:], ends)]
    # Finding the only car takes 0.6 s; nothing but the time ends the driving.
    return track, first - 600_000, (last - first) / 1e6, after


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("name", nargs="?", default="race_suzuka_east")
    ap.add_argument("--line", type=float)
    a = ap.parse_args()
    line, start, seconds, after = phases(a.name)
    line = SCENARIOS / f"{line}.line.json"
    out = Path(a.out).resolve()
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    shutil.copytree(ROOT / "work/diff/scenario_saves/day331", out / "ms0")
    inputs = [line.split() for line in (SCENARIOS / f"{a.name}.txt").read_text().splitlines() if line[:1] != "#"]
    before = [i for i in inputs if int(i[1]) <= start]
    (out / "menu.txt").write_text("".join(" ".join(i) + "\n" for i in before))
    game = subprocess.Popen([ROOT / "tools/native/scenario_exe.sh", "--no-pace", "--save-dir", out / "ms0", "--log", out / "run.log",
                             "--input-script", out / "menu.txt", "--control", out / "sock"],
                            cwd=ROOT, stdout=open(out / "out", "w"), stderr=subprocess.STDOUT)
    c = Ctl(str(out / "sock"), 60)

    def shot(name):
        c.cmd("render on")
        now = c.run(40_000)
        c.cmd(f"shot {out}/{now / 1e6:05.1f}_{name}.png")
        c.cmd("render off")
        return now

    def log(line):
        print(line, flush=True)
        if float(re.match(r"t=([\d.]+)", line)[1]) % 20 == 0:
            shot("race")

    c.cmd("render off")
    c.run(start)
    if a.line:
        drive.record(c, str(line), a.line)
        shot("line")
        c.quit()
        return
    drive.drive(c, str(line), seconds, "R", "L", log=log)
    shot("finish")
    for wait, button in after:
        c.run(round(wait * 1_000_000))
        c.cmd("pad " + button)
        c.run(100_000)
        c.cmd("pad")
        shot(button)
    c.run(11_000_000)
    shot("end")
    c.cmd(f"script {out}/race.txt")
    c.quit()
    game.wait(60)
    print((out / "out").read_text().splitlines()[-1])


if __name__ == "__main__":
    main()
