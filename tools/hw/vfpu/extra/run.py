#!/usr/bin/env python3
"""Build/run the staged VFPU special probe and fetch work/hw/vfpu/extra_s*.bin.

Each stage is a separate PRX launch and file, so a hang names the last stage.
Before every launch host0 is probed; if it does not answer the psp-hostfs
service is restarted and host0 rechecked.  The PRX is never launched while
host0 is silent (opening host0 would block the PSP when usbhostfs_pc died).
"""
import argparse, os, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
PSPDEV = os.environ.get('RELEAN_PSPDEV', os.path.expanduser('~/pspdev'))
PSPSH = PSPDEV + '/bin/pspsh'
USBIPD = '/mnt/c/Program Files/usbipd-win/usbipd.exe'
HDIR = os.path.expanduser('~/psptests/gtvfpu')
OUTDIR = os.path.join(ROOT, 'work', 'hw', 'vfpu')
STAGES = (0, 1, 2)
FOOTER = b'\x58\x4e\x44\x00'
PRXTESTS = os.path.expanduser('~/psptests')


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


def psp(cmd, timeout=8):
    try:
        r = subprocess.run([PSPSH, '-n', '-e', cmd], capture_output=True, text=True,
                           timeout=timeout, cwd=PRXTESTS, stdin=subprocess.DEVNULL)
        return r.returncode, (r.stdout or '') + (r.stderr or '')
    except subprocess.TimeoutExpired:
        return None, 'timeout'


def host0_ok():
    rc, out = psp('ls host0:/gtvfpu', timeout=8)
    return rc == 0 and ('extra.prx' in out or 'vfpu.prx' in out or 'cases.txt' in out)


def preflight():
    """Restart hostfs and return True only when PSPLink and host0 both answer."""
    ensure_attached()
    try:
        subprocess.run(['bash', '-c', 'o2ctl services restart psp-hostfs'],
                       capture_output=True, text=True, timeout=30)
    except Exception:
        pass
    time.sleep(1.0)
    ensure_attached()
    deadline = time.time() + 12.0
    while time.time() < deadline:
        if host0_ok():
            return True
        ensure_attached()
        time.sleep(0.5)
    return False


def run_stage(stage, timeout):
    remote = '%s/extra_s%d.bin' % (HDIR, stage)
    local = os.path.join(OUTDIR, 'extra_s%d.bin' % stage)
    if not preflight():
        print('PREFLIGHT FAILED: host0 not answering; not launching stage %d' % stage)
        return None
    ensure_attached()
    if os.path.exists(remote):
        os.remove(remote)
    if os.path.exists(local):
        os.remove(local)
    print('LAUNCH stage %d' % stage, flush=True)
    try:
        subprocess.run(['timeout', '5', PSPSH, '-n', '-e', './gtvfpu/extra.prx %d' % stage],
                       stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL, timeout=8, cwd=PRXTESTS)
    except subprocess.TimeoutExpired:
        pass
    t0 = time.time()
    last = -1
    while time.time() - t0 < timeout:
        if os.path.exists(remote):
            size = os.path.getsize(remote)
            if size > 16 and size == last:
                with open(remote, 'rb') as f:
                    data = f.read()
                if data[-4:] == FOOTER:
                    subprocess.check_call(['cp', remote, local])
                    print('STAGE %d done: %d bytes in %.1fs' % (stage, size, time.time() - t0),
                          flush=True)
                    return local
            last = size
        time.sleep(0.05)
    print('STAGE %d TIMEOUT after %ds (last remote size %d)' % (stage, timeout, last),
          flush=True)
    try:
        r = subprocess.run([USBIPD, 'list'], capture_output=True, text=True, timeout=20)
        for line in (r.stdout or '').splitlines():
            if '054c:01c9' in line:
                print('USB state: ' + line.strip(), flush=True)
    except Exception:
        pass
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--build', action='store_true')
    ap.add_argument('--timeout', type=int, default=45)
    ap.add_argument('--stages', default=','.join(str(s) for s in STAGES))
    a = ap.parse_args()
    if a.build or not os.path.exists(os.path.join(HERE, 'extra.prx')):
        build()
    os.makedirs(HDIR, exist_ok=True)
    os.makedirs(OUTDIR, exist_ok=True)
    subprocess.check_call(['cp', os.path.join(HERE, 'extra.prx'), HDIR + '/extra.prx'])
    stages = [int(x) for x in a.stages.split(',') if x != '']
    for stage in stages:
        if run_stage(stage, a.timeout) is None:
            return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
