#!/usr/bin/env python3
"""Run cases.bin on the PSP (PSPLink + usbhostfs_pc on the psptests dir) and
collect the results into work/hw/ge/hw/.

usage: run.py [--timeout S]     (run gen.py first)
"""
import argparse
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
PSPDEV = os.path.expanduser('~/pspdev')
PSPSH = PSPDEV + '/bin/pspsh'
PSPTESTS = os.path.expanduser('~/psptests')
HOSTDIR = PSPTESTS + '/gehw'
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
OUT = os.path.join(REPO, 'work', 'hw', 'ge', 'hw')


USBIPD = '/mnt/c/Program Files/usbipd-win/usbipd.exe'


def psp(cmd, timeout=20):
    try:
        r = subprocess.run([PSPSH, '-n', '-e', cmd], capture_output=True, text=True, timeout=timeout, cwd=PSPTESTS)
        return r.returncode, (r.stdout or '') + (r.stderr or '')
    except subprocess.TimeoutExpired:
        return None, 'timeout'


def reattach():
    """USB drops leave the PSP 'Shared' in usbipd; attach it to WSL again."""
    out = subprocess.run([USBIPD, 'list'], capture_output=True, text=True, timeout=30).stdout
    busid = next((l.split()[0] for l in out.splitlines() if '054c:01c9' in l), None)
    if busid:
        subprocess.run([USBIPD, 'attach', '--wsl', '--busid', busid], capture_output=True, timeout=30)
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
    prx = os.path.join(src, 'gehw.prx')
    if not os.path.exists(prx) or os.path.getmtime(prx) < os.path.getmtime(os.path.join(src, 'main.c')):
        env = dict(os.environ, PSPDEV=PSPDEV, PATH=PSPDEV + '/bin:' + os.environ['PATH'])
        subprocess.check_call(['make'], cwd=src, env=env)
    shutil.copy(prx, HOSTDIR + '/gehw.prx')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--timeout', type=float, default=240)
    a = ap.parse_args()
    ensure_prx()
    out = HOSTDIR + '/out'
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    log = HOSTDIR + '/log.txt'
    if os.path.exists(log):
        os.remove(log)
    if not ensure_link():
        sys.exit('PSP link down')
    rc, so = psp('exprint', 8)
    if 'Exception' in so:
        print('stale exception, resetting'); psp('reset', 30); time.sleep(6)
    rc, so = psp('./gehw/gehw.prx', 30)
    print('launch rc=%s %s' % (rc, so.strip()[:200]))
    t0, last, stable = time.time(), -1, time.time()
    while time.time() - t0 < a.timeout:
        txt = open(log).read() if os.path.exists(log) else ''
        if 'DONE' in txt or 'FAILED' in txt or 'no cases' in txt or 'bad magic' in txt:
            break
        if len(txt) != last:
            last, stable = len(txt), time.time()
        elif time.time() - stable > 40:
            print('no progress for 40 s'); print(psp('exprint', 8)[1][:1500]); ensure_link(); break
        time.sleep(0.5)
    txt = open(log).read() if os.path.exists(log) else ''
    print(txt[-3000:])
    os.makedirs(OUT, exist_ok=True)
    n = 0
    for f in os.listdir(out):
        shutil.copy(os.path.join(out, f), os.path.join(OUT, f)); n += 1
    shutil.copy(log, os.path.join(OUT, 'log.txt')) if os.path.exists(log) else None
    print('%d result files -> %s' % (n, OUT))
    return 0 if 'DONE' in txt else 1


if __name__ == '__main__':
    sys.exit(main())
