#!/usr/bin/env python3
"""Build/run the scalar FPU probe on the PSP and fetch work/hw/vfpu/fpu.bin."""
import argparse, os, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
PSPDEV = os.environ.get('RELEAN_PSPDEV', os.path.expanduser('~/pspdev'))
PSPSH = PSPDEV + '/bin/pspsh'
USBIPD = '/mnt/c/Program Files/usbipd-win/usbipd.exe'
HDIR = os.path.expanduser('~/psptests/gtvfpu')
REMOTE = HDIR + '/fpu.bin'
LOCAL = os.path.join(ROOT, 'work', 'hw', 'vfpu', 'fpu.bin')


def build():
    env = dict(os.environ, PSPDEV=PSPDEV, PATH=PSPDEV + '/bin:' + os.environ['PATH'])
    subprocess.check_call(['make'], cwd=HERE, env=env)


def ensure_attached():
    try:
        r = subprocess.run([USBIPD, 'list'], capture_output=True, text=True, timeout=20)
    except Exception:
        return
    for line in (r.stdout or '').splitlines():
        if '054c:01c9' in line and 'Attached' not in line:
            subprocess.run([USBIPD, 'attach', '--wsl', '--busid', '3-10'],
                           capture_output=True, timeout=20)
            time.sleep(1.2)
            return


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--build', action='store_true')
    ap.add_argument('--timeout', type=int, default=60)
    a = ap.parse_args()
    if a.build or not os.path.exists(os.path.join(HERE, 'fpu.prx')):
        build()
    os.makedirs(HDIR, exist_ok=True)
    os.makedirs(os.path.dirname(LOCAL), exist_ok=True)
    subprocess.check_call(['cp', os.path.join(HERE, 'fpu.prx'), HDIR + '/fpu.prx'])
    if os.path.exists(REMOTE):
        os.remove(REMOTE)
    if os.path.exists(LOCAL):
        os.remove(LOCAL)
    ensure_attached()
    try:
        subprocess.run(['timeout', '5', PSPSH, '-n', '-e', './gtvfpu/fpu.prx'],
                       stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL, timeout=8,
                       cwd=os.path.expanduser('~/psptests'))
    except subprocess.TimeoutExpired:
        pass
    t0 = time.time()
    last = -1
    while time.time() - t0 < a.timeout:
        if os.path.exists(REMOTE):
            size = os.path.getsize(REMOTE)
            if size > 16 and size == last:
                with open(REMOTE, 'rb') as f:
                    data = f.read()
                if data[-4:] == b'\x44\x4e\x45\x00':  # footer 0x00454E44? fixed below
                    subprocess.check_call(['cp', REMOTE, LOCAL])
                    print('%s: %d bytes in %.1fs' % (LOCAL, size, time.time() - t0))
                    return 0
            last = size
        time.sleep(0.05)
    print('timeout waiting for fpu.bin')
    return 1


if __name__ == '__main__':
    sys.exit(main())
