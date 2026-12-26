#!/usr/bin/env python3
"""Turn the PSP reciprocal measurements into tables (GECoreOpus, MIT).

Reads work/hw/ge/hw/recip_f24_*.bin and recip_setup_*.bin, writes
work/hw/ge/recip_float24.bin   u32[32768]: measured GERecip significand q per
                               15-bit float24 mantissa (w in [1,2)), 0 = not measured
work/hw/ge/recip_setup.bin     records {u32 idx, u32 q_lo, u32 q_hi}: q values of
                               GESetupRecip consistent with every depth pixel
work/hw/ge/recip_tables.txt    'recip seg b m' / 'setup seg k m' (format agreed with GETexOpus)
work/hw/ge/recip_manifest.json provenance, coverage and uniqueness per segment
"""
import glob
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import hwresult  # noqa: E402
import cases_recip  # noqa: E402

OUT = os.path.join(HERE, '..', '..', '..', 'work', 'hw', 'ge')
HW = os.path.join(OUT, 'hw')


def f24_measure():
    r = hwresult.read(os.path.join(HW, 'recip_f24_e0.bin'))
    q = [0] * 32768
    for y, row in enumerate(r['z']):
        for x, z in enumerate(row):
            i = y * 256 + x
            if i < 32768 and z:
                q[i] = z + 1
    checks = {}
    for name, e in (('recip_f24_e1', 1), ('recip_f24_em1', -1)):
        p = os.path.join(HW, name + '.bin')
        if not os.path.exists(p):
            continue
        rr = hwresult.read(p)
        same = diff = 0
        for y, row in enumerate(rr['z']):
            for x, z in enumerate(row):
                i = (y * 256 + x) * 8
                if i < 32768 and z:
                    if z + 1 == q[i]:
                        same += 1
                    else:
                        diff += 1
        checks[name] = {'exponent': e, 'agree': same, 'disagree': diff}
    return q, checks


def fit_recip(qs):
    """All (b, m) with q(j) = (64b + 63 + m*j) >> 7 for the 256 measured j."""
    sols = []
    for m in range(-4096, 4097):
        lo, hi = -10 ** 12, 10 ** 12
        for j, qv in enumerate(qs):
            # 128 qv <= 64b + 63 + m j <= 128 qv + 127
            lo = max(lo, -((-(128 * qv - 63 - m * j)) // 64))
            hi = min(hi, (128 * qv + 127 - 63 - m * j) // 64)
            if lo > hi:
                break
        if lo <= hi:
            sols.append((m, lo, hi))
    return sols


def plane_model(X, Y, V, q, ex):
    det = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0])
    nx = (V[1] - V[0]) * (Y[2] - Y[0]) - (V[2] - V[0]) * (Y[1] - Y[0])
    ny = (V[2] - V[0]) * (X[1] - X[0]) - (V[1] - V[0]) * (X[2] - X[0])
    sign = -1 if det < 0 else 1
    kx = (sign * nx * q) >> (ex + 2)
    ky = (sign * ny * q) >> (ex + 2)
    order = sorted(range(3), key=lambda k: (Y[k], X[k]))
    top, mid, bot = order
    cross = (X[bot] - X[top]) * (Y[mid] - Y[top]) - (Y[bot] - Y[top]) * (X[mid] - X[top])
    flat = Y[top] == Y[mid] or Y[mid] == Y[bot]
    if cross > 0 and not flat:
        a = max(range(3), key=lambda k: (X[k], -Y[k]))
    else:
        a = min(range(3), key=lambda k: (X[k], Y[k]))
    base = (V[a] << 14) - kx * X[a] - ky * Y[a]
    return base, kx, ky


def setup_measure():
    idx_all = cases_recip.setup_indices()
    per = cases_recip.COLS * cases_recip.ROWS
    recs = []
    bad_model = 0
    for path in sorted(glob.glob(os.path.join(HW, 'recip_setup_*.bin'))):
        n0 = int(path[-7:-4]) * per
        z = hwresult.read(path)['z']
        for k in range(per):
            if n0 + k >= len(idx_all):
                break
            idx = idx_all[n0 + k]
            a, cc = cases_recip.setup_geometry(idx)
            x0, y0 = (k % cases_recip.COLS) * cases_recip.CELL_W, (k // cases_recip.COLS) * cases_recip.CELL_H
            X = [16 * x0, 16 * x0 + a, 16 * x0 + 1]
            Y = [16 * y0, 16 * y0 + cc, 16 * y0 + 256]
            pix = [(px, py, z[py][px]) for py in range(y0, y0 + cases_recip.CELL_H)
                   for px in range(x0, x0 + cases_recip.CELL_W) if py < len(z) and z[py][px]]
            det = 65536 + idx
            ex = det.bit_length() - 1
            q0 = (1 << (ex + 16)) // det
            ok = []
            for q in range(q0 - 400, q0 + 401):
                base, kx, ky = plane_model(X, Y, cases_recip.SETUP_V, q, ex)
                if all(max(0, (base + kx * (16 * px + 8) + ky * (16 * py + 8)) >> 14) & 0xFFFF == zv for px, py, zv in pix):
                    ok.append(q)
            if not ok:
                bad_model += 1
                continue
            recs.append((idx, min(ok), max(ok), len(pix)))
    return recs, bad_model


def fit_setup(samples):
    """samples: [(j, qlo, qhi)]; all (k, m) with q(j) = (2k + m j) >> 8."""
    sols = []
    for m in range(-8192, 8193):
        lo, hi = -10 ** 15, 10 ** 15
        for j, qlo, qhi in samples:
            lo = max(lo, -((-(256 * qlo - m * j)) // 2))
            hi = min(hi, (256 * qhi + 255 - m * j) // 2)
            if lo > hi:
                break
        if lo <= hi:
            sols.append((m, lo, hi))
    return sols


def main():
    man = {'source': 'PSP Street E1000 (fw 6.61, PSPLink), tools/hw/ge cases_recip.py', 'recip': {}, 'setup': {}}
    lines = ['# GE reciprocal tables measured on the owner\'s PSP (tools/hw/ge/recip_solve.py).',
             '# recip <seg> <b> <m>: GERecip, i = float24 mantissa15, q = (64*b + 63 + m*(i&255)) >> 7',
             '# setup <seg> <k> <m>: GESetupRecip, idx = ((absDet<<16)>>ex) - 65536, q = (2*k + m*(idx&255)) >> 8']
    q, checks = f24_measure()
    with open(os.path.join(OUT, 'recip_float24.bin'), 'wb') as f:
        f.write(struct.pack('<32768I', *q))
    man['recip']['exponent_checks'] = checks
    unique = 0
    for seg in range(128):
        qs = q[seg * 256:(seg + 1) * 256]
        if 0 in qs:
            man['recip'][seg] = 'incomplete'
            continue
        sols = fit_recip(qs)
        if not sols:
            man['recip'][seg] = 'no linear fit'
            lines.append('# recip %d: no (b,m) fits the measurement' % seg)
            continue
        m, lo, hi = sols[0]
        npairs = sum(h - l + 1 for _, l, h in sols)
        unique += npairs == 1
        man['recip'][seg] = {'pairs': npairs}
        lines.append('recip %d %d %d' % (seg, lo, m))
    man['recip']['segments_with_unique_pair'] = unique
    man['recip']['note'] = 'all 256 inputs of every segment measured: any listed pair reproduces every input exactly'
    recs, bad = setup_measure()
    with open(os.path.join(OUT, 'recip_setup.bin'), 'wb') as f:
        for idx, lo, hi, _ in recs:
            f.write(struct.pack('<3I', idx, lo, hi))
    man['setup']['triangles'] = len(recs)
    man['setup']['model_mismatch'] = bad
    man['setup']['q_unique'] = sum(1 for r in recs if r[1] == r[2])
    by_seg = {}
    for idx, lo, hi, _ in recs:
        by_seg.setdefault(idx >> 8, []).append((idx & 255, lo, hi))
    for seg in range(256):
        sm = by_seg.get(seg)
        if not sm:
            continue
        sols = fit_setup(sm)
        if not sols:
            lines.append('# setup %d: no (k,m) fits the measurement' % seg)
            man['setup'][seg] = 'no linear fit'
            continue
        npairs = sum(h - l + 1 for _, l, h in sols)
        m, lo, hi = sols[len(sols) // 2]
        man['setup'][seg] = {'samples': len(sm), 'pairs': npairs}
        lines.append('setup %d %d %d' % (seg, lo, m))
    with open(os.path.join(OUT, 'recip_tables.txt'), 'w') as f:
        f.write('\n'.join(lines) + '\n')
    with open(os.path.join(OUT, 'recip_manifest.json'), 'w') as f:
        json.dump(man, f, indent=1)
    print('recip: unique pairs %d/128, checks %s' % (unique, checks))
    print('setup: %d triangles, %d unique q, %d model mismatches' % (len(recs), man['setup']['q_unique'], bad))


if __name__ == '__main__':
    main()
