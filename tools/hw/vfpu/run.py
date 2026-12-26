#!/usr/bin/env python3
"""Unattended PSP hardware test runner.

One PRX runs a whole case file; the host driver polls host0 for BEGIN/END,
and when a case traps it reads PSPLink's exception dump (EPC/cause/regs),
skips the faulting instruction with `setreg $epc` + `exresume`, and lets the
batch continue.  If the skip does not clear the trap the driver escalates
through the recovery ladder and resumes the batch at the next case.

usage:
  run.py --suite cases/g6_traps.txt --name g6_traps
  run.py --suite cases/vfpu_lane.txt --name vfpu_lane
  run.py --demo-traps                 # 4 deliberate user-mode traps in a row

Results append to results/<name>.jsonl (one JSON object per case).
Recovery attempts append to results/recovery.log.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
PSPDEV = os.environ.get('RELEAN_PSPDEV', os.path.expanduser('~/pspdev'))
PSPSH = PSPDEV + '/bin/pspsh'
PSPTESTS = os.path.expanduser('~/psptests')
HDIR = PSPTESTS + "/gtvfpu"              # host0:/gtvfpu
MODULE = './gtvfpu/vfpu.prx'
USBIPD = '/mnt/c/Program Files/usbipd-win/usbipd.exe'
BUSID = '5-10'
RESULTS = os.path.join(HERE, 'results')

GPR_NAMES = ('v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 t8 t9').split()
FPR_NAMES = ['f%d' % i for i in range(20)]
EXC_NAMES = {0: 'Int', 1: 'Mod', 2: 'TLBL', 3: 'TLBS', 4: 'AdEL', 5: 'AdES',
             6: 'IBE', 7: 'DBE', 8: 'Sys', 9: 'Bp', 10: 'RI', 11: 'CpU',
             12: 'Ov', 13: 'Tr', 15: 'FPE'}


def sh(args, timeout=15):
    """Run a host command; return (rc, output).  rc None = timeout/absent."""
    try:
        r = subprocess.run(args, capture_output=True, text=True, timeout=timeout,
                           cwd=PSPTESTS)
        return r.returncode, (r.stdout or '') + (r.stderr or '')
    except (subprocess.TimeoutExpired, FileNotFoundError, OSError) as e:
        return None, str(e)


def now():
    return time.strftime('%H:%M:%S')


class Rig:
    def __init__(self, logpath):
        self.logpath = logpath
        self.recoveries = []

    def log(self, msg):
        line = '%s %s' % (now(), msg)
        print(line, flush=True)
        with open(self.logpath, 'a') as f:
            f.write(line + '\n')

    # ---- primitives -------------------------------------------------------
    def psp(self, cmd, timeout=10):
        return sh([PSPSH, '-n', '-e', cmd], timeout=timeout)

    def shell_ok(self):
        rc, out = self.psp('pspver', timeout=8)
        return rc == 0 and 'Version:' in out

    def hostfs_ok(self):
        rc, out = self.psp('ls host0:/gtvfpu', timeout=8)
        return rc == 0 and ('cases.txt' in out or 'vfpu.prx' in out)

    def exprint(self):
        """Return parsed exception dict, or None when PSPLink reports none."""
        rc, out = self.psp('exprint', timeout=8)
        if rc != 0 or 'Exception' not in out:
            return None
        d = {'raw': out.strip()}
        for key, pat in (('name', r'^Exception - (.+)$'), ('thread', r'^Thread ID - (\S+)'),
                         ('module', r'^Mod Name\s+- (\S+)'), ('epc', r'^EPC\s+- (0x[0-9a-fA-F]+)'),
                         ('cause', r'^Cause\s+- (0x[0-9a-fA-F]+)'),
                         ('badvaddr', r'^BadVAddr\s+- (0x[0-9a-fA-F]+)'),
                         ('status', r'^Status\s+- (0x[0-9a-fA-F]+)')):
            m = re.search(pat, out, re.M)
            if m:
                d[key] = m.group(1)
        # registers are printed as "name:0x........"
        d['regs'] = {m.group(1): int(m.group(2), 16)
                     for m in re.finditer(r'\b([a-z][a-z0-9]{1,2}):0x([0-9a-fA-F]{8})', out)}
        if 'cause' in d:
            d['exc_code'] = (int(d['cause'], 16) >> 2) & 0x1f
            d['exc_name'] = EXC_NAMES.get(d['exc_code'], str(d['exc_code']))
        return d

    def skip_trap(self, epc, cid, out_path):
        """Resume after the faulting instruction and wait for that case's END.
        A batch of consecutive traps re-traps immediately at the next case, so
        the exception dump is not a usable completion signal: the END line is."""
        cmd = 'setreg $epc 0x%08x' % (epc + 4)
        rc, out = self.psp(cmd, timeout=8)
        if rc != 0:
            self.log('SKIP %s rc=%s out=%r' % (cmd, rc, out.strip()[:80]))
            return False
        self.psp('exresume', timeout=8)
        deadline = time.time() + 3
        while time.time() < deadline:
            _, ended, done = read_outcome(out_path)
            if cid in ended or done:
                return True
            time.sleep(0.1)
        return False

    def wait_hostfs(self, seconds=12):
        """usbhostfs_pc can SIGSEGV after a PSP reset; its service supervisor
        restarts it within ~1 s, so only wait and retry host0 here."""
        t0 = time.time()
        while time.time() - t0 < seconds:
            if self.hostfs_ok():
                return True
            time.sleep(0.5)
        self.log('host0 still not answering after %ds' % seconds)
        return False

    def mod_loaded(self):
        rc, out = self.psp('modlist', timeout=8)
        return rc == 0 and 'gt_vfpu' in out

    # ---- recovery ladder ---------------------------------------------------
    def _step(self, name, fn, verify_timeout=12):
        t0 = time.time()
        detail = ''
        try:
            detail = fn() or ''
        except Exception as e:                      # noqa: BLE001 - ladder must not die
            detail = 'exception: %s' % e
        ok = False
        deadline = time.time() + verify_timeout
        while time.time() < deadline:
            if not self.hostfs_ok():
                self.wait_hostfs()
            if self.shell_ok() and self.hostfs_ok() and self.exprint() is None:
                ok = True
                break
            time.sleep(0.5)
        rec = {'step': name, 'ok': ok, 'detail': str(detail).strip()[:400],
               'seconds': round(time.time() - t0, 2)}
        self.recoveries.append(rec)
        self.log('RECOVERY %-22s ok=%s (%.1fs) %s' % (name, ok, rec['seconds'], rec['detail']))
        return ok

    def find_busid(self):
        rc, out = sh([USBIPD, 'list'], timeout=25)
        for line in (out or '').splitlines():
            if '054c:01c9' in line:
                return line.split()[0]
        return BUSID

    def recover(self, why):
        """Escalate through every available software recovery.  True if the
        shell, host0 and a clean exception state are all back.  The psp-hostfs
        supervisor restarts usbhostfs_pc by itself after a crash, so this
        ladder waits for it instead of restarting the service."""
        self.log('RECOVERY START (%s)' % why)
        if self.shell_ok():
            if self._step('psplink-reset', lambda: self.psp('reset', timeout=30)):
                return True
        elif self._step('shell-reconnect', lambda: 'waiting for usb auto-attach', verify_timeout=10):
            return True
        if os.path.exists(USBIPD):
            def usbip():
                busid = self.find_busid()
                r1 = sh([USBIPD, 'detach', '--busid', busid], timeout=20)
                time.sleep(1.0)
                r2 = sh([USBIPD, 'attach', '--wsl', '--busid', busid], timeout=20)
                return 'busid=%s detach=%s attach=%s' % (busid, r1, r2)
            if self._step('usbipd-detach-attach', usbip, verify_timeout=25):
                return True
        self.log('RECOVERY FAILED')
        return False


def ensure_prx():
    """Build the probe when it is missing or older than its source."""
    prx = os.path.join(HERE, "psp", "vfpu.prx")
    src = os.path.join(HERE, 'psp', 'main.c')
    if os.path.exists(prx) and os.path.getmtime(prx) >= os.path.getmtime(src):
        return
    env = dict(os.environ, PSPDEV=PSPDEV, PATH=PSPDEV + '/bin:' + os.environ['PATH'])
    subprocess.check_call(['make'], cwd=os.path.join(HERE, 'psp'), env=env)


def parse_cases(path):
    cases = []
    with open(path) as f:
        for line in f:
            line = line.rstrip('\n')
            if not line or line.startswith('#'):
                continue
            fields = line.split(':')
            assert len(fields) == 10, 'bad case line %r' % line[:80]
            cases.append({'id': fields[0], 'trap': fields[1] == 't', 'line': line})
    ids = [c['id'] for c in cases]
    assert len(set(ids)) == len(ids), 'duplicate case ids'
    return cases


def parse_end(line):
    """END id:gpr16:fpr20:hi:lo:fcsr:memhex -> dict"""
    body = line[4:]
    p = body.split(':')
    if len(p) != 7:
        return None
    return {
        'id': p[0],
        'gpr': dict(zip(GPR_NAMES, p[1].split(','))),
        'fpr': dict(zip(FPR_NAMES, p[2].split(','))),
        'hi': p[3], 'lo': p[4], 'fcsr': p[5], 'mem': p[6],
    }


def read_outcome(path):
    """Parse host0:/gtvfpu/hw.txt into (begun, ended, done)."""
    begun, ended, done = [], {}, False
    try:
        with open(path, 'r', errors='replace') as f:
            for line in f:
                line = line.rstrip('\n')
                if line.startswith('BEGIN '):
                    begun.append(line[6:].strip())
                elif line.startswith('END '):
                    r = parse_end(line)
                    if r:
                        ended[r['id']] = r
                elif line.startswith('DONE'):
                    done = True
    except FileNotFoundError:
        pass
    return begun, ended, done


def run_suite(rig, suite_path, name, start=0, batch_timeout=240):
    cases = parse_cases(suite_path)
    index = {c['id']: i for i, c in enumerate(cases)}
    if rig.exprint() is not None:
        rig.log('stale exception at suite start; recovering')
        if not rig.recover('stale exception at suite start'):
            return {'ok': 0, 'trap': 0, 'needs_power_cycle': len(cases),
                    'done': False, 'rows': os.path.join(RESULTS, name + '.jsonl')}
    os.makedirs(HDIR, exist_ok=True)
    shutil.copy(os.path.join(HERE, "psp", "vfpu.prx"), HDIR + "/vfpu.prx")
    shutil.copy(suite_path, HDIR + '/cases.txt')
    out = HDIR + '/hw.txt'
    if os.path.exists(out):
        os.remove(out)
    os.makedirs(RESULTS, exist_ok=True)
    rows_path = os.path.join(RESULTS, name + '.jsonl')
    if start == 0 and os.path.exists(rows_path):
        os.remove(rows_path)
    traps = {}
    aborted = {}                  # id -> reason (hang / died / timeout, recovered)
    nc = {}                       # id -> reason (needs power cycle)
    i = start
    launch_fails = 0
    while i < len(cases):
        rc, so = rig.psp('%s %d' % (MODULE, i), timeout=20)
        if rc != 0:
            rig.log('LAUNCH FAILED %s at %d rc=%s %s' % (name, i, rc, so.strip()[:120]))
            launch_fails += 1
            if launch_fails > 3 or not rig.recover('launch failed'):
                for c in cases[i:]:
                    nc[c['id']] = 'needs-power-cycle (launch failed, recovery exhausted)'
                break
            continue
        launch_fails = 0
        rig.log('LAUNCH %s at %d rc=%s' % (name, i, rc))
        last = None
        stable = time.time()
        launch_t0 = time.time()
        fatal = None
        culprit = None
        while True:
            if time.time() - launch_t0 > batch_timeout:
                fatal = 'batch timeout'
                break
            begun, ended, done = read_outcome(out)
            size = os.path.getsize(out) if os.path.exists(out) else 0
            if done:
                break
            if size != last:
                last = size
                stable = time.time()
                time.sleep(0.15)
                continue
            if time.time() - stable < 1.2:
                time.sleep(0.15)
                continue
            # no file progress: a trap, a dead module, or a hang
            ex = rig.exprint()
            if ex:
                pending = [cid for cid in reversed(begun) if cid not in ended]
                culprit = pending[0] if pending else None
                if culprit is None:
                    fatal = 'exception without a pending BEGIN'
                    break
                epc = int(ex.get('epc', '0x0'), 16)
                traps[culprit] = ex
                rig.log('TRAP %s %s cause=%s epc=0x%08x badvaddr=%s' % (
                    culprit, ex.get('name'), ex.get('cause'), epc, ex.get('badvaddr')))
                if epc and rig.skip_trap(epc, culprit, out):
                    rig.log('RECOVERED %s by epc-skip' % culprit)
                    stable = time.time()
                    time.sleep(0.2)
                    continue
                if rig.recover('trap at %s not skippable' % culprit):
                    fatal = 'reset'
                else:
                    fatal = 'needs-power-cycle'
                break
            if not rig.mod_loaded():
                fatal = 'module exited without DONE'
                pending = [cid for cid in reversed(begun) if cid not in ended]
                culprit = pending[0] if pending else None
                break
            if time.time() - stable > 8:
                fatal = 'hang (module loaded, no progress, no exception)'
                pending = [cid for cid in reversed(begun) if cid not in ended]
                culprit = pending[0] if pending else None
                break
        if fatal is None:
            break
        if fatal == 'needs-power-cycle':
            rig.log('FATAL %s (%s) at %s' % (fatal, name, culprit or '?'))
            base = index[culprit] + 1 if culprit else i
            if culprit:
                nc[culprit] = 'needs-power-cycle (skip and reset failed)'
            for c in cases[base:]:
                nc.setdefault(c['id'], fatal)
            break
        rig.log('FATAL %s (%s) at %s; attempting recovery' % (fatal, name, culprit or '?'))
        if culprit:
            aborted[culprit] = fatal
        if rig.recover(fatal):
            i = (index[culprit] + 1) if culprit else i + 1
            rig.log('RESUMING at %d after recovery' % i)
            continue
        base = index[culprit] + 1 if culprit else i
        for c in cases[base:]:
            nc.setdefault(c['id'], 'needs-power-cycle (%s, recovery exhausted)' % fatal)
        break
    begun, ended, done = read_outcome(out)
    for c in cases:
        cid = c['id']
        if cid in nc:
            row = {'suite': name, 'id': cid, 'status': 'needs-power-cycle',
                   'reason': nc[cid], 'recoveries': rig.recoveries[-6:]}
            if cid in traps:
                row['exception'] = traps[cid]
            write_row(rows_path, row)
        elif cid in aborted:
            write_row(rows_path, {'suite': name, 'id': cid, 'status': 'aborted',
                                  'reason': aborted[cid],
                                  'recoveries': rig.recoveries[-4:]})
        elif cid in traps:
            row = {'suite': name, 'id': cid, 'status': 'trap',
                   'exc_name': traps[cid].get('exc_name'),
                   'cause': traps[cid].get('cause'),
                   'epc': traps[cid].get('epc'),
                   'badvaddr': traps[cid].get('badvaddr'),
                   'exception': traps[cid]}
            if cid in ended:
                row['post_skip'] = ended[cid]
            write_row(rows_path, row)
        elif cid in ended:
            write_row(rows_path, {'suite': name, 'id': cid, 'status': 'ok',
                                  'outputs': ended[cid]})
        else:
            write_row(rows_path, {'suite': name, 'id': cid, 'status': 'missing'})
    n_ok = sum(1 for c in cases if c['id'] in ended and c['id'] not in traps)
    n_trap = sum(1 for c in cases if c['id'] in traps)
    n_nc = len(nc)
    rig.log('SUITE %s done=%s ok=%d trap=%d needs-power-cycle=%d' % (
        name, done, n_ok, n_trap, n_nc))
    return {'ok': n_ok, 'trap': n_trap, 'needs_power_cycle': n_nc,
            'done': done, 'rows': rows_path}


def write_row(path, row):
    with open(path, 'a') as f:
        f.write(json.dumps(row, sort_keys=True) + '\n')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--suite')
    ap.add_argument('--name')
    ap.add_argument('--start', type=int, default=0)
    ap.add_argument('--timeout', type=int, default=240)
    ap.add_argument('--demo-traps', action='store_true')
    ap.add_argument('--selftest-recovery', action='store_true')
    args = ap.parse_args()
    os.makedirs(RESULTS, exist_ok=True)
    ensure_prx()
    rig = Rig(os.path.join(RESULTS, 'recovery.log'))
    if args.selftest_recovery:
        ok = rig.recover('selftest')
        print(json.dumps({'recovered': ok, 'steps': rig.recoveries}))
        return 0 if ok else 1
    if args.demo_traps:
        suite = os.path.join(HERE, 'cases', 'demo_traps.txt')
        r = run_suite(rig, suite, 'demo_traps', batch_timeout=args.timeout)
        print(json.dumps(r))
        return 0 if r['needs_power_cycle'] == 0 else 1
    if not args.suite:
        ap.error('--suite or --demo-traps required')
    name = args.name or os.path.splitext(os.path.basename(args.suite))[0]
    r = run_suite(rig, args.suite, name, start=args.start, batch_timeout=args.timeout)
    print(json.dumps(r))
    return 0 if r['needs_power_cycle'] == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
