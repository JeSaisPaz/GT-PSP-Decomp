#!/usr/bin/env python3
import argparse
import json
import os
import shutil
import struct
import subprocess
import sys
import time
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
PSPDEV = os.path.expanduser('~/pspdev')
PSPSH = PSPDEV + '/bin/pspsh'
PSPTESTS = os.path.expanduser('~/psptests')
HOSTDIR = PSPTESTS + '/timing'
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
OUT = os.path.join(REPO, 'work', 'hw', 'timing')
USBIPD = '/mnt/c/Program Files/usbipd-win/usbipd.exe'


def psp(cmd, timeout=20):
    try:
        r = subprocess.run([PSPSH, '-n', '-e', cmd], capture_output=True, text=True, timeout=timeout, cwd=PSPTESTS)
        return r.returncode, (r.stdout or '') + (r.stderr or '')
    except subprocess.TimeoutExpired:
        return None, 'timeout'


def reattach():
    out = subprocess.run([USBIPD, 'list'], capture_output=True, text=True, timeout=30).stdout
    busid = next((l.split()[0] for l in out.splitlines() if '054c:01c9' in l), None)
    if busid:
        subprocess.call([USBIPD, 'attach', '--wsl', '--busid', busid], stderr=subprocess.DEVNULL)
        time.sleep(6)


def ensure_link():
    for _ in range(3):
        rc, so = psp('pspver', 10)
        if rc == 0 and 'Version' in so:
            return True
        print('PSP shell not answering (%s); re-attaching USB' % so.strip()[:60])
        reattach()
    return False


def ensure_prx():
    src = os.path.join(HERE, 'psp')
    prx = os.path.join(src, 'timing.prx')
    mtime_main = os.path.getmtime(os.path.join(src, 'main.c'))
    if not os.path.exists(prx) or os.path.getmtime(prx) < mtime_main:
        env = dict(os.environ, PSPDEV=PSPDEV, PATH=PSPDEV + '/bin:' + os.environ['PATH'])
        subprocess.check_call(['make'], cwd=src, env=env)
    os.makedirs(HOSTDIR, exist_ok=True)
    shutil.copy(prx, os.path.join(HOSTDIR, 'timing.prx'))


def stats(xs):
    if not xs:
        return {}
    ys = sorted(xs)
    n = len(ys)
    mean = sum(ys) / n
    var = sum((x - mean) * (x - mean) for x in ys) / n
    return {
        'n': n,
        'min': ys[0],
        'max': ys[-1],
        'mean': mean,
        'median': ys[n // 2],
        'stdev': var ** 0.5,
        'p01': ys[int(n * 0.01)],
        'p99': ys[int(n * 0.99)],
    }


def analyze(d):
    o = 0
    hdr = struct.unpack_from('<10I', d, o)
    o += 40
    magic, version, nvb, nvrel, tick_res, wait_errs, pre_vc, first_vc, post_vc, tight_iters = hdr
    assert magic == 0x314D4954, hex(magic)
    vb_t = struct.unpack_from('<%dQ' % nvb, d, o)
    o += 8 * nvb
    vb_rtc = struct.unpack_from('<%dQ' % nvb, d, o)
    o += 8 * nvb
    vb_vc = struct.unpack_from('<%dI' % nvb, d, o)
    o += 4 * nvb
    rel_t = struct.unpack_from('<%dQ' % nvrel, d, o)
    o += 8 * nvrel
    rel_rtc = struct.unpack_from('<%dQ' % nvrel, d, o)
    o += 8 * nvrel
    rel_vc = struct.unpack_from('<%dI' % nvrel, d, o)
    o += 4 * nvrel
    min_ds, min_dr, chg_s, chg_r = struct.unpack_from('<QQII', d, o)

    per_dt = [vb_t[i + 1] - vb_t[i] for i in range(nvb - 1)]
    per_drtc = [vb_rtc[i + 1] - vb_rtc[i] for i in range(nvb - 1)]
    vc_d = [vb_vc[i] - vb_vc[i - 1] for i in range(1, nvb)]
    vc_hist = dict(sorted(Counter(vc_d).items()))
    rel_dt = [rel_t[i + 1] - rel_t[i] for i in range(nvrel - 1)]
    rel_drtc = [rel_rtc[i + 1] - rel_rtc[i] for i in range(nvrel - 1)]
    rel_dvc = [rel_vc[i + 1] - rel_vc[i] for i in range(nvrel - 1)]
    span_t = vb_t[-1] - vb_t[0]
    span_rtc = vb_rtc[-1] - vb_rtc[0]
    rtc_per_t = span_rtc / span_t if span_t else 0.0
    sys_per_s = tick_res / rtc_per_t if rtc_per_t else 0.0
    unit_us = 1e6 / sys_per_s if sys_per_s else None
    period_us = [x * unit_us for x in per_dt] if unit_us else list(per_dt)
    mean_dt = sum(per_dt) / len(per_dt) if per_dt else 0.0
    man = {}
    man['source'] = 'PSP Street E1000 (fw 6.61, PSPLink), tools/hw/timing/psp/main.c'
    man['magic'] = 'TIM1'
    man['version'] = version
    man['n_vblanks'] = nvb
    man['n_rel_samples'] = nvrel
    man['tight_iters'] = tight_iters
    man['vcount'] = {
        'pre': pre_vc, 'first_after_wait': first_vc, 'post': post_vc,
        'wait_errors': wait_errs,
        'first_delta': first_vc - pre_vc,
        'total_delta': post_vc - pre_vc,
        'per_wait_delta_histogram': {str(k): v for k, v in vc_hist.items()},
    }
    man['rtc_tick_resolution_ticks_per_s'] = tick_res
    man['system_time'] = {
        'rtc_ticks_per_system_unit': rtc_per_t,
        'measured_system_units_per_s': sys_per_s,
        'microseconds_per_system_unit': unit_us,
    }
    man['system_time']['tight_loop'] = {
        'iters': tight_iters,
        'min_system_step': min_ds,
        'min_rtc_step': min_dr,
        'system_changes': chg_s,
        'rtc_changes': chg_r,
    }
    man['vblank_period_system_units'] = stats(per_dt)
    man['vblank_period_rtc_ticks'] = stats(per_drtc)
    man['vblank_period_us'] = stats(period_us)
    man['vblank_hz'] = (sys_per_s / mean_dt) if mean_dt else None
    man['rel_samples'] = {
        'system_delta': stats(rel_dt),
        'rtc_delta': stats(rel_drtc),
        'vcount_delta_histogram': {str(k): v for k, v in sorted(Counter(rel_dvc).items())},
    }
    if unit_us is not None and abs(unit_us - 1.0) < 0.01:
        man['conclusion_system_time_unit'] = 'microseconds (1e6 units/s)'
    return man


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--timeout', type=float, default=180)
    a = ap.parse_args()
    ensure_prx()
    os.makedirs(HOSTDIR, exist_ok=True)
    log_path = os.path.join(HOSTDIR, 'log.txt')
    bin_path = os.path.join(HOSTDIR, 'timing.bin')
    for p in (log_path, bin_path):
        if os.path.exists(p):
            os.remove(p)
    if not ensure_link():
        sys.exit('PSP link down')
    rc, so = psp('./timing/timing.prx', 30)
    print('launch rc=%s %s' % (rc, so.strip()[:200]))
    t0 = time.time()
    txt = ''
    while time.time() - t0 < a.timeout:
        txt = open(log_path).read() if os.path.exists(log_path) else ''
        if 'DONE' in txt:
            break
        time.sleep(0.5)
    print(txt[-1000:])
    if 'DONE' not in txt:
        print('timing measurement did not finish')
        return 1
    os.makedirs(OUT, exist_ok=True)
    shutil.copy(bin_path, os.path.join(OUT, 'timing.bin'))
    shutil.copy(log_path, os.path.join(OUT, 'log.txt'))
    raw = open(bin_path, 'rb').read()
    man = analyze(raw)
    with open(os.path.join(OUT, 'manifest.json'), 'w') as ff:
        json.dump(man, ff, indent=1)
    print(json.dumps(man, indent=1))
    return 0


if __name__ == '__main__':
    sys.exit(main())
