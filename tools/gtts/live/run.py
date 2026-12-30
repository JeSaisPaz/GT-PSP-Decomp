#!/usr/bin/env python3
"""Live tests of the mod functions, in the real game. They need your own disc, so CI does not run them.

  python3 tools/gtts/live/run.py --game PROGRAM --disc DISC.iso --save SAVES [--code gt_game.bin]
                                 [--launcher gtlauncher] [--jobs 4] [--out work/live-mods] [TEST...]
  python3 tools/gtts/live/run.py --check
  python3 tools/gtts/live/run.py --sync      (writes the files into the manual's blocks)
  python3 tools/gtts/live/run.py --game ... --lessons   (the launcher's lessons instead of the tests)

Every name in api/gtts-provided.inc needs a test in tests/<module>.<function>/ (main.ts, a mod, and
expected.txt); a missing one fails the run. --check (no disc needed) looks at that and at the manual,
docs/modding.md: every ts, json and toml block names its file (`<!-- file: path -->`) under
tools/gtts/live/manual/ or mods/samples/ and is that file, and every function stands in its module's part.
A test of your own goes into tests/<any name>/; it may have a `drive` file, as below.

--lessons runs every lesson of Learn GTTS (rust/launcher/ui/src/learn/lessons.ts) twice, its starter and its
solution, as the launcher does (the lesson's script alone): the solution has to pass and the starter must not.
Where a lesson asks for a finished race, finisher/ drives the car to its end.

The manual's examples in manual/<name>/ are tests too, named manual.<name>: a mod folder (main.ts, data.ts,
mod.toml, pictures/, texts/, sounds/, cars/), expected.txt, and optionally `drive`, words that say what is done:
settings (press Settings of the test's mod on the page Mods), race (open a race page and leave it), run (some seconds on the course), leave (then leave the race page),
track (a race and its replay; with replay a long one), lap (the mod launches a time trial on its own track: a lap driven with the pad along the
test's line.json, and the page's records as a picture; with off, the page again after a new start), cars (the mod launches four races, one from each main menu, drawn by the
graphics card's renderer), livery (the mod shows a car gtlauncher painted on its page and launches a race with it: the race, its replay and back), off (the game is started twice more with the save as it is: without the
mods named in `with`, and with them), engine (the mod launches a race from each main menu: in the first the car sounds as its
recordings say, half its engine speed in Hz on the gas and 0.65 of it off, in the second it does not; what the mod logs as
"rpm <n>" is the engine speed), tile (press the first tile of the mods), taps=a,b (buttons on the main menu),
tiletaps=a,b (after the tile),
cup (the mod opened a championship's page: its next round, and back), reload (the test connection: versions/<name>.ts
and .png of the test take the place of main.ts and pictures/ in the running game, and `picture` and `find` are asked in a menu and
a race), long (the mod's race is driven by the opponents, with its replay), press (cross again and again until the mod says "done"),
menus (by hand to the mod's track: a race, then a time trial).

For each test the game starts with a copy of the save and two mods installed by gtlauncher: the test
mod, and observer/, which reads the game's own status. The run goes to the main menu, to Single
Player, back to the main menu; the tests of gtts:gameplay and gtts:hud also open a race page and leave it (some start the race), the
race the mod launched or the one of Single Player; that of openChampionship starts a round on its page and leaves it; those of gtts:physics, gtts:camera and gtts:scene also
drive that race for 20 s and watch its replay; and those of tiles turn the main menu's page and press the
first tile. On a page or a question a test opens over the first main menu, `cross`, `down`, `cross`, `circle` are
pressed. A file `with` of a test names other tests whose mods it needs: they are on too, without their main.ts.
The folders pictures/, texts/, sounds/, cars/ and liveries/ of a test go into its mod. It compares the log's `[gtts]` lines (without the `event` ones) with
expected.txt, line by line; what the test mod said with log() stands there as `log ...`. There, {name} stands for a value: the first use takes it from the log,
later ones must match it, and {name+5} is that number plus 5. A line ending in ` ...` may go on;
one ending in ` *` stands for any number of that line, none included.

--game is a built gt_native, with build/EBOOT.dec.BIN in a folder above it (and --code when the game
is not linked in). --save is a folder holding PSP/SAVEDATA of a career.
gtlauncher is built from rust/launcher when the checkout has it; otherwise build it from GT Beyond
(cargo build -p launcher --bin gtlauncher) and pass --launcher. Building gtlauncher needs
`npm ci --prefix rust/launcher/ui`, gtmod `npm ci --prefix tools/adhoc`."""
import argparse
import array
import cmath
import functools
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import tomllib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'tools/recomp'))
from ctl import Ctl  # noqa: E402
from drive import drive as along_line  # noqa: E402
from made_track import made_track  # noqa: E402

PROVIDED = ROOT / 'api/gtts-provided.inc'
MANUAL = ROOT / 'docs/modding.md'
FENCE = re.compile(r'^(?:<!-- file: (\S+) -->\n)?```(ts|json|toml)\n(.*?)^```$', re.M | re.S)
MENU = 'event menu_open GTTopRoot'
PLACEHOLDER = re.compile(r'\{(\w+)(?:\+(\d+))?\}')


# The tests whose mod launches from the first main menu, and the seconds they stay on the track; 1: the page only.
LAUNCHED = {'gameplay.launchTimeTrial': 1, 'gameplay.launchDriftTrial': 1, 'gameplay.launchChallenge': 45, 'gameplay.endRace': 30,
            'gameplay.restartRace': 40, 'gameplay.pauseRace': 30}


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


def sync_manual():
    def block(match):
        path, language, body = match.groups()
        if not path or not (ROOT / path).is_file():
            return match[0]
        return f'<!-- file: {path} -->\n```{language}\n{(ROOT / path).read_text()}```'
    MANUAL.write_text(FENCE.sub(block, MANUAL.read_text()))


def manual_faults():
    """Where docs/modding.md and the example files differ, and functions its module's part does not name."""
    text = MANUAL.read_text()
    out, used = [], set()
    for match in FENCE.finditer(text):
        path, _, body = match.groups()
        line = text.count('\n', 0, match.start()) + 1
        if not path or not path.startswith(('tools/gtts/live/manual/', 'mods/samples/')):
            out.append(f'docs/modding.md:{line}: a code block without <!-- file: --> of an example')
        elif not (ROOT / path).is_file() or (ROOT / path).read_text() != body:
            out.append(f'docs/modding.md:{line}: the block differs from {path}')
        else:
            used.add((ROOT / path).resolve())
    for folder in sorted((HERE / 'manual').iterdir()):
        if not any(folder.resolve() in path.parents for path in used):
            out.append(f'{folder.relative_to(ROOT)}: not shown in docs/modding.md')
    parts = {}
    for part in re.split(r'^(?=## )', text, flags=re.M):
        for module in re.findall(r'gtts:[\w/-]+', part.split('\n', 1)[0]):
            parts[module] = parts.get(module, '') + part
    for module, function in provided():
        if not re.search(rf'\b{function}\(', parts.get(module, '')):
            out.append(f'docs/modding.md: {function}() is not in the part of {module}')
    return out


PART_LANGUAGES = ('en', 'fr', 'es', 'de', 'it', 'nl', 'pt', 'ru')


def part_text_faults():
    """For every part, each language file has English's keys and its {1}... placeholders, and no others."""
    out = []
    parts = ROOT / 'runtime/mod/parts'
    if not parts.is_dir():
        return out
    for part in sorted(p for p in parts.iterdir() if p.is_dir()):
        folder = part / 'texts'
        en_file = folder / 'en.json'
        if not en_file.is_file():
            out.append(f'{en_file.relative_to(ROOT)}: missing')
            continue
        try:
            en = json.loads(en_file.read_text(encoding='utf-8'))
        except (OSError, ValueError) as error:
            out.append(f'{en_file.relative_to(ROOT)}: cannot be read: {error}')
            continue
        if not isinstance(en, dict) or not all(isinstance(v, str) for v in en.values()):
            out.append(f'{en_file.relative_to(ROOT)}: must map keys to texts')
            continue
        for language in PART_LANGUAGES:
            path = folder / f'{language}.json'
            if not path.is_file():
                out.append(f'{path.relative_to(ROOT)}: missing')
                continue
            try:
                texts = json.loads(path.read_text(encoding='utf-8'))
            except (OSError, ValueError) as error:
                out.append(f'{path.relative_to(ROOT)}: cannot be read: {error}')
                continue
            if not isinstance(texts, dict) or not all(isinstance(v, str) for v in texts.values()):
                out.append(f'{path.relative_to(ROOT)}: must map keys to texts')
                continue
            for key in sorted(set(en) - set(texts)):
                out.append(f'{path.relative_to(ROOT)}: lacks "{key}" of en.json')
            for key in sorted(set(texts) - set(en)):
                out.append(f'{path.relative_to(ROOT)}: has "{key}", which en.json has not')
            for key in sorted(set(en) & set(texts)):
                wanted = set(re.findall(r'\{\d+\}', en[key]))
                for placeholder in sorted(wanted - set(re.findall(r'\{\d+\}', texts[key]))):
                    out.append(f'{path.relative_to(ROOT)}: "{key}" loses {placeholder} of en.json')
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


def package(folder, mod_id, source, unsafe, needed=False):
    """A mod folder at `folder` of the scripts and files in `source`; a mod.toml there is used as it is. `needed`: another
    mod needs it, and its own script is left out."""
    (folder / 'scripts').mkdir(parents=True)
    for assets in ('pictures', 'texts', 'sounds', 'cars', 'liveries', 'tracks'):
        if (source / assets).is_dir():
            shutil.copytree(source / assets, folder / assets)
    for script in source.glob('*.ts'):
        if needed and script.name == 'main.ts':
            continue
        shutil.copy(script, folder / 'scripts' / script.name)
    if (source / 'mod.toml').is_file():
        shutil.copy(source / 'mod.toml', folder / 'mod.toml')
        return
    (folder / 'mod.toml').write_text(
        f'id = "{mod_id}"\nname = "{mod_id}"\nversion = "0.1.0"\nauthor = "GT Beyond live tests"\n'
        f'game = "UCES01245@2.00"\napi = "^1"\n' + ('unsafe = true\n' if unsafe else '')
        + ('data_entry = "scripts/data.ts"\n' if (source / 'data.ts').is_file() else ''))


# The parts of the game written as mods are, each with one tile (tools/gtts/prelude.mjs).
PART_NAMES = re.findall(r"'(\w+)'", re.search(r'const parts = \[(.*)\]', (ROOT / 'tools/gtts/prelude.mjs').read_text())[1])
PARTS = len(PART_NAMES)


def gtts_lines(log, mod_id=None):
    """What the library logged, and as `log ...` what the mod `mod_id` did with gtts:devtools log()."""
    out = []
    for line in log.read_text(errors='replace').splitlines():
        if line.startswith('[gtts] tile register ') and line.split()[-1] in PART_NAMES:
            continue  # the game's own
        if line.startswith('[gtts] '):
            out.append(line[len('[gtts] '):])
        elif mod_id and (match := re.match(rf'\[mods\] {re.escape(mod_id)}: (?!scripts/)(.*)', line)):
            out.append('log ' + match[1])
    return out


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


def drive_lap(game, line, picture):
    """The mod launched a time trial: a lap of it driven with the pad along `line` and out by the pause menu, or nothing
    without a line; then a picture of its page, the player's records of the course, and back to the main menu."""
    class Lapped(Exception):
        pass

    def lapped(_):
        if re.search(r'^\[mods\] \S+: lap ', game.log.read_text(errors='replace'), re.M):
            raise Lapped

    game.wait('event menu_open QuickTimeAttackRoot')
    game.ctl.run(5_000_000)
    if line:
        game.tap('cross')
        game.wait('event menu_open OnboardMeterRoot')
        game.ctl.cmd('pad accel=255')
        for _ in range(20):  # the driver finds the car by its motion: from the first metres on, before the first bend
            game.ctl.run(300_000)
            try:
                along_line(game.ctl, line, 300, 'accel=255', 'brake=255', log=lapped)
            except Lapped:
                break
            except RuntimeError as error:
                if 'no car array' not in str(error):
                    raise
            else:
                raise Failed('no lap in 300 s')
        else:
            raise Failed('the car did not move')
        game.ctl.cmd('pad')
        for button in ('start', 'right', 'right', 'cross'):
            game.tap(button)
            game.ctl.run(1_000_000)
        game.wait('event menu_open QuickTimeAttackRoot', 2)
        game.ctl.run(5_000_000)
    game.ctl.cmd('render on')
    game.ctl.run(3_000_000)
    game.ctl.cmd(f'shot {picture}')
    game.ctl.cmd('render off')
    leave_launched(game)


def leave_launched(game):
    """From wherever a launched race, trial or challenge stands back to the main menu, by the game's own buttons, or
    until the mod has launched another one from there."""
    starts = gtts_lines(game.log).count('event race_start')
    for _ in range(10):
        if gtts_lines(game.log).count('event race_start') > starts:
            return
        page = [line for line in gtts_lines(game.log) if line.startswith('event menu_open ')][-1].split()[-1]
        if page == 'GTTopRoot':
            return
        if page == 'OnboardMeterRoot':  # the track, or its replay: the pause menu's exit
            keys = (('start', 3), ('right', 1), ('right', 1), ('cross', 12))
        elif page.startswith('Quick'):  # its page: the exit is the last button
            game.ctl.run(4_000_000)
            keys = (*[('right', 0.4)] * 8, ('cross', 12))
        elif page == 'TopRoot':
            game.ctl.run(3_000_000)
            keys = (('circle', 2), ('cross', 8))
        else:
            keys = (('cross', 5),)
        for button, wait in keys:
            game.tap(button)
            game.ctl.run(int(wait * 1_000_000))
    raise Failed('no way back to the main menu')


def race(game, replay=False):
    """From the page of the launched race through 20 s of it, its pause menu and its replay back to Single Player.
    `replay`: the replay runs for 35 s, not 6."""
    game.wait('event menu_open QuickArcadeRoot')
    game.ctl.run(6_000_000)
    game.tap('cross')
    game.ctl.run(45_000_000)
    for button, wait in (('start', 1), ('right', 1), ('right', 1), ('cross', 35 if replay else 6), ('start', 5)):
        game.tap(button)
        game.ctl.run(wait * 1_000_000)
    for _ in range(6):
        game.tap('right')
    game.tap('cross')
    game.wait('event menu_open TopRoot')


def run_race(game):
    """The race page is about to open: onto the course for some seconds, and out by the pause menu."""
    game.wait('event menu_open QuickArcadeRoot')
    game.ctl.run(5_000_000)
    game.tap('cross')
    game.wait('event menu_open OnboardMeterRoot')
    game.ctl.run(18_000_000)
    for button in ('start', 'right', 'right', 'cross'):
        game.tap(button)
        game.ctl.run(1_000_000)
    game.wait('event menu_open QuickArcadeRoot', 2)


def press(game, buttons):
    for button in buttons:
        game.tap(button)
        game.ctl.run(1_500_000)


def two_races(game, lose):
    """From Single Player a race that finisher/ drives to its end, and one given up from the pause menu or, with
    `lose`, finished last."""
    game.tap('cross')
    game.wait('event menu_open QuickArcadeRoot')
    game.ctl.run(5_000_000)
    game.tap('cross')
    # The result, the replay and the prize are passed with cross until the race page is back.
    game.wait('event menu_open QuickArcadeRoot', 2, seconds=200, press='cross')
    exit_race_page(game, 2)
    track = 'event menu_open OnboardMeterRoot'
    seen = gtts_lines(game.log).count(track)
    game.tap('cross')
    game.wait('event menu_open QuickArcadeRoot', 3)
    game.ctl.run(5_000_000)
    game.tap('cross')
    game.wait(track, seen + 1)
    if lose:  # the others first drive the whole race
        game.wait('event menu_open QuickArcadeRoot', 4, seconds=400, press='cross')
    else:
        game.ctl.run(18_000_000)
        for button in ('start', 'right', 'right', 'cross'):
            game.tap(button)
            game.ctl.run(1_000_000)
        game.wait('event menu_open QuickArcadeRoot', 4)
    exit_race_page(game, 3)


def exit_race_page(game, singles):
    """From the race page back to Single Player by its exit button, for the `singles`th time."""
    game.ctl.run(4_000_000)
    for button in (*['right'] * 8, 'cross'):  # the exit is the last button
        game.tap(button)
    game.wait('event menu_open TopRoot', singles)
    game.ctl.run(3_000_000)


def cars_again(game):
    """The mod launches a race from each main menu, with other cars every time. The first is begun anew, the second
    ends in its replay; each is left for the main menu. The game asks for the cars' own models all along; for a moment they are drawn."""
    track = 'event menu_open OnboardMeterRoot'
    for race, seconds in ((1, 25), (2, 45), (3, 15), (4, 15)):
        game.wait('event race_start', race)
        game.ctl.run(20_000_000)
        seen = gtts_lines(game.log).count(track)
        game.tap('cross')
        game.wait(track, seen + 1)
        game.ctl.run(seconds * 1_000_000)
        game.ctl.cmd('render on')
        game.ctl.run(300_000)
        game.ctl.cmd('render off')
        leave_launched(game)
    if game.log.read_text(errors='replace').count(': box.gtcar\n') < 2:
        raise Failed('the cars had no models of their own: is there a graphics card, or software Vulkan?')


def painted_car(game, folder):
    """The mod shows a car that gtlauncher painted on its page, whose button launches a race: a picture of the page, the
    race and its replay."""
    def shot(name):
        game.ctl.cmd('render on')
        game.ctl.run(2_000_000)
        game.ctl.cmd(f'shot {folder / name}.png')
        game.ctl.cmd('render off')

    track = 'event menu_open OnboardMeterRoot'
    shot('page')
    game.tap('cross')
    game.wait('event race_start')
    game.ctl.run(20_000_000)
    game.tap('cross')
    game.wait(track)
    game.ctl.run(15_000_000)
    shot('race')
    for button in ('start', 'right', 'right', 'cross'):
        game.tap(button)
        game.ctl.run(1_000_000)
    game.wait(track, 2)
    game.ctl.run(12_000_000)
    shot('replay')
    leave_launched(game)
    game.ctl.run(3_000_000)
    text = game.log.read_text(errors='replace')
    race = ['car.race.gtcar'] if any(folder.glob('data/liveries/*/car.race.gtcar')) else []  # a mod's car may have none
    for file in ('car.gtcar', *race):
        if f': {file}\n' not in text:
            raise Failed(f'{file} was not drawn: is there a graphics card, or software Vulkan?')


def missing_track(game, gone):
    """The race page of the course the career names, left again. Then the career names the track once more (the mod sets
    it): while the track is `gone`, Start opens no race but the game's own question box."""
    for button in ('left', 'left', 'cross'):
        game.tap(button)
    game.wait('event menu_open TopRoot')
    game.ctl.run(5_000_000)
    game.tap('cross')
    leave_race_page(game, 2)
    if gone:
        starts = gtts_lines(game.log).count('event race_start')
        game.ctl.run(5_000_000)
        game.tap('cross')
        game.ctl.run(3_000_000)
        game.ctl.cmd('render on')
        game.ctl.run(1_000_000)
        game.ctl.cmd(f'shot {game.log.with_name("refused.png")}')
        if gtts_lines(game.log).count('event race_start') != starts:
            raise Failed('a race was started on a track that is not there')
        game.ctl.cmd('render off')
        game.tap('cross')
    game.ctl.run(5_000_000)
    for button in ('circle', 'cross'):
        game.tap(button)
        game.ctl.run(3_000_000)
    game.wait(MENU, 2)
    game.ctl.run(7_000_000)  # the game saves the career


AUTUMN = '1CA1489B'  # MSpecDB.getCodeHash of autumn_ps2, which names the folder of its replays


def photo_replays(game, saves):
    """The photo mode's button for a saved replay: with none, and with the folder of one for Autumn Ring."""
    def shot(name):
        game.ctl.cmd('render on')
        game.ctl.run(3_000_000)
        game.ctl.cmd(f'shot {game.log.with_name(name)}.png')
        game.ctl.cmd('render off')

    at = PART_NAMES.index('photo')
    for button in ('r', *['down'] * (at // 4), *['right'] * (at % 4), 'cross', 'cross'):
        game.tap(button)
        game.ctl.run(2_000_000)
    shot('none')
    if 'event menu_open ReplayRoot' in gtts_lines(game.log):
        raise Failed('the list of replays opened with nothing in it')
    replay = saves / f'UCES01245RPLY-F{AUTUMN}00'
    replay.mkdir()
    (replay / 'REPLAY.DAT').write_bytes(b'no replay')
    for button in ('cross', 'cross'):  # the question away, the button again
        game.tap(button)
        game.ctl.run(2_000_000)
    game.wait('event menu_open ReplayRoot')
    shot('one')


def spectrum(samples):
    """How strong each frequency is, by the fast Fourier transform of 2^n samples."""
    if len(samples) == 1:
        return samples
    even, odd = spectrum(samples[::2]), spectrum(samples[1::2])
    turned = [cmath.exp(-2j * cmath.pi * k / len(samples)) * value for k, value in enumerate(odd)]
    return [a + b for a, b in zip(even, turned)] + [a - b for a, b in zip(even, turned)]


def loudest(pcm):
    """The strongest frequency from 250 to 4000 Hz in stereo samples at 44.1 kHz."""
    size = 4096
    ends = range(len(pcm) - 2 * size, len(pcm), 2)
    mono = [(pcm[at] + pcm[at + 1]) * (1 - cmath.cos(2 * cmath.pi * i / size).real) for i, at in enumerate(ends)]
    levels = [abs(value) for value in spectrum(mono)]
    first, last = round(250 * size / 44100), round(4000 * size / 44100)
    return max(range(first, last), key=levels.__getitem__) * 44100 / size


def hear_engines(game, folder):
    """Two races, a little gas in each: whether what is heard follows the engine speed as the recordings do."""
    for race, ours in ((1, True), (2, False)):
        game.wait('event race_start', race)
        game.ctl.run(20_000_000)
        track = 'event menu_open OnboardMeterRoot'  # a replay has it too
        seen = gtts_lines(game.log).count(track)
        game.tap('cross')
        game.wait(track, seen + 1)
        sound = folder / f'race{race}.raw'
        game.ctl.cmd(f'audio {sound}')
        game.ctl.run(9_000_000)
        game.ctl.cmd('pad accel=26')
        heard = []
        for _ in range(20):
            game.ctl.run(400_000)
            pcm = array.array('h', sound.read_bytes()[-4 * 4096:])
            told = [int(line.split()[-1]) for line in gtts_lines(game.log, 'live-manual-engine') if line.startswith('log rpm ')]
            rpm = sum(told[-2:]) // 2  # in the middle of what is listened to
            heard.append((rpm, round(loudest(pcm))))
        game.ctl.cmd('pad')
        game.ctl.cmd('audio off')
        hits = sum(any(abs(hz / (rpm * part) - 1) < 0.05 for part in (0.5, 0.65)) for rpm, hz in heard)
        speeds = [rpm for rpm, _ in heard]
        if max(speeds) < 1.5 * min(speeds) or (hits < 16 if ours else hits > 6):
            raise Failed(f'race {race}: {hits} of 20 moments sound as the recordings do: (engine speed, Hz) {heard}')
        leave_launched(game)


def reloads(game, picture, source, installed, gtmod):
    """What `gtmod dev` does, and a broken and a repaired version: build the mod where the game loaded it from, then
    `reload`. The mod's own lines are compared as in every test; here the replies and the pictures."""
    mod_id = installed.parent.name
    own = f'file={mod_id}/pictures/badge.png'

    def check(line, wanted):
        reply = game.ctl.ask(line)
        if not re.search(wanted, reply):
            raise Failed(f'{line}: {reply!r}, wanted {wanted}')
        return reply

    def seconds(n):
        game.ctl.run(n * 1_000_000)

    def version(name):
        shutil.copy(source / 'versions' / f'{name}.ts', installed / 'scripts/main.ts')
        run([gtmod, 'build', installed], 'gtmod build')

    def shot(name):
        game.ctl.cmd(f'shot {picture.with_name(name)}')

    seconds(6)
    shot('first.png')
    check('picture 172 50', own)  # the middle of the mod's picture
    check('picture 240 180', r'^ok key=\d+x\d+-[0-9a-f]{16} ')  # a tile of the game
    check('picture 500 0', '^error: picture')
    check('find 172 50', rf'^ok \[{{"why":"mod","file":"{mod_id}/pictures/badge.png",')
    check('find 240 180', r'^ok \[{"name":"(p-[0-9a-f]{16}-00ff03-)?\d+x\d+')
    check('find 500 0', '^error: find')
    check('find', '^ok off$')
    check('find click', '^error: this program has no window')

    version('changed')
    shutil.copy(source / 'versions/badge.png', installed / 'pictures/badge.png')
    check(f'reload {mod_id}', f'^ok reloaded {mod_id}$')
    seconds(6)
    shot('changed.png')
    check('picture 172 50', own)

    version('broken')
    check(f'reload {mod_id}', r'^error: .*scripts/main\.ts line \d+.*the mod is off')
    seconds(3)
    shot('broken.png')
    if own in game.ctl.cmd('picture 172 50'):
        raise Failed('the broken mod\'s picture is still drawn')
    (installed / 'build/adc/scripts/main.adc').write_bytes(b'ADCH012\0junk')
    check(f'reload {mod_id}', r'^error: .*main\.ts: it .*the mod is off')
    check('reload no-such-mod', '^error: no mod no-such-mod')

    version('fixed')
    check(f'reload {mod_id}', f'^ok reloaded {mod_id}$')
    seconds(3)
    shot('fixed.png')

    with open(installed / 'mod.toml', 'a') as manifest:
        manifest.write('description = "changed"\n')
    check(f'reload {mod_id}', f'^ok reloaded {mod_id}; restart the game to see the changes to mod.toml$')
    seconds(3)

    # A race: the question is answered there too. From the main menu to Single Player, its race, onto the course.
    game.ctl.cmd('render off')
    for button in ('left', 'left', 'cross'):
        game.tap(button)
    game.wait('event menu_open TopRoot')
    seconds(5)
    game.tap('cross')
    game.wait('event menu_open QuickArcadeRoot')
    seconds(5)
    game.tap('cross')
    game.wait('event menu_open OnboardMeterRoot')
    seconds(15)
    game.ctl.cmd('render on')
    seconds(2)
    shot('race.png')
    answers = [game.ctl.cmd(f'picture {x} {y}') for x, y in ((430, 240), (45, 225), (30, 20), (240, 100))]
    (picture.parent / 'race.txt').write_text('\n'.join(answers) + '\n')
    if not any(answer.startswith('key=') for answer in answers):
        raise Failed(f'no picture found in the race: {answers}')


def drive(game, picture, races, tiles, starts=False, on_track=False, taps=(), tile_taps=(), leave=False, launched=0, finish=False, lose=False, cup=False, settings=False, engine=False, cars=False, livery=False, missing=None, photo=None, reload=None, long=False, replay=False, on=False, menus=False, lap=None):
    """Main menu, Single Player, its exit button, main menu again; with `races` a race page on the way,
    with `starts` the race itself and, without `leave` or `tiles`, no way back, with `tiles` the main menu's next
    page and a press of its first tile at the end, where `starts` runs the race the tile launched."""
    game.ctl.cmd('render off')
    game.wait('event menu_open MovieRoot', seconds=90)
    game.wait(MENU, press='start')
    game.ctl.run(7_000_000)  # the game may save as the menu opens: a mod changed the career before it
    if reload:
        game.ctl.cmd('render on')
        return reload(game, picture)
    press(game, taps)
    if long:
        return long_race(game, picture)
    if on:
        return press_on(game, picture)
    if menus:
        return track_menus(game, picture)
    if engine:
        return hear_engines(game, picture.parent)
    if cars:
        return cars_again(game)
    if livery:
        return painted_car(game, picture.parent)
    if missing:
        return missing_track(game, missing == 'off')
    if photo:
        return photo_replays(game, photo)
    if cup:  # its page is open: the next round, left again; the page comes back over Single Player
        game.tap('cross')
        leave_race_page(game, 1)
        game.ctl.run(4_000_000)
        game.tap('circle')
    elif launched:  # the mod did it from the first main menu
        game.wait('event race_start')
        game.ctl.run(20_000_000)
        if launched > 1:
            game.tap('cross')
            game.ctl.run(launched * 1_000_000)
        leave_launched(game)
        game.ctl.run(5_000_000)
        game.ctl.cmd('render on')
        game.ctl.run(3_000_000)
        return game.ctl.cmd(f'shot {picture}')
    elif lap is not None:
        return drive_lap(game, lap, picture)
    elif on_track and 'event race_start' in gtts_lines(game.log):  # the mod launched one
        race(game, replay)
    elif 'event race_start' in gtts_lines(game.log):
        if starts:
            return run_race(game)
        leave_race_page(game, 1)
    else:
        for button in ('left', 'left', 'cross'):
            game.tap(button)
        game.wait('event menu_open TopRoot')
        if finish:
            two_races(game, lose)
        elif on_track or (races and not tiles):
            game.ctl.run(5_000_000)
            game.tap('cross')
            if on_track:
                race(game)
            elif starts:
                run_race(game)
                if not leave:
                    return
                exit_race_page(game, 2)
            else:
                leave_race_page(game, 2)
    game.ctl.run(5_000_000)
    for button in ('circle', 'cross'):
        game.tap(button)
        game.ctl.run(3_000_000)
    game.wait(MENU, 2)
    if tiles or settings:
        game.ctl.run(3_000_000)
        # Four tiles in a row; those of the game's own parts come before the mods'.
        at = PART_NAMES.index('mods') if settings else PARTS
        # On the page Mods the test's mod is the second, after the observer; its switch comes before its settings.
        for button in ('r', *['down'] * (at // 4), *['right'] * (at % 4), 'cross', *(['down', 'cross'] * 2 if settings else [])):
            game.tap(button)
            game.ctl.run(2_000_000)
        press(game, tile_taps)
        if starts and 'event race_start' in gtts_lines(game.log):  # the tile launched one
            run_race(game)
            exit_race_page(game, 2)
    game.ctl.cmd('render on')
    game.ctl.run(3_000_000)
    game.ctl.cmd(f'shot {picture}')


def long_race(game, picture):
    """The mod launched a race that the opponents drive while the player stands: pictures of its page, of the course and
    of its replay, which the game starts when it is over."""
    def shot(name):
        game.ctl.cmd('render on')
        game.ctl.run(2_000_000)
        game.ctl.cmd(f'shot {picture.parent / name}.png')
        game.ctl.cmd('render off')

    game.wait('event menu_open QuickArcadeRoot')
    game.ctl.run(5_000_000)
    shot('page')
    game.tap('cross')
    game.wait('event race_start')
    game.ctl.run(20_000_000)
    shot('race')
    for _ in range(100):
        if ' replay true' in game.log.read_text(errors='replace'):
            break
        game.ctl.run(5_000_000)
    else:
        raise Failed('no replay')
    game.ctl.run(20_000_000)
    shot('replay')
    leave_launched(game)
    game.ctl.run(5_000_000)
    shot(picture.stem)


def press_on(game, picture):
    """Cross every few seconds, through races, results, replays and pages, until the mod logs `done`."""
    for _ in range(400):
        if re.search(r'^\[mods\] \S+: done$', game.log.read_text(errors='replace'), re.M):
            break
        page = [line for line in gtts_lines(game.log) if line.startswith('event menu_open ')][-1].split()[-1]
        game.tap('cross')
        # From a race's page back to Single Player, over which a championship's page comes: not a press in between.
        game.ctl.run(3_000_000 if page == 'OnboardMeterRoot' else 9_000_000)
    else:
        raise Failed('the mod did not say done')
    game.ctl.run(5_000_000)
    game.ctl.cmd('render on')
    game.ctl.run(2_000_000)
    game.ctl.cmd(f'shot {picture}')


def track_menus(game, picture):
    """By hand to the mod's track, the last in Single Player's list: a race at its second time of day, then, from menus
    that were loaded anew, a time trial at the first. The mod drives the trial home; its pause menu's exit leaves it."""
    def shot(name):
        game.ctl.cmd('render on')
        game.ctl.run(500_000)
        game.ctl.cmd(f'shot {picture.parent / name}.png')
        game.ctl.cmd('render off')

    def keys(*pressed):
        for button, wait in pressed:
            game.tap(button)
            game.ctl.run(int(wait * 1_000_000))

    game.ctl.run(4_000_000)
    game.tap('cross')
    game.wait('event menu_open TopRoot')
    game.ctl.run(5_000_000)
    keys(*[('right', 1)] * 2, ('cross', 5), *[('right', 0.4)] * 24, ('down', 1), ('cross', 5), ('cross', 6))  # the track
    keys(*[('left', 0.6)] * 3, ('cross', 5), ('cross', 5))  # Single Race
    shot('laps')
    keys(('cross', 5), *[('right', 0.6)] * 3, ('cross', 6), ('down', 1))
    shot('times')
    keys(('cross', 8), ('cross', 1))
    game.wait('event race_start')
    game.ctl.run(3_000_000)
    shot('race')
    keys(('start', 3), ('right', 1), ('right', 1), ('cross', 12), *[('right', 0.4)] * 8, ('cross', 1))
    game.wait('event menu_open TopRoot', 4)
    game.ctl.run(5_000_000)
    keys(*[('left', 0.6)] * 3, ('cross', 5), ('left', 2), ('cross', 5))  # Time Trial
    shot('trial')
    keys(('cross', 5), *[('right', 0.6)] * 3, ('cross', 6), ('up', 1))
    shot('times2')
    keys(('cross', 8), ('cross', 1))
    game.wait('event race_start', 2)
    for _ in range(40):
        if ': lap 1 of car 0' in game.log.read_text(errors='replace'):
            break
        game.ctl.run(3_000_000)
    else:
        raise Failed('the trial did not come home')
    game.ctl.run(5_000_000)
    shot('home')
    keys(('right', 1), ('cross', 12))
    shot(picture.stem)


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


def words_plan(words):
    """How drive() goes, from the words of a `drive` file."""
    lists = dict(word.split('=', 1) for word in words if '=' in word)
    starts = 'run' in words
    return dict(races=starts or 'race' in words, tiles='tile' in words, starts=starts,
                on_track='track' in words, leave='leave' in words, finish='finish' in words, lose='lose' in words, cup='cup' in words, settings='settings' in words, off='off' in words, engine='engine' in words, cars='cars' in words, livery='livery' in words,
                missing='on' if 'missing' in words else None, photo='photo' in words, reload='reload' in words, long='long' in words, replay='replay' in words, on='press' in words, menus='menus' in words, lap='' if 'lap' in words else None,
                taps=lists.get('taps', '').split(',') if 'taps' in lists else (),
                tile_taps=lists.get('tiletaps', '').split(',') if 'tiletaps' in lists else ())


def plan_of(name):
    """The source folder of a test and how the game is driven for it."""
    source = HERE / 'manual' / name[len('manual.'):] if name.startswith('manual.') else HERE / 'tests' / name
    if name.startswith('manual.') or (source / 'drive').is_file():
        return source, words_plan((source / 'drive').read_text().split() if (source / 'drive').is_file() else [])
    starts = name.startswith('hud.') or name in ('gameplay.race', 'gameplay.car')
    page = name in ('ui.openPage', 'ui.updatePage', 'ui.closePage', 'ui.ask')
    return source, dict(
        races=starts or name.startswith('gameplay.'), tiles='Tile' in name, starts=starts,
        on_track=name.split('.')[0] in ('physics', 'camera', 'scene'),
        taps=('cross', 'down', 'cross', 'circle') if page else (), launched=LAUNCHED.get(name, 0),
        cup=name == 'career.openChampionship')


def play(folder, source, how, mod_id, mods, options, tools):
    """Runs the game in `folder` with the mods of `mods`, (id, source folder, unsafe, needed by another) in load order, and
    drives it as `how` says. The test's mod is `mod_id` of `source`; what it did is in the logs this gives, one for each start."""
    shutil.rmtree(folder, ignore_errors=True)
    for sub in ('data/game', 'state', 'mods', 'vanilla'):
        (folder / sub).mkdir(parents=True)
    (folder / 'data/disc').symlink_to(options.disc)

    for each, origin, unsafe, needed in mods:
        package(folder / 'pkg' / each, each, origin, unsafe, needed)
        if (origin / 'track').is_file():  # a line for each track: its id, then made_track's words
            for line in (origin / 'track').read_text().splitlines():
                track, what, *flags = line.split()
                made_track(folder, each, track, what, flags)
            shutil.copytree(folder / 'mod/tracks', folder / 'pkg' / each / 'tracks')
        if unsafe:  # gtmod builds only what a safe player mod may say; the observer is exact form, compiled directly.
            run(['node', ROOT / 'tools/gtts/gtts.mjs', 'build', folder / 'pkg' / each / 'scripts/main.ts', '-o',
                 folder / 'pkg' / each / 'build/adc/scripts/main.adc'], each)
        else:
            run([tools['gtmod'], 'build', folder / 'pkg' / each], 'gtmod build')

    launcher = [tools['gtlauncher'], '--data-root', folder / 'data', '--state-dir', folder / 'state',
                '--mods-dir', folder / 'mods', '--standard-memstick', folder / 'vanilla', '--game-exe', options.game]

    def gtlauncher(*args):
        return run([*launcher, *args], f'gtlauncher {args[0]}')

    gtlauncher('--create-preset', 'live')
    # Mods load in the order they were enabled. The launcher's permission prompt for an unsafe mod is answered in
    # the run that installs it.
    for each, _, unsafe, _ in mods:
        gtlauncher('--profile', 'live', '--install-mod', folder / 'pkg' / each, *(['--grant', each] if unsafe else []),
                   '--enable-mod', each)

    def paint():
        if any((source / part).is_dir() for _, source, *_ in mods for part in ('liveries', 'tracks')):  # a start makes their files
            run([*launcher[:-2], '--executable', shutil.which('true'), '--profile', 'live', '--launch'], 'gtlauncher --launch')
    paint()
    plan = json.loads(gtlauncher('--profile', 'live', '--print-launch-plan'))
    for stick in (Path(plan['save_dir']), folder / 'vanilla'):
        shutil.copytree(options.save, stick, dirs_exist_ok=True)

    if how.get('reload'):  # the launcher's copy of the mod is what the game loads
        how = dict(how, reload=functools.partial(reloads, source=source, installed=folder / 'mods' / mod_id / '0.1.0',
                                                 gtmod=tools['gtmod']))
    lap = how.get('lap')
    if lap is not None:
        how = dict(how, lap=source / 'line.json')
    if how.get('photo'):
        how = dict(how, photo=Path(plan['save_dir']) / 'PSP/SAVEDATA')
    off = how.pop('off', False) or how.get('missing')
    logs = [start(folder, folder / 'game.log', plan, how, options)]
    if off:
        for name, switch in (('off', '--disable-mod'), ('on', '--enable-mod')):
            for each in [each for each, origin, *_, needed in mods if needed or (origin / 'track').is_file()]:
                gtlauncher('--profile', 'live', switch, each)
            paint()
            plan = json.loads(gtlauncher('--profile', 'live', '--print-launch-plan'))
            logs.append(start(folder, folder / f'{name}.log', plan,
                              dict(races=False, tiles=False, lap=lap if name == 'on' else None, missing=how.get('missing') and name), options))
    return logs


def start(folder, log, plan, how, options):
    """One start of the game, driven as `how` says."""
    command = [a for a in plan['argv'] if a != '--window'] + ['--no-pace']
    if '--builtin' not in command:  # a game out of the build tree: as in a built one, with the game's own parts
        (folder / 'builtin').mkdir(exist_ok=True)
        command += ['--builtin', str(folder / 'builtin')]
    if (folder / 'made').is_dir():  # as the launcher hands over the tracks it made
        command += ['--tracks-dir', str(folder / 'made')]
    if options.code:
        command += ['--code', str(options.code)]
    env = dict(os.environ, **plan['env'], SDL_AUDIODRIVER='dummy')
    if how.get('cars') or how.get('livery'):  # only the graphics card's renderer draws them; software Vulkan will do
        command.append('--window')
        env['SDL_VIDEODRIVER'] = 'offscreen'
        if (ROOT / 'work/vulkan/root').is_dir():
            command = [str(ROOT / 'tools/ge/vulkan_env.sh'), 'lavapipe', *command, '--gpu', 'llvmpipe']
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
            drive(Game(ctl, log), log.with_name('menu.png' if log.name == 'game.log' else log.stem + '.png'), **how)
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
    return log


def test(name, options, tools):
    folder = options.out / name
    source, how = plan_of(name)
    mod_id = 'live-' + name.lower().replace('.', '-')
    if (source / 'mod.toml').is_file():
        mod_id = tomllib.loads((source / 'mod.toml').read_text())['id']
    # The observer first, so that its line shows the state before the mod under test acts.
    needs = [HERE / 'tests' / other for other in (source / 'with').read_text().split()] if (source / 'with').is_file() else []
    logs = play(folder, source, how, mod_id,
                [('live-observer', HERE / 'observer', True, False),
                 *((tomllib.loads((other / 'mod.toml').read_text())['id'], other, False, True) for other in needs),
                 (mod_id, source, (source / 'unsafe').is_file(), False)], options, tools)
    expected = (source / 'expected.txt').read_text().splitlines()
    compare(expected, [line for log in logs for line in gtts_lines(log, mod_id) if not line.startswith(('event ', 'log rpm '))])


# How each lesson is played; the others open the main menu twice.
# A starter that opens no page is only shown the menus.
LESSON_DRIVES = {'finish': 'finish', 'podium': 'finish lose', 'page': 'taps=cross,circle', 'hud': 'run leave',
                 'cup': 'cup', 'cup.starter': '',
                 'physics': 'run leave'}


def lesson_tool(*args, trace=None):
    done = subprocess.run(['node', '--experimental-strip-types', '--no-warnings', str(HERE / 'lessons.mjs'), *args],
                          input=json.dumps(trace), capture_output=True, text=True)
    if done.returncode:
        raise Failed(f'lessons.mjs: {done.stderr.strip()}')
    return json.loads(done.stdout)


def lesson(name, options, tools):
    """`name` is <lesson>.starter or <lesson>.solution."""
    lesson_id, which = name.split('.')
    folder = options.out / ('lesson.' + name)
    source = options.out / 'lesson-sources' / name
    source.mkdir(parents=True, exist_ok=True)
    (source / 'main.ts').write_text(next(e for e in lesson_tool('list') if e['id'] == lesson_id)[which])
    how = words_plan(LESSON_DRIVES.get(name, LESSON_DRIVES.get(lesson_id, '')).split())
    mods = [('gtts-lesson', source, False, False)]
    if how['finish']:
        mods.append(('gtts-finisher', HERE / 'finisher', False, False))
    [log] = play(folder, source, how, 'gtts-lesson', mods, options, tools)
    # The lines the launcher hands the lesson (rust/launcher/src/learn.rs).
    trace = gtts_lines(log, 'gtts-lesson')
    passed = lesson_tool('passed', lesson_id, trace=trace)
    if passed != (which == 'solution'):
        did = [line for line in trace if not line.startswith('event menu_open ')]
        raise Failed(f'the {which} {"passed" if passed else "did not pass"}: {did}')


def process_wait(process, seconds):
    try:
        process.wait(seconds)
    except subprocess.TimeoutExpired:
        pass


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--check', action='store_true', help='only: tests for every function, and the manual')
    parser.add_argument('--lessons', action='store_true', help="run the launcher's lessons instead of the tests")
    parser.add_argument('--sync', action='store_true', help="only: write the example files into the manual")
    parser.add_argument('--game', type=Path)
    parser.add_argument('--disc', type=Path)
    parser.add_argument('--save', type=Path)
    parser.add_argument('--code', type=Path)
    parser.add_argument('--launcher', type=Path)
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--out', type=Path, default=ROOT / 'work/live-mods')
    parser.add_argument('tests', nargs='*', help='test folder names; all of them by default')
    options = parser.parse_args()

    if options.sync:
        sync_manual()
    missing = missing_tests()
    for line in missing:
        print('FAIL:', line)
    if options.check or options.sync:
        faults = manual_faults() + part_text_faults()
        for line in faults:
            print('FAIL:', line)
        print(f'live tests: {len(provided()) - len(missing)} of {len(provided())} provided functions have one; '
              f'manual and part texts: {len(faults)} faults')
        return bool(missing or faults)
    if not (options.game and options.disc and options.save):
        parser.error('--game, --disc and --save are needed (or --check)')
    for name in ('game', 'disc', 'save', 'code', 'launcher', 'out'):
        value = getattr(options, name)
        if value:
            setattr(options, name, value.absolute())
    if not (options.save / 'PSP/SAVEDATA').is_dir():
        parser.error(f'{options.save} holds no PSP/SAVEDATA')

    if options.lessons:
        names = options.tests or [f"{e['id']}.{which}" for e in lesson_tool('list') for which in ('starter', 'solution')]
    else:
        names = options.tests or (sorted(p.name for p in (HERE / 'tests').iterdir() if (p / 'main.ts').is_file())
                                  # an example without a script says nothing to compare
                                  + sorted('manual.' + p.name for p in (HERE / 'manual').iterdir() if any(p.glob('*.ts'))))
    if options.launcher:
        launcher = options.launcher
    elif (ROOT / 'rust/launcher').is_dir():
        launcher = cargo_binary('launcher', 'gtlauncher')
    else:
        parser.error('this checkout has no rust/launcher: pass --launcher')
    tools = {'gtlauncher': launcher, 'gtmod': cargo_binary('gtmod', 'gtmod')}

    def one(name):
        try:
            (lesson if options.lessons else test)(name, options, tools)
        except Failed as error:
            log = options.out / (f'lesson.{name}' if options.lessons else name) / 'game.log'
            print(f'FAIL: {name}: {error}\n      log: {log}', flush=True)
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
