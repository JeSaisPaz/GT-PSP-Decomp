"""A mod's track as the launcher would have made it (--tracks-dir), from rust/trackmake's own test tracks: for the live
tests, without a .gttrack to make it from. The game draws it, from the plain scenery the maker puts into the pack.

  python3 tools/gtts/live/made_track.py OUT MOD TRACK [ring|a-to-b|two-way] [reverse] [dirt] [dusk]

`dusk` is a second time of day. Writes OUT/made (for --tracks-dir) and OUT/mod/tracks/TRACK.gttrack, the file whose name the game looks for."""
import hashlib
import json
import math
import os
import re
import shutil
import struct
import subprocess
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]


def png(path, width, height, pixel):
    rows = b''.join(b'\0' + b''.join(bytes(pixel(x, y)) for x in range(width)) for y in range(height))

    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))

    head = struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', head) + chunk(b'IDAT', zlib.compress(rows)) + chunk(b'IEND', b''))


def ring_picture(x, y):
    """A ring from above, white on nothing."""
    far = math.hypot((x - 128) / 110, (y - 96) / 80)
    return (255, 255, 255, 255) if 0.86 < far < 1 else (0, 0, 0, 0)


def made_track(out, mod, track, what='ring', flags=(), name=None):
    out = Path(out)
    key = hashlib.sha256(f'{mod}:{track}:{what}:{sorted(flags)}'.encode()).hexdigest()
    folder = out / 'made' / key
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    reverse = 'reverse' in flags
    times = [{'id': 't0', 'name': {'en': 'Day', 'fr': 'Jour'}}]
    if 'dusk' in flags:
        times.append({'id': 't1', 'name': {'en': 'Dusk', 'fr': 'Soir'}})
    for layout, time in [(layout, time['id']) for layout in (('forward', 'reverse') if reverse else ('forward',)) for time in times]:
        raw = out / f'raw-{layout}'
        shutil.rmtree(raw, ignore_errors=True)
        words = [f for f in flags if f == 'dirt'] + (['reverse'] if layout == 'reverse' else []) + (['evening'] if time == 't1' else [])
        done = subprocess.run(
            ['cargo', 'run', '--quiet', '--release', '--offline', '--manifest-path', str(ROOT / 'rust/Cargo.toml'), '-p',
             'trackmake', '--example', 'course_files', '--', str(raw), what, 'm001', 'track', 'plain', *words],
            capture_output=True, text=True, check=True)
        length, climb = map(int, re.search(r': (\d+) m, climbs (\d+) m', done.stdout).groups())
        into = folder / layout
        into.mkdir(exist_ok=True)
        for ending in ('ad', 'cam', 'cinf'):
            shutil.move(raw / f'crs/m001.{ending}', into / f'course.{ending}')
        shutil.move(raw / 'crs/m001x', into / f'{time}.pack')
        shutil.move(raw / 'crs/m001.envptr', into / f'{time}.envptr')
        for ending in ('bin', 'img'):
            shutil.move(raw / f'piece_gt5m/course_map_race/track.{ending}', into / f'map.{ending}')
        shutil.rmtree(raw)
    png(folder / 'map.png', 256, 192, ring_picture)
    (folder / 'track.json').write_text(json.dumps({
        'format': 1, 'id': f'{mod}:{track}', 'name': {'en': name or 'Test Ring', 'fr': 'Anneau d’essai'},
        'kind': 'a_to_b' if what == 'a-to-b' else 'circuit', 'surface': 'dirt' if 'dirt' in flags else 'tarmac',
        'length': length, 'climb': climb, 'reverse': reverse, 'times': times,
        'road_key': key}, ensure_ascii=False), encoding='utf-8')
    (out / 'made' / f'{mod}.{track}.txt').write_text(key)
    (out / 'mod/tracks').mkdir(parents=True, exist_ok=True)
    (out / 'mod/tracks' / f'{track}.gttrack').write_bytes(b'')
    return out / 'made'


if __name__ == '__main__':
    args = sys.argv[1:]
    if len(args) < 3:
        sys.exit(__doc__)
    made_track(args[0], args[1], args[2], args[3] if len(args) > 3 else 'ring', args[4:])
