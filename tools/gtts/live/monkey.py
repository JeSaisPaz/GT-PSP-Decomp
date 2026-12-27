#!/usr/bin/env python3
"""Random live play of the game: crashes, hangs, lost saves.

  python3 tools/gtts/live/monkey.py --game PROGRAM --disc DISC.iso --save SAVE [--builtin DIR]
                                    --seed N [--seconds 300] [--config none|samples|faulty|cycle]
  python3 tools/gtts/live/monkey.py ... --seeds 1-60 --jobs 3 [--config cycle]
  python3 tools/gtts/live/monkey.py ... --replay LIST --expect crash|hang|error:SUBSTR|exit:REASON
  python3 tools/gtts/live/monkey.py ... --minimize LIST --expect ... --out-find FILE
  python3 tools/gtts/live/monkey.py ... --seed N --seconds 1800 --memory-csv FILE

A seed starts the game hidden with a copy of the save (run.py's launcher plan, --builtin, --no-pace) and
plays from a random generator: pad, keyboard and mouse, most of the time on the second main-menu page
(music, photo, benchmark, mods), in Options and in the pause menu of a race; sometimes a race, the
dealer, a save. It watches the process, vblanks (a 20 s gap is a hang), the logs, memory, open files,
threads, children, temp folders, settings.json and that the save loads again.

The input list of every run is run-N/inputs.txt (guest microseconds and command); the same seed gives the
same run. A find is kept as a small input list under tools/gtts/live/monkey/.
"""
import argparse
import hashlib
import json
import os
import random
import re
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'tools/recomp'))
sys.path.insert(0, str(HERE))
from ctl import Ctl  # noqa: E402

SAMPLE_MODS = ['autumn-cup', 'dealer-of-the-day', 'custom-menu-page', 'dev-overlay']
CONFIGS = ['none', 'samples', 'faulty']
HANG_SECONDS = 20.0
CHUNK_US = 250_000
SAMPLE_US = 5_000_000
FAULTY_MAIN = '''import { on } from "gtts:events";
let n: int = 0;
export function main(): void {
  on("menu_open", () => {
    while (n >= 0) {
      n = 1;
    }
  });
}
'''
FAULTY_TOML = '''id = "t-broken"
name = "The broken one"
version = "1.2.0"
author = "Tester"
description = "x"
game = "UCES01245@2.00"
api = "^1.1"
'''
# A lost find must not match the ordinary lines: the import policy mentions an error path.
ERROR = re.compile(r'(^\[crash\]|SIGSEGV|SIGBUS|SIGILL|SIGFPE|SIGABRT|^\[error\]|\berror\b|\bassert(?:ion)?\b|'
                   r'off until the next start|\[mods\] @|^\[script\]|skipped: it |\[bench\] left behind)', re.I)
BENIGN = ('import-policy', 'NPDRM error path')
STOP_REASON = re.compile(r'^(?:stop_reason: |\[boot\] stopped: )(.+)$', re.M)
TILES = re.compile(r'^\[gtts\] tiles page (\d+)$')
MENU = re.compile(r'^\[gtts\] event menu_open (\S+)$')
TILE = re.compile(r'^\[gtts\] event tile_press (\S+)$')
RACE = re.compile(r'^\[gtts\] event race_start\b')


class Failed(Exception):
    pass


class Hang(Exception):
    pass


class Stopped(Exception):
    def __init__(self, code, reason, crash):
        super().__init__(f'exit {code} ({reason or crash})')
        self.code, self.reason, self.crash = code, reason, crash


class Tail:
    """New complete lines of a file written by the game."""

    def __init__(self, path):
        self.path = Path(path)
        self.at = 0
        self.partial = ''

    def read(self):
        try:
            with open(self.path, 'rb') as f:
                f.seek(self.at)
                data = f.read()
                self.at = f.tell()
        except FileNotFoundError:
            return []
        if not data:
            return []
        text = self.partial + data.decode('utf-8', 'replace')
        lines = text.split('\n')
        self.partial = lines.pop()
        return lines


class Watcher:
    def __init__(self, logs, config, game_log):
        self.tails = [Tail(p) for p in logs]
        self.config = config
        self.game_tail_index = logs.index(game_log)
        self.menus = []          # (t, menu id)
        self.tiles = []          # (t, page)
        self.tile_press = []     # (t, id)
        self.race_starts = []    # t
        self.errors = []         # dicts
        self.expected = []       # dicts
        self.stop_reason = ''
        self.crash = ''
        self.recent = []         # last lines of both logs
        self.t = 0

    def poll(self, t):
        self.t = t
        for index, tail in enumerate(self.tails):
            for line in tail.read():
                self.recent.append(line)
                if len(self.recent) > 60:
                    del self.recent[:20]
                m = MENU.match(line)
                if m and index == self.game_tail_index:
                    self.menus.append((t, m.group(1)))
                m = TILES.match(line)
                if m and index == self.game_tail_index:
                    self.tiles.append((t, int(m.group(1))))
                m = TILE.match(line)
                if m and index == self.game_tail_index:
                    self.tile_press.append((t, m.group(1)))
                if index == self.game_tail_index and RACE.match(line):
                    self.race_starts.append(t)
                m = STOP_REASON.match(line)
                if m:
                    self.stop_reason = m.group(1).strip()
                if '[crash]' in line:
                    self.crash = line.strip()
                if ERROR.search(line) and not any(b in line for b in BENIGN):
                    entry = {'t': t, 'line': line.strip()}
                    expected = self.config == 'faulty' and 't-broken' in line and 'off until the next start' in line
                    if expected:
                        self.expected.append(entry)
                    else:
                        self.errors.append(entry)

    def last_menu(self):
        return self.menus[-1][1] if self.menus else None

    def tiles_page(self):
        return self.tiles[-1][1] if self.tiles else None

    def tiles_count(self):
        return len(self.tiles)


def sha_files(folder):
    out = {}
    folder = Path(folder)
    if not folder.exists():
        return out
    for path in sorted(folder.rglob('*')):
        if path.is_file():
            out[str(path.relative_to(folder))] = hashlib.sha256(path.read_bytes()).hexdigest()
    return out


def proc_stats(pid):
    stats = {'rss_kb': 0, 'hwm_kb': 0, 'threads': 0, 'fds': 0, 'children': 0}
    try:
        for line in Path(f'/proc/{pid}/status').read_text().splitlines():
            if line.startswith('VmRSS:'):
                stats['rss_kb'] = int(line.split()[1])
            elif line.startswith('VmHWM:'):
                stats['hwm_kb'] = int(line.split()[1])
            elif line.startswith('Threads:'):
                stats['threads'] = int(line.split()[1])
        stats['fds'] = len(os.listdir(f'/proc/{pid}/fd'))
        names = os.listdir(f'/proc/{pid}/task')
        kids = set()
        for tid in names:
            try:
                text = Path(f'/proc/{pid}/task/{tid}/children').read_text().strip()
            except OSError:
                continue
            kids.update(int(x) for x in text.split())
        stats['children'] = len(kids)
        stats['child_pids'] = sorted(kids)
    except OSError:
        pass
    return stats


def run_tool(command, what):
    done = subprocess.run([str(c) for c in command], capture_output=True, text=True)
    if done.returncode:
        raise Failed(f'{what}: {(done.stderr or done.stdout).strip()[-400:]}')
    return done.stdout


def cargo_binary(package, binary):
    run_tool(['cargo', 'build', '--quiet', '--manifest-path', ROOT / 'rust/Cargo.toml', '-p', package, '--bin', binary],
             f'cargo build {binary}')
    return Path(os.environ.get('CARGO_TARGET_DIR') or ROOT / 'rust/target') / 'debug' / binary


def prepare_run(folder, options, mods, save_from=None):
    """Sets the folder up like run.py's play(): launcher plan, copy of the save, hidden start command."""
    shutil.rmtree(folder, ignore_errors=True)
    for sub in ('data/game', 'state', 'mods', 'vanilla', 'tmp'):
        (folder / sub).mkdir(parents=True)
    (folder / 'data/disc').symlink_to(options.disc)
    launcher = [options.launcher, '--data-root', folder / 'data', '--state-dir', folder / 'state',
                '--mods-dir', folder / 'mods', '--standard-memstick', folder / 'vanilla', '--game-exe', options.game]

    def gtlauncher(*args):
        return run_tool([*launcher, *args], f'gtlauncher {args[0]}')

    gtlauncher('--create-preset', 'live')
    for mod_id, source in mods:
        pkg = folder / 'pkg' / mod_id
        shutil.copytree(source, pkg)
        run_tool([options.gtmod, 'build', pkg], f'gtmod build {mod_id}')
        gtlauncher('--profile', 'live', '--install-mod', pkg, '--enable-mod', mod_id)
    plan = json.loads(gtlauncher('--profile', 'live', '--print-launch-plan'))
    save = save_from or options.save
    for stick in (Path(plan['save_dir']), folder / 'vanilla'):
        shutil.copytree(save, stick, dirs_exist_ok=True)
    command = [a for a in plan['argv'] if a != '--window'] + ['--no-pace']
    if '--builtin' not in command:
        command += ['--builtin', str(options.builtin)]
    return plan, command


class Session:
    """One hidden game under --control, with its logs and watches."""

    def __init__(self, folder, options, mods, config, save_from=None, record=True, memory_csv=None):
        self.folder = Path(folder)
        self.options = options
        self.config = config
        self.mods = mods
        self.record = record
        self.memory_csv = memory_csv
        self.plan, command = prepare_run(self.folder, options, mods, save_from)
        self.engine_log = Path(self.plan['log'])
        self.game_log = self.folder / 'game.log'
        self.settings_path = None
        argv = self.plan['argv']
        if '--settings' in argv:
            self.settings_path = Path(argv[argv.index('--settings') + 1])
        self.settings_before = self.settings_path.exists() if self.settings_path else False
        self.control = self.folder / 'sock'
        env = dict(os.environ, **self.plan['env'], SDL_AUDIODRIVER='dummy', SDL_AUDIO_DRIVER='dummy',
                   SDL_VIDEODRIVER='offscreen', TMPDIR=str(self.folder / 'tmp'))
        with open(self.game_log, 'w') as out:
            self.proc = subprocess.Popen(command + ['--control', str(self.control)], cwd=self.plan['cwd'], env=env,
                                         stdout=out, stderr=subprocess.STDOUT)
        for _ in range(600):
            if self.control.exists() or self.proc.poll() is not None:
                break
            try:
                self.proc.wait(0.05)
            except subprocess.TimeoutExpired:
                pass
        if not self.control.exists():
            raise Failed('the game did not start')
        self.ctl = Ctl(str(self.control), timeout=30)
        self.ctl.s.settimeout(HANG_SECONDS)
        self.game_us = 0
        self.last_frame_wall = time.monotonic()
        self.watcher = Watcher([self.engine_log, self.game_log], config, self.game_log)
        self.actions = []        # (t_us, command)
        self.samples = []        # (t_us, rss_kb, hwm_kb, threads, fds, children)
        self.sample_at = 0
        self.child_pids = set()
        self.last_cmd = ''
        self.start_time = time.time()
        now = self._raw('run 1')
        self.game_us = int(now)
        self.wall_start = time.monotonic()
        self.sample()

    def _raw(self, line):
        self.last_cmd = line
        try:
            self.ctl.f.write(line + '\n')
            self.ctl.f.flush()
            reply = self.ctl.f.readline()
        except (TimeoutError, OSError) as error:
            raise Hang(f'{line}: {error}') from error
        if not reply:
            # the game closed the control socket: it is ending, and its reason is in the log
            try:
                self.proc.wait(5)
            except subprocess.TimeoutExpired:
                pass
            time.sleep(0.05)
            self.watcher.poll(self.game_us)
            code = self.proc.poll()
            raise Stopped(code if code is not None else -1, self.watcher.stop_reason, self.watcher.crash)
        reply = reply.rstrip('\n')
        if not reply.startswith('ok'):
            return None
        return reply[3:]

    def cmd(self, line, record=None):
        record = self.record if record is None else record
        reply = self._raw(line)
        if reply is None:
            return False
        try:
            now = int(reply)
            if now > self.game_us:
                self.game_us = now
        except ValueError:
            pass
        self.last_frame_wall = time.monotonic()
        if record and line.split()[0] in ('pad', 'mouse', 'key', 'write'):
            self.actions.append((self.game_us, line))
        self.watcher.poll(self.game_us)
        self._check_exit()
        return True

    def _check_exit(self):
        code = self.proc.poll()
        if code is not None:
            time.sleep(0.05)
            self.watcher.poll(self.game_us)
            raise Stopped(code, self.watcher.stop_reason, self.watcher.crash)

    def run(self, us):
        remaining = int(us)
        while remaining > 0:
            step = min(remaining, CHUNK_US)
            reply = self._raw(f'run {step}')
            if reply is None:
                raise Failed('run refused')
            now = int(reply)
            if now <= self.game_us:
                raise Hang(f'virtual time stood at {now} for {step} us')
            self.game_us = now
            self.last_frame_wall = time.monotonic()
            remaining -= step
            self.watcher.poll(self.game_us)
            self.sample_if_due()
            self._check_exit()

    def advance_to(self, t_us):
        if t_us > self.game_us:
            self.run(t_us - self.game_us)

    def sample(self):
        st = proc_stats(self.proc.pid)
        wall = time.monotonic() - self.wall_start
        entry = {'t': self.game_us, 'wall': wall, 'rss_kb': st['rss_kb'], 'hwm_kb': st['hwm_kb'],
                 'threads': st['threads'], 'fds': st['fds'], 'children': st['children']}
        self.samples.append(entry)
        for pid in st.get('child_pids', []):
            self.child_pids.add(pid)
        if self.memory_csv:
            path = Path(self.memory_csv)
            path.parent.mkdir(parents=True, exist_ok=True)
            new = not path.exists() or path.stat().st_size == 0
            with open(path, 'a') as out:
                if new:
                    out.write('game_us,wall_s,rss_kb,hwm_kb,threads,fds,children\n')
                out.write(f"{self.game_us},{wall:.2f},{st['rss_kb']},{st['hwm_kb']},{st['threads']},"
                          f"{st['fds']},{st['children']}\n")
        return entry

    def sample_if_due(self):
        if self.game_us - self.sample_at >= SAMPLE_US:
            self.sample_at = self.game_us
            self.sample()

    def quit(self):
        try:
            self._raw('quit')
        except (Hang, Stopped, Failed):
            pass
        try:
            self.proc.wait(30)
        except subprocess.TimeoutExpired:
            self.proc.kill()
            self.proc.wait()
            return 'quit timed out'
        time.sleep(0.1)
        self.watcher.poll(self.game_us)
        return ''

    def kill(self):
        if self.proc.poll() is None:
            self.proc.kill()
            try:
                self.proc.wait(5)
            except subprocess.TimeoutExpired:
                pass

    def drain(self):
        time.sleep(0.1)
        self.watcher.poll(self.game_us)

    def leftovers(self):
        """Children still alive and folders left in TMPDIR after the game ended."""
        found = []
        alive = []
        for pid in sorted(self.child_pids):
            try:
                os.kill(pid, 0)
                alive.append(pid)
            except OSError:
                pass
        # any process whose command line names this run's temporary folder (a benchmark child)
        for entry in Path('/proc').iterdir():
            if not entry.name.isdigit():
                continue
            try:
                cmdline = (entry / 'cmdline').read_bytes().decode('utf-8', 'replace')
            except OSError:
                continue
            if str(self.folder / 'tmp') in cmdline or '--bench' in cmdline and str(self.folder) in cmdline:
                pid = int(entry.name)
                if pid != self.proc.pid:
                    alive.append(pid)
        for pid in sorted(set(alive)):
            try:
                os.kill(pid, 9)
            except OSError:
                pass
            found.append(f'second game alive after exit: pid {pid}')
        temp = self.folder / 'tmp'
        if temp.is_dir():
            left = [p.name for p in temp.iterdir()]
            if left:
                found.append(f'temporary folders left: {left}')
                for p in temp.iterdir():
                    shutil.rmtree(p, ignore_errors=True)
        return found

    def check_settings(self):
        faults = []
        if self.settings_path is None:
            return faults
        if self.settings_path.exists():
            try:
                doc = json.loads(self.settings_path.read_text())
            except Exception as error:
                return [f'settings.json is not JSON: {error}']
            if not isinstance(doc, dict) or not str(doc.get('schema', '')).startswith('gt.settings.'):
                faults.append(f'settings.json has no gt.settings schema: {str(doc)[:120]}')
            for key in ('renderer', 'screen_mode'):
                if key not in doc:
                    faults.append(f'settings.json lost {key}')
        elif self.settings_before:
            faults.append('settings.json disappeared')
        for extra in (self.settings_path.with_suffix('.new'), self.settings_path.with_suffix('.bad')):
            if extra.exists() and extra.name.endswith('.new'):
                faults.append(f'{extra.name} left beside settings.json')
        return faults

    def check_save(self, plan_save_dir):
        faults = []
        data = Path(plan_save_dir) / 'PSP/SAVEDATA/UCES01245-GAMEDAT'
        game_dat = data / 'GAME.DAT'
        if not game_dat.is_file() or game_dat.stat().st_size == 0:
            faults.append(f'save missing or empty: {game_dat}')
        if not (data / 'PARAM.SFO').is_file():
            faults.append('save PARAM.SFO missing')
        return faults

    def reload_check(self, options, mods, config, plan_save_dir):
        """Starts the game again on the save it left and sees the main menu."""
        folder = self.folder.parent / (self.folder.name + '-reload')
        try:
            other = Session(folder, options, mods, config, save_from=Path(plan_save_dir), record=False)
        except Exception as error:
            return [f'save did not start again: {error}']
        try:
            other.cmd('render off')
            boot_to_menu(other)
            # the library wakes on R: the main menu's id then shows in the log (also without mods)
            other.cmd('pad r')
            other.run(100_000)
            other.cmd('pad')
            other.run(1_500_000)
            other.cmd('pad l')
            other.run(100_000)
            other.cmd('pad')
            other.run(1_500_000)
            other.watcher.poll(other.game_us)
            menus = [m for _, m in other.watcher.menus]
            if 'GTTopRoot' not in menus:
                return [f'the save did not load: the main menu was not reached (menus {menus[-4:]}, '
                        f'log {other.watcher.recent[-4:]})']
            if other.watcher.crash or other.watcher.errors:
                return [f'the save did not load cleanly: {other.watcher.crash or other.watcher.errors[0]["line"]}']
            return []
        except (Hang, Stopped, Failed) as error:
            return [f'the save did not load again: {error}']
        finally:
            try:
                other.kill()
            except Exception:
                pass

    def write_inputs(self, path, fault='', cause='', expect=''):
        path = Path(path)
        path.parent.mkdir(parents=True, exist_ok=True)
        lines = ['# monkey input list', f'# config: {self.config}', f'# fault: {fault}', f'# expect: {expect}',
                 f'# cause: {cause}']
        lines += [f'{t} {cmd}' for t, cmd in self.actions]
        path.write_text('\n'.join(lines) + '\n')


def boot_to_menu(session):
    """Title and opening movie to the main menu, as run.py's drive() and shot.py do it."""
    session.advance_to(25_237_000)
    if session.watcher.menus:
        # the library is awake (mods): its logs name the movie and the menu; press start until there
        while session.game_us < 90_000_000 and session.watcher.last_menu() not in ('MovieRoot', 'GTTopRoot'):
            session.run(200_000)
        next_press = session.game_us
        while session.game_us < 90_000_000 and session.watcher.last_menu() != 'GTTopRoot':
            if session.game_us >= next_press:
                session.cmd('pad start')
                session.run(80_000)
                session.cmd('pad')
                next_press = session.game_us + 2_500_000
            session.run(200_000)
    else:
        # no mods: nothing of the library is there before R; the timings of shot.py
        session.cmd('pad start')
        session.run(100_000)
        session.cmd('pad')
        session.run(22_000_000)


class Driver:
    def __init__(self, session, seed):
        self.s = session
        self.rng = random.Random(seed)
        self.page = None
        self.last_turn_us = 0
        self.overlay = None
        self.state = 'boot'
        self.opt_tab = 'display'
        self.paused = False
        self.counts = {}

    # -- primitives ---------------------------------------------------------
    def advance(self, seconds):
        self.s.run(int(seconds * 1_000_000))

    def tap(self, button, wait=0.35, hold=0.07):
        self.s.cmd('pad ' + button)
        self.advance(hold)
        self.s.cmd('pad')
        self.advance(wait)

    def pad_chunk(self, spec, hold=0.5):
        self.s.cmd('pad ' + spec)
        self.advance(hold)
        self.s.cmd('pad')
        self.advance(0.05)

    def mouse_click(self, x, y, wait=0.6, button='left', hold=0.08):
        if button:
            self.s.cmd(f'mouse {int(x)} {int(y)} {button}')
            self.advance(hold)
            self.s.cmd(f'mouse {int(x)} {int(y)}')
        else:
            self.s.cmd(f'mouse {int(x)} {int(y)}')
        self.advance(wait)

    def mouse_wheel(self, steps, x=240, y=136):
        self.s.cmd(f'mouse {int(x)} {int(y)} wheel={int(steps)}')
        self.advance(0.15 + 0.05 * abs(steps))

    def key(self, name):
        if self.s.cmd('key ' + name):
            self.counts['key'] = self.counts.get('key', 0) + 1
        self.advance(0.05)

    def write(self, text):
        if self.s.cmd('write ' + text):
            self.counts['write'] = self.counts.get('write', 0) + 1
        self.advance(0.05)

    def note(self, what):
        self.counts[what] = self.counts.get(what, 0) + 1

    # -- navigating ---------------------------------------------------------
    def _close_overlay(self):
        if self.overlay == 'options':
            self.tap('circle', 0.25)
            self.tap('cross', 0.8)
            self.tap('cross', 0.6)
        elif self.overlay in ('page', 'mods', 'dealer'):
            self.tap('circle', 0.35)
            self.tap('circle', 0.35)
        else:
            self.tap('circle', 0.3)
            self.tap('cross', 0.5)
        self.overlay = None

    def _leave_track(self):
        if not self.paused:
            self.tap('start', 0.7)
            self.advance(0.2)
        self.paused = False
        for _ in range(5):
            self.tap('left', 0.07)
        for _ in range(3):
            self.tap('right', 0.07)
        self.tap('cross', 1.0)    # Exit: the replay starts, or the race page comes
        self.advance(1.2)
        if self.s.watcher.last_menu() == 'OnboardMeterRoot':
            self.tap('cross', 1.2)    # skip the replay → QuickArcadeRoot
            self.advance(1.0)
        # never press cross again here: on QuickArcadeRoot it would start a race again

    def ensure_main(self, budget=25.0):
        start = self.s.game_us
        stuck_key = None
        stuck = 0
        for _ in range(48):
            if self.s.game_us - start > budget * 1_000_000:
                break
            ev = self.s.watcher.last_menu()
            n_tiles = self.s.watcher.tiles_count()
            signature = (ev, n_tiles, len(self.s.watcher.menus))
            if signature == stuck_key:
                stuck += 1
            else:
                stuck_key, stuck = signature, 0
            if stuck >= 2:
                # A movie, a replay under a page, or a dialog: try every way back.
                self.tap(self.rng.choice(['circle', 'cross', 'start', 'circle', 'cross']),
                         self.rng.uniform(0.4, 0.8))
                self.advance(0.4)
                if stuck >= 6:
                    self.tap('start', 0.5)
                    self.tap('cross', 0.5)
                    self.tap('circle', 0.5)
                    self.advance(0.5)
                continue
            if ev == 'OnboardMeterRoot':
                self._leave_track()
                continue
            if ev == 'QuickArcadeRoot':
                # the race page's bottom bar: the flag starts, the last icon (red man) leaves
                self.advance(0.8)
                for _ in range(5):
                    self.tap('left', 0.07)
                for _ in range(4):
                    self.tap('right', 0.08)
                self.tap('cross', 1.0)
                # the way back from the race page takes a long loading screen (about 15 s of game time)
                deadline = self.s.game_us + 35_000_000
                while self.s.game_us < deadline and self.s.watcher.last_menu() != 'TopRoot':
                    self.advance(0.7)
                continue
            if ev in ('TopRoot', 'DealerRoot', 'BranchRoot', 'StatusRoot', 'LicenseMapRoot',
                      'LicenseCategoryRoot', 'SelectRoomRoot', 'ReplayRoot', 'TrophyRoot', 'OnlineRoot'):
                self.tap('circle', 0.9)
                continue
            if ev in ('MovieRoot', 'BootRoot'):
                self.tap('start', 0.8)
                self.tap('cross', 0.8)
                continue
            if self.overlay:
                self._close_overlay()
                continue
            # Test for the main menu: turning the page logs `tiles page`.
            n0 = self.s.watcher.tiles_count()
            self.tap('r', 1.0)
            self.advance(1.1)
            if self.s.watcher.tiles_count() > n0:
                self.page = self.s.watcher.tiles_page()
                self.last_turn_us = self.s.game_us
                return True
            self.tap('circle', 0.35)
            self.tap('cross', 0.6)
            self.tap('cross', 0.6)
        return False

    def goto_page(self, number):
        for _ in range(5):
            if self.page == number:
                return True
            n0 = self.s.watcher.tiles_count()
            self.tap('r', 1.0)
            self.advance(1.1)
            if self.s.watcher.tiles_count() > n0:
                self.page = self.s.watcher.tiles_page()
                self.last_turn_us = self.s.game_us
            else:
                return False
        return self.page == number

    def _click_ready(self):
        # The page move takes 0.6 s and a click in its first moment only focuses a tile.
        elapsed = self.s.game_us - self.last_turn_us
        if elapsed < 2_000_000:
            self.advance((2_000_000 - elapsed) / 1_000_000)
        self.advance(self.rng.uniform(0.0, 0.4))

    def open_tile(self, kind):
        coords = {'music': (89, 90), 'photo': (190, 90), 'benchmark': (292, 90), 'mods': (383, 90)}
        if not self.ensure_main() or not self.goto_page(1):
            return False
        self._click_ready()
        x, y = coords[kind]
        self.mouse_click(x, y, wait=1.5)
        self.note('open_' + kind)
        self.overlay = 'page'
        self.advance(0.4)
        return True

    # -- pages --------------------------------------------------------------
    def random_page_action(self):
        r = self.rng.random()
        if r < 0.42:
            button = self.rng.choices(['left', 'right', 'up', 'down', 'cross', 'circle', 'start'],
                                      weights=[18, 18, 14, 14, 24, 10, 2])[0]
            self.tap(button, wait=self.rng.uniform(0.15, 0.7))
        elif r < 0.74:
            x = self.rng.randint(55, 425)
            y = self.rng.randint(45, 245)
            if self.rng.random() < 0.25:
                self.mouse_wheel(self.rng.choice([-3, -2, -1, 1, 2, 3]), x, y)
            else:
                self.mouse_click(x, y, wait=self.rng.uniform(0.3, 0.9),
                                 button=self.rng.choice(['left', 'left', 'left', 'right']))
            self.advance(self.rng.uniform(0.1, 0.5))
        elif r < 0.88:
            self.key(self.rng.choice(['W', 'A', 'S', 'D', 'Space', 'Return', 'Escape', 'PadCross',
                                      'PadCircle', 'Up', 'Down', 'Left', 'Right']))
            self.advance(0.1)
        else:
            self.write(self.rng.choice(['hello', 'test', '123', 'gt', 'abc', 'x']))
            self.advance(0.1)

    def intent_music(self, seconds):
        if not self.open_tile('music'):
            return False
        end = self.s.game_us + seconds * 1_000_000
        while self.s.game_us < end:
            self.random_page_action()
            if self.s.watcher.race_starts and self.s.watcher.race_starts[-1] > end - int(seconds * 1_000_000):
                break
        self.tap('circle', 0.5)
        return True

    def intent_photo(self, seconds):
        if not self.open_tile('photo'):
            return False
        start = self.s.game_us
        end = start + seconds * 1_000_000
        while self.s.game_us < end:
            self.random_page_action()
            if self.s.watcher.race_starts and self.s.watcher.race_starts[-1] > start:
                break
        self.tap('circle', 0.5)
        self.tap('circle', 0.5)
        return True

    def intent_benchmark(self, seconds):
        if not self.open_tile('benchmark'):
            return False
        end = self.s.game_us + seconds * 1_000_000
        while self.s.game_us < end:
            self.random_page_action()
        self.tap('circle', 0.5)
        self.tap('circle', 0.5)
        return True

    def intent_mods(self, seconds):
        if not self.open_tile('mods'):
            return False
        start = self.s.game_us
        end = start + seconds * 1_000_000
        while self.s.game_us < end:
            # walk the list, open a mod, move its switch, maybe the restart button
            for _ in range(self.rng.randint(2, 5)):
                self.tap(self.rng.choices(['down', 'up', 'left', 'right', 'cross', 'circle'],
                                          weights=[25, 15, 12, 12, 26, 10])[0], wait=self.rng.uniform(0.15, 0.5))
            self.mouse_click(self.rng.randint(70, 400), self.rng.randint(70, 230), wait=0.5)
            if self.rng.random() < 0.25:
                self.key(self.rng.choice(['Escape', 'W', 'PadCross']))
            if self.s.game_us > end:
                break
        self.tap('circle', 0.4)
        self.tap('circle', 0.4)
        return True

    def options_open_from_main(self):
        if not self.ensure_main() or not self.goto_page(0):
            return False
        self._click_ready()
        self.mouse_click(270, 160, wait=1.3)
        self.overlay = 'options'
        self.opt_tab = 'display'
        self.advance(0.4)
        return True

    def options_actions(self, seconds, end_with='cancel', force_change=False):
        end = self.s.game_us + seconds * 1_000_000
        while self.s.game_us < end:
            r = self.rng.random()
            if r < 0.16:
                x = self.rng.choice([407, 407, 302, 302, 250, 200])
                self.mouse_click(x, 22, wait=0.35)
                self.opt_tab = 'display' if x == 407 else ('controls' if x == 302 else 'other')
                self.advance(0.25)
                if self.opt_tab == 'controls' and self.rng.random() < 0.6:
                    # a row with a binding: start a capture, then answer it with a key or Escape
                    self.mouse_click(self.rng.randint(70, 300), self.rng.randint(70, 200), wait=0.25)
                    self.key(self.rng.choice(['W', 'E', 'R', 'T', 'Q', 'Space', 'Escape', 'Escape']))
                    self.advance(0.25)
            elif r < 0.55:
                # PC settings have their switches and lists on the right; on Controls stay left of the
                # mouse row so the monkey does not switch its own mouse off every run.
                max_x = 300 if self.opt_tab == 'controls' else 430
                x = self.rng.randint(60, max_x)
                y = self.rng.randint(35, 235)
                if self.rng.random() < 0.2:
                    self.mouse_wheel(self.rng.choice([-3, -2, -1, 1, 2, 3]), x, y)
                else:
                    self.mouse_click(x, y, wait=self.rng.uniform(0.25, 0.7))
            elif r < 0.82:
                self.tap(self.rng.choice(['up', 'down', 'left', 'right', 'cross', 'circle']),
                         wait=self.rng.uniform(0.15, 0.5))
            else:
                if self.rng.random() < 0.4:
                    self.key(self.rng.choice(['W', 'A', 'S', 'D', 'Escape', 'Return']))
                else:
                    self.write(self.rng.choice(['abc', '123', 'gt']))
                self.advance(0.1)
        if force_change:
            # Display tab → Look → Resolution → another entry, as mouse.py does
            self.mouse_click(407, 22, wait=0.4)
            self.mouse_click(100, 130, wait=0.5)
            self.mouse_click(100, 186, wait=0.5)
            self.opt_tab = 'display'
        if end_with == 'ok':
            self.mouse_click(218, 250, wait=0.5)   # OK
            self.mouse_click(218, 220, wait=1.8)   # Yes, on the save question
            self.tap('cross', 0.8)
            self.overlay = None
        elif end_with == 'cancel':
            self.tap('circle', 0.25)               # focus Cancel
            self.tap('cross', 0.7)
            self.mouse_click(218, 220, wait=0.8)   # if a question is there
            self.tap('cross', 0.6)
            self.overlay = None

    def intent_options(self, seconds):
        if not self.options_open_from_main():
            return False
        mode = 'ok' if self.rng.random() < 0.35 else 'cancel'
        self.options_actions(max(1.0, seconds - 2.0), end_with=mode)
        self.note('options_' + mode)
        return True

    def intent_save(self, seconds):
        if not self.options_open_from_main():
            return False
        self.options_actions(seconds, end_with='ok', force_change=True)
        self.note('save')
        return True

    def intent_pages(self, seconds):
        if not self.ensure_main():
            return False
        end = self.s.game_us + seconds * 1_000_000
        while self.s.game_us < end:
            r = self.rng.random()
            if r < 0.5:
                self.ensure_main()
                self._click_ready()
            elif r < 0.65:
                self.mouse_click(self.rng.choice([458, 22]), 134, wait=0.9)
                self.advance(1.2)
                self.page = self.s.watcher.tiles_page()
                self.last_turn_us = self.s.game_us
            elif r < 0.78:
                self.mouse_wheel(self.rng.choice([1, -1]), 240, 220)
                self.advance(0.9)
                self.page = self.s.watcher.tiles_page()
                self.last_turn_us = self.s.game_us
            elif r < 0.9 and self.page == 1:
                # a mod's tile on the bottom row of the first further page
                self._click_ready()
                self.mouse_click(self.rng.choice([89, 190, 292, 383]), 170, wait=1.3)
                self.overlay = 'page'
                self.advance(0.8)
                self.tap('circle', 0.4)
                self.overlay = None
            else:
                self.tap(self.rng.choice(['left', 'right', 'up', 'down', 'cross', 'circle']),
                         wait=self.rng.uniform(0.2, 0.6))
        return True

    def _random_drive(self):
        lx = self.rng.choice([0, 40, 90, 128, 128, 160, 200, 255])
        accel = self.rng.choice([0, 0, 80, 160, 255, 255])
        brake = self.rng.choice([0, 0, 0, 80, 160])
        return f'lx={lx} ly=128 accel={accel} brake={brake}'

    def intent_race(self, seconds):
        if not self.ensure_main() or not self.goto_page(0):
            return False
        self._click_ready()
        self.mouse_click(100, 100, wait=1.4)       # Single Player
        self.advance(0.8)
        if self.s.watcher.last_menu() != 'TopRoot':
            self.mouse_click(100, 100, wait=1.3)
            self.advance(0.5)
        if self.s.watcher.last_menu() != 'TopRoot':
            return False
        self.note('race_top')
        self.advance(4.5)
        self.tap('cross', 1.5)                     # race_start → QuickArcadeRoot
        self.advance(2.5)
        for _ in range(15):
            if self.s.watcher.last_menu() == 'QuickArcadeRoot':
                break
            self.advance(0.8)
        self.tap('cross', 1.2)                     # the race page: onto the track
        deadline = self.s.game_us + 25_000_000
        while self.s.game_us < deadline and self.s.watcher.last_menu() != 'OnboardMeterRoot':
            self.advance(0.7)
        if self.s.watcher.last_menu() != 'OnboardMeterRoot':
            return False
        self.note('race_on_track')
        end = self.s.game_us + max(2.0, seconds * 0.45) * 1_000_000
        while self.s.game_us < end:
            self.s.cmd('pad ' + self._random_drive())
            self.advance(self.rng.uniform(0.3, 1.0))
            self.s.cmd('pad')
            self.advance(0.05)
            if self.rng.random() < 0.1:
                self.tap('start', 0.5)
                self.tap('start', 0.4)
        # pause menu: arrows, then Options over the paused race, then back and out
        self.tap('start', 0.8)
        self.paused = True
        self.note('race_pause')
        for _ in range(self.rng.randint(2, 5)):
            self.tap(self.rng.choice(['left', 'right', 'left', 'right']), wait=self.rng.uniform(0.12, 0.35))
        if self.rng.random() < 0.6:
            for _ in range(5):
                self.tap('left', 0.07)
            for _ in range(2):
                self.tap('right', 0.08)
            self.tap('cross', 0.9)                 # Options over the race
            self.overlay = 'options'
            self.opt_tab = 'display'
            self.advance(0.5)
            self.options_actions(self.rng.uniform(1.5, 3.0),
                                 end_with='ok' if self.rng.random() < 0.4 else 'cancel')
            self.overlay = None
            self.tap('left', 0.2)
        self._leave_track()
        return True

    def intent_dealer(self, seconds):
        if not self.ensure_main() or not self.goto_page(0):
            return False
        self._click_ready()
        self.mouse_click(290, 100, wait=1.5)       # Car Dealerships
        self.advance(0.5)
        if self.s.watcher.last_menu() != 'DealerRoot':
            self.mouse_click(290, 100, wait=1.3)
            self.advance(0.5)
        if self.s.watcher.last_menu() != 'DealerRoot':
            return False
        self.note('dealer')
        end = self.s.game_us + seconds * 1_000_000
        while self.s.game_us < end:
            for _ in range(self.rng.randint(0, 4)):
                self.tap(self.rng.choice(['left', 'right', 'up', 'down']), wait=0.15)
            self.tap('cross', 1.3)                 # a car → BuyCarRoot
            self.tap('cross', 1.2)                 # OK
            self.tap('cross', 1.2)                 # Yes on the question, if there is one
            self.advance(1.2)
            self.tap('circle', 0.5)
            self.tap('circle', 0.5)
        for _ in range(3):
            self.tap('circle', 0.8)
        return True

    # -- boot and the main loop --------------------------------------------
    def boot(self):
        self.s.cmd('render off')
        boot_to_menu(self.s)
        # wake the library and the further page (R; without mods this is what loads them)
        self.tap('r', 1.2)
        self.advance(1.0)
        self.page = self.s.watcher.tiles_page()
        if self.page is None:
            self.page = 1
        self.last_turn_us = self.s.game_us
        self.state = 'main'

    INTENTS = [('music', 16), ('photo', 13), ('benchmark', 11), ('mods', 15), ('options', 12),
               ('race', 14), ('dealer', 6), ('save', 4), ('pages', 6)]

    def play(self, seconds):
        self.boot()
        play_start = self.s.game_us
        while self.s.game_us - play_start < seconds * 1_000_000:
            name = self.rng.choices([n for n, _ in self.INTENTS], weights=[w for _, w in self.INTENTS])[0]
            self.note('intent_' + name)
            budget = self.rng.uniform(3.0, 8.0)
            if name == 'race':
                budget = self.rng.uniform(5.0, 9.0)
            try:
                getattr(self, 'intent_' + name)(budget)
            except (Hang, Stopped):
                raise
            self.overlay = None
            if self.s.game_us - play_start >= seconds * 1_000_000:
                break
            self.ensure_main()


def mods_for(config, out):
    if config == 'none':
        return []
    if config == 'samples':
        return [(next(l.split('"')[1] for l in (ROOT / 'mods/samples' / name / 'mod.toml').read_text().splitlines()
                       if l.startswith('id')), ROOT / 'mods/samples' / name) for name in SAMPLE_MODS]
    if config == 'faulty':
        faulty = Path(out) / 'mods' / 't-broken'
        if not (faulty / 'scripts/main.ts').is_file():
            (faulty / 'scripts').mkdir(parents=True, exist_ok=True)
            (faulty / 'scripts/main.ts').write_text(FAULTY_MAIN)
            (faulty / 'mod.toml').write_text(FAULTY_TOML)
        return [('t-broken', faulty)]
    raise Failed(f'unknown config {config}')


def config_for(seed, choice):
    return choice if choice != 'cycle' else CONFIGS[(seed - 1) % len(CONFIGS)]


def run_seed(seed, config_choice, options, memory_seconds=0, memory_csv=None):
    config = config_for(seed, config_choice)
    out = Path(options.out)
    name = f'run-{seed}'
    folder = out / name
    result = {'seed': seed, 'config': config, 'seconds': options.seconds, 'faults': [], 'expected': [],
              'ok': False, 'seed_printed': seed}
    print(f'seed {seed} config {config}', flush=True)
    mods = mods_for(config, out)
    session = None
    try:
        session = Session(folder, options, mods, config, memory_csv=memory_csv)
        session.cmd('render off')
        driver = Driver(session, seed)
        play_seconds = memory_seconds if memory_seconds else options.seconds
        stopped_clean = ''
        try:
            driver.play(play_seconds)
            session.watcher.poll(session.game_us)
            stopped_clean = session.quit()
        except Hang as error:
            result['faults'].append({'kind': 'hang', 'detail': str(error), 't': session.game_us})
        except Stopped as stop:
            if stop.reason == 'start again':
                stopped_clean = 'start again'
            elif stop.reason == 'control: quit':
                stopped_clean = 'quit'
            else:
                result['faults'].append({
                    'kind': 'crash' if (stop.code < 0 or stop.code >= 128 or session.watcher.crash) else 'exit',
                    'detail': f'exit {stop.code}, stop_reason {stop.reason!r}, crash {session.watcher.crash!r}',
                    't': session.game_us})
        if stopped_clean == 'quit timed out':
            result['faults'].append({'kind': 'hang', 'detail': 'quit timed out', 't': session.game_us})
        session.kill()          # a crash or a hang leaves the process; checks below want it gone
        session.drain()
        if session.watcher.stop_reason and session.watcher.stop_reason not in ('control: quit', 'start again') \
                and not result['faults']:
            result['faults'].append({'kind': 'exit', 'detail': f'unexpected stop_reason {session.watcher.stop_reason!r}',
                                     't': session.game_us})
        for err in session.watcher.errors:
            result['faults'].append({'kind': 'log', 'detail': err['line'], 't': err['t']})
        result['expected'] = session.watcher.expected
        result['stop'] = stopped_clean
        # watches after the game has ended
        for line in session.leftovers():
            result['faults'].append({'kind': 'leftover', 'detail': line, 't': session.game_us})
        for line in session.check_settings():
            result['faults'].append({'kind': 'settings', 'detail': line, 't': session.game_us})
        plan_save = Path(session.plan['save_dir'])
        for line in session.check_save(plan_save):
            result['faults'].append({'kind': 'save', 'detail': line, 't': session.game_us})
        # stats
        samples = session.samples
        if samples:
            rss = [s['rss_kb'] for s in samples]
            base = samples[0]['rss_kb']
            end = samples[-1]['rss_kb']
            result['memory_mb'] = round((end - base) / 1024.0, 1), round(max(rss) / 1024.0, 1)
            result['rss_start_mb'] = round(base / 1024.0, 1)
            result['rss_end_mb'] = round(end / 1024.0, 1)
            if end - base > options.memory_growth_mb * 1024:
                result['faults'].append({'kind': 'memory-growth',
                                         'detail': f'RSS grew {round((end - base)/1024.0,1)} MiB '
                                                   f'({round(base/1024.0,1)} → {round(end/1024.0,1)})',
                                         't': session.game_us})
            fds = [s['fds'] for s in samples]
            threads = [s['threads'] for s in samples]
            result['fds'] = (fds[0], fds[-1], max(fds))
            result['threads'] = (threads[0], threads[-1], max(threads))
            result['children_seen'] = max(s['children'] for s in samples)
            if fds[-1] - fds[0] >= 16:
                result['faults'].append({'kind': 'fd-growth', 'detail': f'open files grew {fds[0]} → {fds[-1]}'})
            if threads[-1] - threads[0] >= 4:
                result['faults'].append({'kind': 'thread-growth', 'detail': f'threads grew {threads[0]} → {threads[-1]}'})
        result['counts'] = driver.counts
        result['game_seconds'] = round(session.game_us / 1e6, 1)
        result['wall_seconds'] = round(time.monotonic() - session.wall_start, 1)
        result['menus'] = sorted(set(m for _, m in session.watcher.menus))
        result['tile_press'] = sorted(set(t for _, t in session.watcher.tile_press))
        result['race_starts'] = len(session.watcher.race_starts)
        reload_faults = session.reload_check(options, mods, config, plan_save)
        for line in reload_faults:
            result['faults'].append({'kind': 'save', 'detail': line, 't': session.game_us})
        result['ok'] = not result['faults']
        result['actions'] = len(session.actions)
        session.write_inputs(folder / 'inputs.txt',
                             fault=result['faults'][0]['kind'] if result['faults'] else '',
                             cause=result['faults'][0]['detail'] if result['faults'] else '')
    except Failed as error:
        result['faults'].append({'kind': 'start', 'detail': str(error), 't': 0})
    finally:
        if session is not None:
            session.kill()
    (folder / 'result.json').write_text(json.dumps(result, indent=1))
    status = 'ok' if result['ok'] else 'FAIL ' + '; '.join(f"{f['kind']}: {f['detail'][:110]}" for f in result['faults'])
    print(f'seed {seed} config {config}: {status} ({result.get("game_seconds", 0)} s game, '
          f'{result.get("actions", 0)} inputs)', flush=True)
    return result


# -- replay and minimisation -------------------------------------------------
def parse_input_list(path):
    config = 'none'
    entries = []
    for line in Path(path).read_text().splitlines():
        if line.startswith('#'):
            if 'config:' in line:
                config = line.split('config:', 1)[1].strip() or 'none'
            continue
        words = line.strip().split()
        if len(words) >= 2 and words[0].isdigit():
            entries.append((int(words[0]), ' '.join(words[1:])))
    return config, entries


def replay_fails(options, config, entries, kind, expect, tail=3.0):
    """Whether replaying the entries shows the same fault."""
    mods = mods_for(config, options.out)
    folder = Path(options.out) / 'replay'
    session = None
    try:
        session = Session(folder, options, mods, config, record=False)
        session.cmd('render off')
        for t, cmd in entries:
            session.advance_to(t)
            if not session.cmd(cmd, record=False):
                pass
            if seen_fault(session, kind, expect):
                return True
        session.run(int(tail * 1_000_000))
        time.sleep(0.1)
        session.watcher.poll(session.game_us)
        if session.proc.poll() is not None:
            return seen_fault(session, kind, expect)
        return False
    except Hang:
        return kind in ('hang', 'crash', 'any')
    except Stopped as stop:
        if kind in ('crash', 'any'):
            return stop.code < 0 or stop.code >= 128 or bool(session.watcher.crash) or kind == 'any'
        if kind == 'exit':
            return (stop.reason or '') == expect or stop.code != 0
        return False
    except Failed:
        return kind == 'any'
    finally:
        if session is not None:
            session.kill()


def seen_fault(session, kind, expect):
    w = session.watcher
    if kind in ('any', 'error'):
        if w.errors and (kind == 'any' or not expect or any(expect in e['line'] for e in w.errors)):
            return True
    if kind in ('any', 'crash') and (w.crash or session.proc.poll() not in (None, 0)):
        return True
    if kind in ('any', 'exit') and session.proc.poll() not in (None, 0):
        return True
    return False


def minimize(options, path, kind, expect, out_find):
    config, entries = parse_input_list(path)
    if not replay_fails(options, config, entries, kind, expect):
        raise Failed(f'the input list {path} does not show {kind} {expect}')
    print(f'minimising {len(entries)} inputs ({config}, {kind} {expect})', flush=True)
    current = entries
    n = 2
    while len(current) >= 1:
        chunk = max(1, (len(current) + n - 1) // n)
        reduced = False
        for i in range(0, len(current), chunk):
            candidate = current[:i] + current[i + chunk:]
            if not candidate:
                continue
            if replay_fails(options, config, candidate, kind, expect):
                current = candidate
                n = max(2, n - 1)
                reduced = True
                print(f'  {len(current)} inputs still show it', flush=True)
                break
        if not reduced:
            if n >= len(current):
                break
            n = min(len(current), n * 2)
    lines = ['# monkey find', f'# config: {config}', f'# fault: {kind}', f'# expect: {expect}',
             *[f'{t} {cmd}' for t, cmd in current]]
    Path(out_find).parent.mkdir(parents=True, exist_ok=True)
    Path(out_find).write_text('\n'.join(lines) + '\n')
    print(f'short list ({len(current)} inputs) → {out_find}', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--game', type=Path, required=True)
    parser.add_argument('--disc', type=Path, required=True)
    parser.add_argument('--save', type=Path, required=True)
    parser.add_argument('--builtin', type=Path)
    parser.add_argument('--launcher', type=Path)
    parser.add_argument('--gtmod', type=Path)
    parser.add_argument('--out', type=Path, default=ROOT / 'work/monkey')
    parser.add_argument('--seed', type=int)
    parser.add_argument('--seeds', default=None)
    parser.add_argument('--jobs', type=int, default=3)
    parser.add_argument('--seconds', type=float, default=300.0)
    parser.add_argument('--config', choices=['cycle'] + CONFIGS, default='cycle')
    parser.add_argument('--memory-seconds', type=float, default=0)
    parser.add_argument('--memory-csv', type=Path)
    parser.add_argument('--memory-growth-mb', type=float, default=64.0)
    parser.add_argument('--replay', type=Path)
    parser.add_argument('--minimize', type=Path)
    parser.add_argument('--out-find', type=Path)
    parser.add_argument('--expect', default='')
    options = parser.parse_args()
    for name in ('game', 'disc', 'save', 'builtin', 'launcher', 'gtmod', 'out', 'memory_csv'):
        value = getattr(options, name)
        if value:
            setattr(options, name, value.absolute())
    if not (options.save / 'PSP/SAVEDATA').is_dir():
        parser.error(f'{options.save} holds no PSP/SAVEDATA')
    if options.launcher is None:
        options.launcher = cargo_binary('launcher', 'gtlauncher')
    if options.gtmod is None:
        options.gtmod = cargo_binary('gtmod', 'gtmod')
    if options.builtin is None:
        options.builtin = options.out / 'builtin'
        options.builtin.mkdir(parents=True, exist_ok=True)
    if options.minimize:
        kind, _, expect = options.expect.partition(':')
        if not kind:
            parser.error('--minimize needs --expect crash|hang|error:SUBSTR|exit:REASON')
        if not options.out_find:
            parser.error('--minimize needs --out-find')
        minimize(options, options.minimize, kind, expect, options.out_find)
        return 0
    if options.replay:
        kind, _, expect = options.expect.partition(':')
        config, entries = parse_input_list(options.replay)
        ok = replay_fails(options, config, entries, kind or 'any', expect, tail=options.seconds if not kind else 3.0)
        print('reproduced' if ok else 'not reproduced', flush=True)
        return 0 if ok else 1
    if options.memory_seconds:
        if options.seed is None:
            parser.error('--memory-seconds needs --seed')
        result = run_seed(options.seed, options.config, options, memory_seconds=options.memory_seconds,
                          memory_csv=options.memory_csv)
        return 0 if result['ok'] else 1
    if options.seed is not None:
        result = run_seed(options.seed, options.config, options)
        return 0 if result['ok'] else 1
    if not options.seeds:
        parser.error('give --seed N, --seeds A-B[,C...], --replay, --minimize or --memory-seconds')
    seeds = []
    for part in options.seeds.split(','):
        if '-' in part:
            a, b = part.split('-', 1)
            seeds.extend(range(int(a), int(b) + 1))
        else:
            seeds.append(int(part))
    from concurrent.futures import ThreadPoolExecutor
    results = []
    with ThreadPoolExecutor(options.jobs) as pool:
        futures = [pool.submit(run_seed, seed, options.config, options) for seed in seeds]
        for future in futures:
            try:
                results.append(future.result())
            except Exception as error:
                print(f'seed failed to run: {error}', flush=True)
    (options.out / 'summary.json').write_text(json.dumps(sorted(results, key=lambda r: r['seed']), indent=1))
    lines = ['seed\tconfig\tok\tseconds\tinputs\tfaults']
    for r in sorted(results, key=lambda r: r['seed']):
        faults = '; '.join(f"{f['kind']}:{f['detail'][:80]}" for f in r['faults'])
        lines.append(f"{r['seed']}\t{r['config']}\t{'ok' if r['ok'] else 'FAIL'}\t{r.get('game_seconds', 0)}\t"
                     f"{r.get('actions', 0)}\t{faults}")
    (options.out / 'summary.tsv').write_text('\n'.join(lines) + '\n')
    print('\n'.join(lines), flush=True)
    failed = sum(1 for r in results if not r['ok'])
    print(f'{len(results)} seeds run, {failed} with faults', flush=True)
    return 0 if not failed else 1


if __name__ == '__main__':
    try:
        sys.exit(main())
    except Failed as error:
        sys.exit(f'FAIL: {error}')
