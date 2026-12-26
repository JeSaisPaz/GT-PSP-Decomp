"""Driving Park (Beginner Course) minimap-feedback controller for capture.py.

Loads the saved Starting Grid state (work/diffcap/states/grid_dp.ppst), drives two laps
using the red car marker on the minimap as lateral/curvature feedback and a duty-cycled
throttle, and calls back into the Capturer's advance() so breakpoint contexts are
recorded along the way. Stops when the minimap dot disappears (results screen or crash).
"""
import json, math, time
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
TRACK = json.load(open(Path(__file__).resolve().parent / 'track_dp.json'))
PATH = [[p[0], p[1]] for p in TRACK]
NP = len(PATH)

K_SIGN = []
for i in range(NP):
    k = 3
    a1 = math.atan2(PATH[i][1] - PATH[(i-k) % NP][1], PATH[i][0] - PATH[(i-k) % NP][0])
    a2 = math.atan2(PATH[(i+k) % NP][1] - PATH[i][1], PATH[(i+k) % NP][0] - PATH[i][0])
    d = (a2 - a1 + math.pi) % (2*math.pi) - math.pi
    L = 0.0
    for j in range(i-k, i+k):
        L += math.dist(PATH[j % NP], PATH[(j+1) % NP])
    K_SIGN.append(d / L if L > 0 else 0.0)

ARC = [0.0]
for k in range(1, NP):
    ARC.append(ARC[-1] + math.dist(PATH[k-1], PATH[k]))
TOTAL = ARC[-1] + math.dist(PATH[NP-1], PATH[0])

def tangent(i):
    p0 = PATH[(i-1) % NP]; p1 = PATH[(i+1) % NP]
    dx = p1[0]-p0[0]; dy = p1[1]-p0[1]
    L = math.hypot(dx, dy) or 1.0
    return dx/L, dy/L

def red_clusters(im):
    rois = {}
    for y in range(44, 92):
        for x in range(5, 105):
            r, g, b = im.getpixel((x, y))
            if r > 110 and r - g > 35 and r - b > 35 and g < 120 and b < 120:
                rois[(x, y)] = r - max(g, b)
    clusters = []
    seen = set()
    for p in rois:
        if p in seen:
            continue
        st = [p]; seen.add(p); pts = []
        while st:
            q = st.pop(); pts.append(q)
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    np_ = (q[0]+dx, q[1]+dy)
                    if np_ in rois and np_ not in seen:
                        seen.add(np_); st.append(np_)
        wt = sum(rois[q] for q in pts)
        cx = sum(q[0]*rois[q] for q in pts) / wt
        cy = sum(q[1]*rois[q] for q in pts) / wt
        clusters.append((cx, cy))
    return clusters

def find_dot(im, prev_dot=None):
    cls = red_clusters(im)
    if not cls:
        return None
    if prev_dot is not None:
        near = [c for c in cls if (c[0]-prev_dot[0])**2 + (c[1]-prev_dot[1])**2 <= 64]
        if near:
            c = min(near, key=lambda c: (c[0]-prev_dot[0])**2 + (c[1]-prev_dot[1])**2)
            return (c[0], c[1])
    best = None; bd = 1e9
    for c in cls:
        px = min(PATH, key=lambda p: (p[0]-c[0])**2 + (p[1]-c[1])**2)
        d2 = (px[0]-c[0])**2 + (px[1]-c[1])**2
        if d2 < bd:
            bd = d2; best = c
    if bd <= 25.0:
        return (best[0], best[1])
    return None

def project(dot, hint=None, window=25):
    best = None; bd = 1e18
    rng = range(NP) if hint is None else [((hint + k) % NP) for k in range(-window, window+1)]
    for i in rng:
        ax, ay = PATH[i]; bx, by = PATH[(i+1) % NP]
        vx, vy = bx-ax, by-ay
        L2 = vx*vx + vy*vy
        if L2 <= 0:
            continue
        t = ((dot[0]-ax)*vx + (dot[1]-ay)*vy) / L2
        t = max(0.0, min(1.0, t))
        qx = ax + vx*t; qy = ay + vy*t
        d2 = (dot[0]-qx)**2 + (dot[1]-qy)**2
        if d2 < bd:
            bd = d2; best = (i, t)
    i, t = best
    seglen = math.dist(PATH[i], PATH[(i+1) % NP])
    s = ARC[i] + t * seglen
    return i, math.sqrt(bd), s

def drive(cap, outdir, tick=0.20, step=0.04, max_ticks=1400, duty=0.55, boost_ticks=5,
          kc=8.0, kp=0.22, kd=0.4, shot_every=20, log=None):
    outdir = Path(outdir); outdir.mkdir(parents=True, exist_ok=True)
    states = ROOT / 'work' / 'diffcap' / 'states'
    cap.load_state(states / 'grid_dp.ppst')
    cap.ensure_baseline()
    cap.arm_all()
    # start race
    cap.tap('cross', 120, 100000)
    cap.advance(8_700_000)
    t_start = cap.ctl.cpu_status().get('us', 0)
    idx = None; prev_dot = None; e_filt = 0.0; prev_e = None; last_u = 0.0
    nsub = max(1, int(round(tick / step)))
    stall = 0
    stats = {'ticks': 0, 'dot_lost_at': None, 'elapsed_s': 0.0}
    for t_i in range(max_ticks):
        shot = outdir / f'tick_{t_i:04d}.png'
        try:
            cap.ctl.screenshot(str(shot))
            im = Image.open(shot).convert('RGB')
        except Exception:
            im = None
        dot = find_dot(im, prev_dot) if im is not None else None
        steer = None; u = 0.0; rec = {'tick': t_i, 'dot': dot}
        if dot is None:
            stall += 1
        else:
            stall = 0
            i, dev, s = project(dot, hint=idx, window=25 if idx is not None else None)
            if idx is not None and min(abs(i-idx), NP-abs(i-idx)) > 60:
                i, dev, s = project(dot, hint=None)
            idx = i
            tx, ty = tangent(i)
            e = tx*(dot[1]-PATH[i][1]) - ty*(dot[0]-PATH[i][0])
            e_filt = 0.6 * e_filt + 0.4 * e
            de = (e_filt - prev_e) if prev_e is not None else 0.0
            prev_e = e_filt
            kl = K_SIGN[(i+3) % NP]
            for j in range(1, 9):
                kk = K_SIGN[(i+j) % NP]
                if abs(kk) > abs(kl):
                    kl = kk
            u = max(-1.0, min(1.0, kc * kl - kp * e_filt - kd * de))
            if abs(u) < 0.04:
                u = 0.0
            if u > 0.02: steer = 'right'
            elif u < -0.02: steer = 'left'
            last_u = u
            prev_dot = dot
            rec.update({'idx': i, 'e': round(e, 2), 'u': round(u, 3)})
        d_use = 1.0 if t_i < boost_ticks else duty
        for j in range(nsub):
            cross_on = math.floor((j+1)*d_use) > math.floor(j*d_use)
            steer_on = False
            if steer:
                steer_on = math.floor((j+1)*abs(last_u)) > math.floor(j*abs(last_u))
            btns = {'cross': cross_on, 'square': False, 'left': False, 'right': False}
            if steer_on:
                btns[steer] = True
            cap.ctl.buttons_send(btns)
            cap.advance(int(step * 1e6))
        if log is not None:
            log.write(json.dumps(rec) + '\n'); log.flush()
        if shot_every and t_i % shot_every != 0:
            try: shot.unlink()
            except Exception: pass
        us = cap.ctl.cpu_status().get('us', 0)
        elapsed = (us - t_start) / 1e6
        stats['ticks'] = t_i + 1; stats['elapsed_s'] = round(elapsed, 2)
        if stall > 12:
            stats['dot_lost_at'] = t_i
            break
        if elapsed > 400.0:
            break
    for b in ('cross', 'square', 'left', 'right'):
        cap.ctl.buttons_send({b: False})
    try:
        cap.ctl.screenshot(str(outdir / 'final.png'))
    except Exception:
        pass
    return stats
