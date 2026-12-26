#!/usr/bin/env python3
"""CPU time of the native game in a stretch of a scripted run: per thread and frame, and by function of the main one.

usage: tools/perf/race_cpu.py --exe GT_NATIVE --out DIR [--driver dzn|lavapipe] [--from 100] [--seconds 20] [gt_native args...]
e.g.   ... --ge-backend gpu --scale 4
Runs unpaced. Needs DISPLAY (an Xvfb will do) and a C compiler.
"""
import argparse
import bisect
import collections
import os
import re
import shutil
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + "/tools/recomp")
from ctl import Ctl  # noqa: E402

p = argparse.ArgumentParser()
p.add_argument("--exe", required=True)
p.add_argument("--out", required=True)
p.add_argument("--driver", default="dzn")
p.add_argument("--from", dest="start", type=float, default=100, help="emulated seconds")
p.add_argument("--seconds", type=float, default=20)
p.add_argument("--script", default=ROOT + "/tools/diff/scenarios/race_suzuka_east_native.txt")
p.add_argument("--saves", default=ROOT + "/work/diff/scenario_saves/day331")
p.add_argument("--recomp-list", default=ROOT + "/build/native-g2/recomp.list")
a, extra = p.parse_known_args()
out, exe = os.path.abspath(a.out), os.path.realpath(a.exe)
shutil.rmtree(out, ignore_errors=True)
shutil.copytree(a.saves, out + "/ms0")
subprocess.run(["cc", "-O2", "-o", out + "/sampler", ROOT + "/tools/perf/sampler.c"], check=True)


def threads(pid):
    """{tid: (name, user ticks, system ticks)}"""
    found = {}
    for tid in os.listdir(f"/proc/{pid}/task"):
        with open(f"/proc/{pid}/task/{tid}/stat") as f:
            s = f.read()
        fields = s[s.rindex(")") + 2:].split()
        found[int(tid)] = (s[s.index("(") + 1:s.rindex(")")], int(fields[11]), int(fields[12]))
    return found


with open(out + "/out", "w") as log:
    game = subprocess.Popen([ROOT + "/tools/ge/vulkan_env.sh", a.driver, exe, "--window", "--ram", "32M", "--no-pace",
                             "--ms0", out + "/ms0", "--log", out + "/log", "--recomp-list", a.recomp_list,
                             "--input-script", a.script, "--control", out + "/control", *extra],
                            cwd=ROOT, env=dict(os.environ, SDL_AUDIO_DRIVER="dummy"), stdout=log, stderr=subprocess.STDOUT)
ctl = Ctl(out + "/control", 120)
ctl.s.settimeout(3000)
ctl.cmd("render off")
ctl.run(int(a.start * 1e6))
ctl.cmd("render on")
ctl.run(500_000)
with open(out + "/samples", "w") as f:
    sampler = subprocess.Popen([out + "/sampler", str(game.pid)], stdout=f)
time.sleep(0.3)
before, began = threads(game.pid), time.time()
ctl.run(int(a.seconds * 1e6))
after, wall = threads(game.pid), time.time() - began
with open(f"/proc/{game.pid}/maps") as f:
    maps = [line.split() for line in f]
ctl.cmd(f"shot {out}/end.png")
sampler.terminate()
ctl.quit()
game.wait(60)

frames = a.seconds * 60000 / 1001
total = collections.defaultdict(lambda: [0, 0, 0])
for tid, (name, user, system) in after.items():
    old = before.get(tid, (name, 0, 0))
    row = total["main thread" if tid == game.pid else re.sub(r"[-\d]+$", "", name)]
    row[0] += 1
    row[1] += user - old[1]
    row[2] += system - old[2]
print(f"{a.seconds:g} s of game in {wall:.1f} s, {frames:.0f} frames; ms of CPU per frame:")
for name, (count, user, system) in sorted(total.items(), key=lambda i: -i[1][1] - i[1][2]):
    print(f"  {name:18} x{count:<3} user {user * 10 / frames:6.2f}  system {system * 10 / frames:6.2f}")

symbols = []
for line in subprocess.run(["nm", "-C", exe], capture_output=True, text=True, check=True).stdout.splitlines():
    if m := re.match(r"([0-9a-f]+) [tTwW] (.*)", line):
        symbols.append((int(m[1], 16), m[2]))
symbols.sort()
ranges = [(*(int(x, 16) for x in m[0].split("-")), m[5] if len(m) > 5 else "?") for m in maps]


def function(address):
    for low, high, file in ranges:
        if low <= address < high:
            # gt_native is linked at fixed addresses
            return symbols[bisect.bisect(symbols, (address, "\x7f")) - 1][1] if file == exe else f"[{os.path.basename(file)}]"
    return "?"


where = collections.Counter()
with open(out + "/samples") as f:
    for line in f:
        tid, address = line.split()
        if int(tid) == game.pid:
            where[int(address, 16)] += 1
named = collections.Counter()
for address, count in where.items():
    named[function(address)] += count
print("main thread by function:")
for name, count in named.most_common(20):
    print(f"  {100 * count / sum(named.values()):5.1f} %  {name[:120]}")
