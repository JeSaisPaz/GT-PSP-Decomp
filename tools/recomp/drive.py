#!/usr/bin/env python3
"""Closed-loop driver for gt_headless --control: records the line an AI car takes, then drives the player's
car along it. The inputs it presses are saved with the session's `script` command, so a driven race
replays without this tool.

  drive.py record SOCKET LINE.json SECONDS       (player idle; run it in a fork)
  drive.py drive  SOCKET LINE.json SECONDS [ACCEL BRAKE]   (buttons, default cross square)
"""
import json
import math
import struct
import sys

from ctl import Ctl

RAM = 0x08800000
RAM_SIZE = 0x01800000
CAR_STRIDE = 0x2100
FRAME_US = 16683
GAIN, DAMP = 3.0, 1.0  # steering: lock per radian of heading error, per rad/s of yaw rate


def find_cars(c):
    """Runtime address of the race car array (stride 0x2100) and the number of cars, 4 or 1.

    A car starts with its position (3 floats), the same x/z 0x0c later with a slightly lower y, and the
    centre of mass within 2 m at 0x1c; Euler angles follow at 0x34 (yaw 0x3c). In a trial the car must be moving."""
    ram = b"".join(c.peek(RAM + o, 0x100000) for o in range(0, RAM_SIZE, 0x100000))

    f = memoryview(ram).cast("f")

    def car_at(i):
        if i + 16 > len(f):
            return False
        x, y, z, x2, y2, z2, _, x3, _, z3 = f[i:i + 10]
        return (abs(x - x2) < 0.01 and abs(z - z2) < 0.01 and x != z and 1 < abs(x) < 20000 and 1 < abs(z) < 20000
                and 0 < y - y2 < 1 and abs(x3 - x) < 3 and abs(z3 - z) < 3 and abs(f[i + 15]) < 7)

    def position(addr):
        return ram[addr - RAM:addr - RAM + 12]

    step = CAR_STRIDE // 4
    first = [i for i in range(len(f) - 16) if abs(f[i] - f[i + 3]) < 0.01 and car_at(i)]
    first = [i for i in first if i < step or not car_at(i - step)]
    runs = [(next((k for k in range(1, 4) if not car_at(i + k * step)), 4), RAM + 4 * i) for i in first]
    runs = [r for r in runs if r[0] == 1 or position(r[1]) != position(r[1] + CAR_STRIDE)]  # not a constant
    n = max((r[0] for r in runs), default=0)
    best = [a for k, a in runs if k == n or n < 4]
    if n == 4:  # other tables look the same with entries a metre or two apart; cars are further
        def apart(a):
            at = [f[(a - RAM + k * CAR_STRIDE) // 4:][:3] for k in range(4)]
            return min(math.dist(at[j], at[k]) for j in range(4) for k in range(j))
        best = [a for a in best if apart(a) > 3.0]
    if n < 4:  # a trial: one car, which looks like other vectors except that it moves steadily; a second slot is parked
        n = 1
        def positions():
            c.run(200000)
            return [struct.unpack("<3f", c.peek(a, 12)) for a in best]

        def steady(p, q, r):
            step = math.dist(p, q)
            return 0.5 < step < 30 and math.dist(r, [2 * v - u for u, v in zip(p, q)]) < step / 4
        best = [a for a, *track in zip(best, positions(), positions(), positions()) if steady(*track)]
    if best:
        return best[0], n
    raise RuntimeError("no car array in RAM: not on track")


class Car:
    def __init__(self, c, base):
        self.c, self.base = c, base
        self.prev = None

    def read(self):
        b = self.c.peek(self.base, 0x40)
        x, y, z = struct.unpack_from("<3f", b, 0)
        yaw = struct.unpack_from("<f", b, 0x3C)[0]
        return x, y, z, -yaw - math.pi / 2  # heading as atan2(dz, dx)


def wrap(a):
    return (a + math.pi) % (2 * math.pi) - math.pi


def record(c, path, seconds, car=0):
    base, n = find_cars(c)
    car = Car(c, base + car * CAR_STRIDE)
    pts = []
    for _ in range(int(seconds * 10)):
        x, y, z, _ = car.read()
        pts.append((x, z))
        c.run(100000 - 5)
    line = []
    for p in pts:
        if not line or math.dist(line[-1][:2], p) > 1.0:
            line.append([*p, 0.0])
    speeds = [math.dist(a, b) / 0.1001 for a, b in zip(pts, pts[1:])]
    k = 0
    for i, p in enumerate(pts[:-1]):
        if k < len(line) and tuple(line[k][:2]) == p:
            line[k][2] = speeds[i]
            k += 1
    json.dump(line, open(path, "w"))
    print(f"{len(line)} points, top speed {max(speeds) * 3.6:.0f} km/h, end {pts[-1]}")


def close_lap(line):
    """The recording from its first point to where the car comes past it again, as a loop."""
    d = [math.dist(line[0][:2], p[:2]) for p in line]
    away = next(i for i, v in enumerate(d) if v > 100)
    back = [i for i in range(away, len(d)) if d[i] < 20 and d[i] <= d[i - 1] and (i + 1 == len(d) or d[i] <= d[i + 1])]
    if not back:
        raise RuntimeError("the recorded car did not complete a lap: record longer")
    return line[: back[0]]


def drive(c, path, seconds, accel="cross", brake="square", factor=0.9, log=print):
    line = json.load(open(path))
    base, n = find_cars(c)
    me = Car(c, base + (n - 1) * CAR_STRIDE)
    x, _, z, _ = me.read()
    lap = close_lap(line)
    i = min(range(len(lap)), key=lambda k: math.dist((x, z), lap[k][:2]))
    prev, prev_th = (x, z), 0.0
    stuck = 0
    t = 0
    pad = None
    while t < seconds * 60:
        x, _, z, th = me.read()
        v = math.dist(prev, (x, z)) / 0.0333667 if t else 0.0
        if v > 150:  # the game put the car elsewhere: the race is over and the replay has started
            break
        prev = (x, z)
        if v > 150.0:  # the race is over and the game moved the car
            break
        i = min((k % len(lap) for k in range(i, i + 40)), key=lambda k: math.dist((x, z), lap[k][:2]))
        ahead, k, limit = 0.0, i, 200.0
        look = 8.0 + 0.7 * v
        target = None
        while ahead < 150.0:
            j = (k + 1) % len(lap)
            ahead += math.dist(lap[k][:2], lap[j][:2])
            if target is None and ahead >= look:
                target = lap[j]
            limit = min(limit, math.sqrt((lap[j][2] * factor) ** 2 + 2 * 7.0 * max(0.0, ahead - 5.0)))
            k = j
        limit = max(limit, 8.0)
        err = wrap(math.atan2(target[1] - z, target[0] - x) - th)
        rate = wrap(th - prev_th) / 0.0333667 if t else 0.0
        prev_th = th
        steer = max(-1.0, min(1.0, err * GAIN - rate * DAMP))
        lx = round(128 + 127 * steer)
        buttons = accel if v < limit else brake if v > limit * 1.06 else ""
        stuck = stuck + 1 if v < 1.0 and t > 60 else 0
        if stuck > 45:
            buttons, lx = "triangle", 255 - lx
            if stuck > 150:
                stuck = 0
        new = f"{buttons} lx={lx}"
        if new != pad:
            c.cmd("pad " + new)
            pad = new
        if t % 120 == 0:
            log(f"t={t / 60:.1f} pos=({x:.0f},{z:.0f}) v={v * 3.6:.0f} limit={limit * 3.6:.0f} i={i}/{len(lap)} "
                f"off={math.dist((x, z), lap[i][:2]):.1f} {new}")
        c.run(2 * FRAME_US - 100)
        t += 2
    c.cmd("pad")


def main():
    cmd, sock, path, seconds = sys.argv[1:5]
    c = Ctl(sock)
    if cmd == "record":
        record(c, path, float(seconds))
    else:
        drive(c, path, float(seconds), *sys.argv[5:7])


if __name__ == "__main__":
    main()
