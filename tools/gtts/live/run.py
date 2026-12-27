#!/usr/bin/env python3
"""Live tests of the mod functions, in the real game. They need your own disc, so CI does not run them.

  python3 tools/gtts/live/run.py --game PROGRAM --disc DISC.iso --save SAVES [--code gt_game.bin]
                                 [--launcher gtlauncher] [--jobs 4] [--out work/live-mods] [TEST...]
  python3 tools/gtts/live/run.py --check

Every name in api/gtts-provided.inc needs a test in tests/<module>.<function>/ (main.ts, a mod, and
expected.txt); a missing one fails the run, and --check looks at nothing else (no disc needed).

For each test the game starts with a copy of the save and two mods installed by gtlauncher: the test
mod, and observer/, which reads the game's own status. The run goes to the main menu, to Single
Player, back to the main menu; the tests of gtts:gameplay also open a race page and leave it, the
race the mod launched or the one of Single Player, and those of tiles turn the main menu's page and press the
first tile. A folder pictures/ in a test goes into its mod. It compares the log's `[gtts]` lines (without the `event` ones) with
expected.txt, line by line. There, {name} stands for a value: the first use takes it from the log,
later ones must match it, and {name+5} is that number plus 5. A line ending in ` ...` may go on;
one ending in ` *` stands for any number of that line, none included.

--game is a built gt_native, with build/EBOOT.dec.BIN in a folder above it (and --code when the game
is not linked in). --save is a folder holding PSP/SAVEDATA of a career.
gtlauncher is built from rust/launcher when the checkout has it; otherwise build it from GT Beyond
(cargo build -p launcher --bin gtlauncher) and pass --launcher. Building gtlauncher needs
`npm ci --prefix rust/launcher/ui`, gtmod `npm ci --prefix tools/adhoc`."""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'tools/recomp'))
from ctl import Ctl  # noqa: E402

PROVIDED = ROOT / 'api/gtts-provided.inc'
MENU = 'event menu_open GTTopRoot'
PLACEHOLDER = re.compile(r'\{(\w+)(?:\+(\d+))?\}')


class Failed(Exception):
    pass


def provided():
    return re.findall(r'^"(gtts:[^":]+)::(\w+)",', PROVIDED.read_text(), re.M)


def test_name(module, function):
    return f'{module[len("gtts:"):].replace("/", "-")}.{function}'


def missing_tests():
    out = []
    for module, function in provided():
        folder = HERE / 'tests' / test_name(module, function)
        source = folder / 'main.ts'
        imported = source.is_file() and re.search(
            rf'^import \{{[^}}]*\b{function}\b[^}}]*\}} from "{module}";', source.read_text(), re.M)
        if not (imported and re.search(rf'\b{function}\(', source.read_text()) and (folder / 'expected.txt').is_file()):
            out.append(f'no live test for {module}::{function} ({folder.relative_to(ROOT)}: a main.ts that imports '
                       f'and calls it, and expected.txt)')
    return out


def run(command, what):
    done = subprocess.run([str(c) for c in command], cwd=ROOT, capture_output=True, text=True)
    if done.returncode:
        raise Failed(f'{what}: {(done.stderr or done.stdout).strip()}')
    return done.stdout


def cargo_binary(package, binary):
    run(['cargo', 'build', '--quiet', '--manifest-path', ROOT / 'rust/Cargo.toml', '-p', package, '--bin', binary],
        f'cargo build {binary}')
    return Path(os.environ.get('CARGO_TARGET_DIR') or ROOT / 'rust/target') / 'debug' / binary


def package(folder, mod_id, source, unsafe):
    (folder / 'scripts').mkdir(parents=True)
    if (source.parent / 'pictures').is_dir():
        shutil.copytree(source.parent / 'pictures', folder / 'pictures')
    shutil.copy(source, folder / 'scripts/main.ts')
    (folder / 'mod.toml').write_text(
        f'id = "{mod_id}"\nname = "{mod_id}"\nversion = "0.1.0"\nauthor = "GT Beyond live tests"\n'
        f'game = "UCES01245@2.00"\napi = "^1"\n' + ('unsafe = true\n' if unsafe else ''))


def gtts_lines(log):
    return [line[len('[gtts] '):] for line in log.read_text(errors='replace').splitlines() if line.startswith('[gtts] ')]


class Game:
    def __init__(self, ctl, log):
        self.ctl, self.log = ctl, log

    def wait(self, line, count=1, seconds=60, press=None):
        """Runs game time until `line` has been logged `count` times, pressing `press` every 3 s."""
        for second in range(seconds):
            if gtts_lines(self.log).count(line) >= count:
                return
            if press and second % 3 == 2:
                self.tap(press)
            self.ctl.run(1_000_000)
        raise Failed(f'"{line}" did not come {count} time(s) in {seconds} s of game time')

    def tap(self, button):
        self.ctl.tap(button, 100_000, 100_000)


def leave_race_page(game, singles):
    """The race page is about to open: its exit button leads to Single Player, for the `singles`th time."""
    game.wait('event menu_open QuickArcadeRoot')
    game.ctl.run(5_000_000)
    for button in ('right', 'right', 'right', 'right', 'cross'):
        game.tap(button)
    game.wait('event menu_open TopRoot', singles)


def drive(game, picture, races, tiles):
    """Main menu, Single Player, its exit button, main menu again; with `races` a race page on the way,
    with `tiles` the main menu's next page and a press of its first tile at the end."""
    game.ctl.cmd('render off')
    game.wait('event menu_open MovieRoot', seconds=90)
    game.wait(MENU, press='start')
    game.ctl.run(3_000_000)
    if 'event race_start' in gtts_lines(game.log):  # the mod launched one
        leave_race_page(game, 1)
    else:
        for button in ('left', 'left', 'cross'):
            game.tap(button)
        game.wait('event menu_open TopRoot')
        if races:
            game.ctl.run(5_000_000)
            game.tap('cross')
            leave_race_page(game, 2)
    game.ctl.run(5_000_000)
    for button in ('circle', 'cross'):
        game.tap(button)
        game.ctl.run(3_000_000)
    game.wait(MENU, 2)
    if tiles:
        game.ctl.run(3_000_000)
        for button in ('r', 'cross'):
            game.tap(button)
            game.ctl.run(2_000_000)
    game.ctl.cmd('render on')
    game.ctl.run(3_000_000)
    game.ctl.cmd(f'shot {picture}')


def compare(expected, lines):
    values, at = {}, 0
    for want in expected:
        many = want.endswith(' *')  # none or several lines of this text
        if many:
            while at < len(lines) and lines[at] == want[:-2]:
                at += 1
            continue
        got = lines[at] if at < len(lines) else None
        if got is None or not matches(want, got, values):
            known = ', '.join(f'{k}={v}' for k, v in values.items())
            raise Failed(f'line {at + 1}: expected {want!r}, the game logged {got!r} ({known})')
        at += 1
    if at < len(lines):
        raise Failed(f'line {at + 1}: the game logged {lines[at]!r}, expected nothing more')


def matches(want, got, values):
    """Whether `got` is the line `want`; the placeholders it binds are added to `values`."""
    rest = want.endswith(' ...')  # anything may follow
    parts = PLACEHOLDER.split(want[:-4] if rest else want)  # text, name, added, text, ...
    pattern = re.escape(parts[0]) + ''.join(r'(.+?)' + re.escape(text) for text in parts[3::3])
    match = re.fullmatch(pattern + ('(?: .*)?' if rest else ''), got)
    if not match:
        return False
    for name, added, value in zip(parts[1::3], parts[2::3], match.groups()):
        if added:
            if not value.lstrip('-').isdigit():
                return False
            base = values.setdefault(name, str(int(value) - int(added)))
            if not base.lstrip('-').isdigit() or int(value) != int(base) + int(added):
                return False
        elif values.setdefault(name, value) != value:
            return False
    return True


def test(name, options, tools):
    folder = options.out / name
    shutil.rmtree(folder, ignore_errors=True)
    for sub in ('data/game', 'state', 'mods', 'vanilla'):
        (folder / sub).mkdir(parents=True)
    (folder / 'data/disc').symlink_to(options.disc)

    mod_id = 'live-' + name.lower().replace('.', '-')
    package(folder / 'pkg/observer', 'live-observer', HERE / 'observer/main.ts', unsafe=True)
    # gtmod builds only what a safe player mod may say; the observer is exact form, compiled directly.
    run(['node', ROOT / 'tools/gtts/gtts.mjs', 'build', folder / 'pkg/observer/scripts/main.ts', '-o',
         folder / 'pkg/observer/build/adc/scripts/main.adc'], 'observer')
    package(folder / 'pkg/test', mod_id, HERE / 'tests' / name / 'main.ts', unsafe=False)
    run([tools['gtmod'], 'build', folder / 'pkg/test'], 'gtmod build')

    launcher = [tools['gtlauncher'], '--data-root', folder / 'data', '--state-dir', folder / 'state',
                '--mods-dir', folder / 'mods', '--standard-memstick', folder / 'vanilla', '--game-exe', options.game]

    def gtlauncher(*args):
        return run([*launcher, *args], f'gtlauncher {args[0]}')

    gtlauncher('--create-preset', 'live')
    # The observer first: mods load in the order they were enabled. The launcher's permission prompt
    # for an unsafe mod is answered in the run that installs it.
    gtlauncher('--profile', 'live', '--install-mod', folder / 'pkg/observer', '--grant', 'live-observer',
               '--enable-mod', 'live-observer')
    gtlauncher('--profile', 'live', '--install-mod', folder / 'pkg/test', '--enable-mod', mod_id)
    plan = json.loads(gtlauncher('--profile', 'live', '--print-launch-plan'))
    for stick in (Path(plan['save_dir']), folder / 'vanilla'):
        shutil.copytree(options.save, stick, dirs_exist_ok=True)

    log = folder / 'game.log'
    command = [a for a in plan['argv'] if a != '--window'] + ['--no-pace']
    if options.code:
        command += ['--code', str(options.code)]
    env = dict(os.environ, **plan['env'], SDL_AUDIODRIVER='dummy')
    with tempfile.TemporaryDirectory(prefix='gtlive') as short:  # a socket path has 107 bytes at most
        socket = Path(short) / 'sock'
        with open(log, 'w') as out:
            process = subprocess.Popen(command + ['--control', str(socket)], cwd=plan['cwd'], env=env,
                                       stdout=out, stderr=subprocess.STDOUT)
        try:
            for _ in range(600):
                if socket.exists() or process.poll() is not None:
                    break
                process_wait(process, 0.1)
            if not socket.exists():
                raise Failed('the game did not start')
            ctl = Ctl(str(socket))
            ctl.s.settimeout(600)
            drive(Game(ctl, log), folder / 'menu.png', name.startswith('gameplay.'), 'Tile' in name)
            ctl.quit()
            process.wait(60)
        except (RuntimeError, OSError, subprocess.TimeoutExpired) as error:
            raise Failed(str(error)) from error
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()

    for line in Path(plan['log']).read_text(errors='replace').splitlines():
        if ' skipped: it ' in line:
            raise Failed(line)
    expected = (HERE / 'tests' / name / 'expected.txt').read_text().splitlines()
    compare(expected, [line for line in gtts_lines(log) if not line.startswith('event ')])


def process_wait(process, seconds):
    try:
        process.wait(seconds)
    except subprocess.TimeoutExpired:
        pass


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--check', action='store_true', help='only: does every provided function have a test?')
    parser.add_argument('--game', type=Path)
    parser.add_argument('--disc', type=Path)
    parser.add_argument('--save', type=Path)
    parser.add_argument('--code', type=Path)
    parser.add_argument('--launcher', type=Path)
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--out', type=Path, default=ROOT / 'work/live-mods')
    parser.add_argument('tests', nargs='*', help='test folder names; all of them by default')
    options = parser.parse_args()

    missing = missing_tests()
    for line in missing:
        print('FAIL:', line)
    if options.check:
        print(f'live tests: {len(provided()) - len(missing)} of {len(provided())} provided functions have one')
        return bool(missing)
    if not (options.game and options.disc and options.save):
        parser.error('--game, --disc and --save are needed (or --check)')
    for name in ('game', 'disc', 'save', 'code', 'launcher', 'out'):
        value = getattr(options, name)
        if value:
            setattr(options, name, value.absolute())
    if not (options.save / 'PSP/SAVEDATA').is_dir():
        parser.error(f'{options.save} holds no PSP/SAVEDATA')

    names = options.tests or sorted(p.name for p in (HERE / 'tests').iterdir() if (p / 'main.ts').is_file())
    if options.launcher:
        launcher = options.launcher
    elif (ROOT / 'rust/launcher').is_dir():
        launcher = cargo_binary('launcher', 'gtlauncher')
    else:
        parser.error('this checkout has no rust/launcher: pass --launcher')
    tools = {'gtlauncher': launcher, 'gtmod': cargo_binary('gtmod', 'gtmod')}

    def one(name):
        try:
            test(name, options, tools)
        except Failed as error:
            print(f'FAIL: {name}: {error}\n      log: {options.out / name / "game.log"}', flush=True)
            return 1
        print(f'ok   {name}', flush=True)
        return 0

    with ThreadPoolExecutor(options.jobs) as pool:
        failed = sum(pool.map(one, names))
    print(f'live tests: {len(names)} run, {failed} failed, {len(missing)} provided functions without one')
    return bool(failed or missing)


if __name__ == '__main__':
    try:
        sys.exit(main())
    except Failed as error:
        sys.exit(f'FAIL: {error}')
