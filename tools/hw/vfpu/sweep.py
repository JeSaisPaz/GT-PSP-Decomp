#!/usr/bin/env python3
"""Build/run the VFPU transcendental sweep probe on the PSP."""
import argparse, os, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
PSPDEV = os.environ.get('RELEAN_PSPDEV', os.path.expanduser('~/pspdev'))
PSPSH = PSPDEV + '/bin/pspsh'
USBIPD = '/mnt/c/Program Files/usbipd-win/usbipd.exe'
HDIR = os.path.expanduser('~/psptests/gtvfpu')


def build():
    env = dict(os.environ, PSPDEV=PSPDEV, PATH=PSPDEV + '/bin:' + os.environ['PATH'])
    subprocess.check_call(['make'], cwd=os.path.join(HERE, 'sweep'), env=env)


def ensure_attached():
    try:
        r = subprocess.run([USBIPD, 'list'], capture_output=True, text=True, timeout=20)
    except Exception:
        return
    for line in (r.stdout or '').splitlines():
        if '054c:01c9' in line:
            if 'Attached' not in line:
                subprocess.run([USBIPD, 'attach', '--wsl', '--busid', '3-10'],
                               capture_output=True, timeout=20)
                time.sleep(1.2)
            return


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--build', action='store_true')
    ap.add_argument('--out-dir', default='work/hw/vfpu')
    ap.add_argument('--timeout', type=int, default=60)
    ap.add_argument('args', nargs=argparse.REMAINDER)
    a = ap.parse_args()
    if a.build or not os.path.exists(os.path.join(HERE, 'sweep', 'sweep.prx')):
        build()
    if not a.args:
        return 0
    os.makedirs(HDIR, exist_ok=True)
    subprocess.check_call(['cp', os.path.join(HERE, 'sweep', 'sweep.prx'), HDIR + '/sweep.prx'])
    outname = a.args[6]
    local = os.path.join(a.out_dir, outname)
    os.makedirs(a.out_dir, exist_ok=True)
    if os.path.exists(local):
        os.remove(local)
    remote = HDIR + '/' + outname
    count = int(a.args[5], 0)
    cmd = './gtvfpu/sweep.prx ' + ' '.join(a.args)
    for attempt in range(3):
        if os.path.exists(remote):
            os.remove(remote)
        ensure_attached()
        try:
            subprocess.run(['timeout', '5', PSPSH, '-n', '-e', cmd],
                           stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                           stderr=subprocess.DEVNULL, timeout=8,
                           cwd=os.path.expanduser('~/psptests'))
        except subprocess.TimeoutExpired:
            pass
        t0 = time.time()
        while time.time() - t0 < a.timeout:
            if os.path.exists(remote) and os.path.getsize(remote) == count * 4:
                subprocess.check_call(['cp', remote, local])
                print('%s: %d words in %.1fs' % (local, count, time.time() - t0))
                return 0
            time.sleep(0.05)
        time.sleep(1.0)
    print('timeout waiting for', outname)
    return 1


if __name__ == '__main__':
    sys.exit(main())
