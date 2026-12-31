#!/usr/bin/env python3
"""Films a course the same way every time, to compare its textures before and after. Needs your own disc.

  shots.py COURSE OUT --game GT_NATIVE --disc DISC.iso --save SAVES [--code gt_game.bin] --tools DIR
           [--mod DIR]... [--dump DIR] [--times 20,30,...] [--driver dzn|lavapipe] [--height 1088]

COURSE is a course's label (grandvalley_ps2, r_grandvalley_ps2 in reverse). Three opponents drive; the pictures come from
the bumper of the first, at the same moments of the game each time: OUT/<seconds>.png, then with --chase from behind him.
DIR of --tools holds gtlauncher and gtmod; --save a folder with PSP/SAVEDATA. --mod: a mod folder that is on.
--dump: GT_HD_DUMP goes to DIR, and the race runs to its end with its replay, so that all of the course is seen.
--driver dzn is the PC's graphics card under WSL (tools/ge/vulkan_env.sh).
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/gtts/live'))
import run as live  # noqa: E402

SCRIPT = '''import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { setView } from "gtts:camera";
import { setPart } from "gtts:hud";

let done: boolean = false;
let frames: int = -1;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      launchRace({
        courseId: "@COURSE@", laps: 3, playerCarId: "s2000_99", timeLimitSeconds: @LIMIT@,
        opponents: [{ carId: "viper_gts_99", aiSkill: 80 }, { carId: "s2000_99", aiSkill: 60 }, { carId: "s2000_99", aiSkill: 40 }],
      });
    }
    return { ok: true, value: null };
  });
  on("race_start", (payload: EventPayload): EventsResult<nil> => {
    frames = 0;
    return { ok: true, value: null };
  });
  on("frame", (payload: EventPayload): EventsResult<nil> => {
    if (frames >= 0) {
      frames = frames + 1;
      if (frames == 60) {
        setView("@VIEW@", 1);
        setPart("all", { visible: false });
      }
    }
    return { ok: true, value: null };
  });
}
'''


def film(game, out, times, burst):
    """From the race's page: the pictures at `times`, seconds after the course is shown."""
    game.wait('event menu_open GTTopRoot', seconds=200, press='cross')
    game.wait('event menu_open QuickArcadeRoot')
    game.ctl.run(5_000_000)
    game.ctl.cmd('render on')
    game.tap('cross')
    game.wait('event menu_open OnboardMeterRoot')
    now = 0
    for at in times:
        # The last second goes slowly: pictures are read by threads that take real time, not the game's.
        game.ctl.run((at - now - 1) * 1_000_000)
        for _ in range(60):
            game.ctl.run(16_667)
            time.sleep(0.02)
        game.ctl.cmd(f'shot {out / f"{at:03}.png"}')
        now = at
    for n in range(burst):  # one picture after another: does anything shimmer?
        game.ctl.run(16_667)
        game.ctl.cmd(f'shot {out / f"burst{n}.png"}')


def speed(game, frames):
    """Real milliseconds for each picture of the next `frames`: compare a run with and one without the mod."""
    took = []
    for _ in range(frames):
        start = time.perf_counter()
        game.ctl.run(16_667)
        took.append(1000 * (time.perf_counter() - start))
    took.sort()
    return {name: round(took[int(len(took) * at)], 2) for name, at in (('p50', 0.5), ('p95', 0.95), ('p99', 0.99))}


def to_the_end(game):
    for _ in range(100):
        if ' replay true' in game.log.read_text(errors='replace'):
            break
        game.ctl.run(5_000_000)
    game.ctl.run(150_000_000)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('course')
    p.add_argument('out', type=Path)
    for name in ('--game', '--disc', '--save', '--tools'):
        p.add_argument(name, type=Path, required=True)
    p.add_argument('--code', type=Path)
    p.add_argument('--mod', type=Path, action='append', default=[])
    p.add_argument('--dump', type=Path)
    p.add_argument('--times', default='20,30,40,50,60,70,80,90,100,110,120,130')
    p.add_argument('--burst', type=int, default=0)
    p.add_argument('--speed', type=int, default=0, help='pictures to time after the last one')
    p.add_argument('--view', default='bumper')
    p.add_argument('--driver', default='dzn', choices=('dzn', 'lavapipe'))
    p.add_argument('--scale', type=int, default=4)
    p.add_argument('--anisotropy', type=int, default=16, help='Texture filter of Options')
    p.add_argument('--hd-tracks', type=Path, help='HD tracks store to pass to the game (--hd-tracks)')
    o = p.parse_args()
    for name in ('out', 'game', 'disc', 'save', 'tools', 'code', 'dump', 'hd_tracks'):
        if getattr(o, name):
            setattr(o, name, getattr(o, name).absolute())
    o.out.mkdir(parents=True, exist_ok=True)
    times = [int(t) for t in o.times.split(',')]

    def start(folder, log, plan, how, options):
        (folder / 'builtin').mkdir(exist_ok=True)
        command = [str(ROOT / 'tools/ge/vulkan_env.sh'), o.driver, *plan['argv'], '--no-pace', '--scale', str(o.scale),
                   '--anisotropy', str(o.anisotropy)]
        if o.hd_tracks:
            command += ['--hd-tracks', str(o.hd_tracks)]
        if '--builtin' not in command:
            command += ['--builtin', str(folder / 'builtin')]
        if o.code:
            command += ['--code', str(o.code)]
        env = dict(os.environ, **plan['env'], SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='offscreen')
        if o.dump:
            o.dump.mkdir(parents=True, exist_ok=True)
            env['GT_HD_DUMP'] = str(o.dump)
        with tempfile.TemporaryDirectory(prefix='gtshots') as short:
            socket = Path(short) / 'sock'
            with open(log, 'w') as out:
                process = subprocess.Popen(command + ['--control', str(socket)], cwd=plan['cwd'], env=env, stdout=out,
                                           stderr=subprocess.STDOUT)
            try:
                while not socket.exists() and process.poll() is None:
                    time.sleep(0.1)
                ctl = live.Ctl(str(socket))
                ctl.s.settimeout(900)
                game = live.Game(ctl, log)
                film(game, o.out, times, o.burst)
                if o.speed:
                    print(json.dumps(speed(game, o.speed)))
                if o.dump:
                    to_the_end(game)
                ctl.quit()
                process.wait(60)
            finally:
                if process.poll() is None:
                    process.kill()
                    process.wait()
        return log

    live.start = start
    with tempfile.TemporaryDirectory(prefix='gtshots') as made:
        source = Path(made) / 'shots'
        source.mkdir()
        limit = '200' if o.dump else '0'
        (source / 'main.ts').write_text(SCRIPT.replace('@COURSE@', o.course).replace('@LIMIT@', limit).replace('@VIEW@', o.view))
        mods = [(live.tomllib.loads((m / 'mod.toml').read_text())['id'], m.absolute(), False, False) for m in o.mod]
        tools = {name: o.tools / name for name in ('gtlauncher', 'gtmod')}
        live.play(o.out / 'run', source, {}, 'hd-shots', [*mods, ('hd-shots', source, False, False)], o, tools)
    shutil.copy(o.out / 'run/game.log', o.out / 'game.log')
    print(json.dumps({'out': str(o.out), 'pictures': len(times)}))


if __name__ == '__main__':
    try:
        main()
    except live.Failed as error:
        sys.exit(f'FAIL: {error}')
