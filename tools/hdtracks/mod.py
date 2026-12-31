#!/usr/bin/env python3
"""Makes the trial mod: our textures in place of the game's, under pictures/replace/. It holds pictures derived from the
disc: it stays on this PC, never in git, never in the Workshop.

  mod.py RECIPES DUMP LIBRARY OUT [--way detail|pieces] [--only KEY_START,...]

RECIPES: assets/hdtracks/recipes.tsv. DUMP: the folder shots.py --dump filled. LIBRARY: what blender/materials.py wrote,
with library.tsv (name, file, its pixels for one metre). Each result is measured (measure.py); one that fails is named.
"""
import argparse
import io
import sys
from pathlib import Path

import numpy as np
from PIL import Image

import join
import measure

ROOT = Path(__file__).resolve().parents[2]
MOST_PICTURES, MOST_BYTES = 1000, 8 << 20
MANIFEST = '''id = "hd-tracks-trial"
name = "HD tracks, trial"
version = "0.1.0"
author = "GT Beyond"
game = "UCES01245@2.00"
api = "^1"
source = "Made on this PC for its owner; not to be shared."
'''


def library(folder):
    out = {}
    for line in (folder / 'library.tsv').read_text().splitlines():
        name, file, metre = line.split('\t')
        out[name] = (np.asarray(Image.open(folder / file).convert('RGBA')), float(metre))
    for kind in ('trees', 'people'):  # whole models, one picture for one texture
        for file in (folder.parent / kind).glob('*.png'):
            out[f'{kind}/{file.stem}'] = (np.asarray(Image.open(file).convert('RGBA')), 1.0)
    return out


def png(a):
    out = io.BytesIO()
    picture = Image.fromarray(a[..., :3]) if a[..., 3].min() == 255 else Image.fromarray(a)
    picture.save(out, 'PNG', compress_level=9)
    return out.getvalue()


def small_enough(a, name):
    """At most 8 MiB: first the lowest bits of the colours go, then half the size."""
    for bits in (0, 1, 2):
        b = a.copy()
        b[..., :3] = (b[..., :3] >> bits) << bits | (1 << bits) >> 1
        data = png(b)
        if len(data) <= MOST_BYTES:
            if bits:
                print(f'{name}: {bits} bit(s) of each colour left out')
            return data
    print(f'{name}: half the size')
    return small_enough(np.asarray(Image.fromarray(a).reduce(2)), name)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ('recipes', 'dump', 'library', 'out'):
        p.add_argument(name, type=Path)
    p.add_argument('--way')
    p.add_argument('--only', default='')
    o = p.parse_args()
    recipes = [join.Recipe.read(line) for line in o.recipes.read_text().splitlines() if line and line[0] != '#']
    recipes = [r for r in recipes if r.kind != 'keep' and any(r.key.startswith(k) for k in o.only.split(','))]
    if len(recipes) > MOST_PICTURES:
        sys.exit(f'{len(recipes)} pictures; a mod may have {MOST_PICTURES}')
    lib = library(o.library)
    folder = o.out / 'pictures/replace'
    folder.mkdir(parents=True, exist_ok=True)
    (o.out / 'mod.toml').write_text(MANIFEST)
    (o.out / 'scripts').mkdir(exist_ok=True)  # gtmod packs no mod without a script
    (o.out / 'scripts/main.ts').write_text('export function main(): void {}\n')
    failed, strips = 0, {}
    for r in recipes:
        original = np.asarray(Image.open(o.dump / f'{r.key}.png').convert('RGBA'))
        if o.way and r.kind == 'surface':
            r.options['way'] = o.way
        if r.kind == 'draw':
            r.source = ROOT / 'assets/hdtracks/drawings' / r.source
        if 'strip' in r.options:  # pieces of one panorama, joined as one so that they meet
            keys = r.options['strip'].split('+')
            if keys[0] not in strips:
                whole = np.concatenate([np.asarray(Image.open(o.dump / f'{k}.png').convert('RGBA')) for k in keys], 1)
                strips[keys[0]] = np.split(join.texture(whole, r, lib), len(keys), 1)
            new = strips[keys[0]][keys.index(r.key)]
        else:
            new = join.texture(original, r, lib)
        result = measure.compare_model(original, new, r.source.startswith('people/'), r.number('cover', 0.6)) if r.kind == 'model' else measure.compare(original, new, measure.edges(original) if r.kind == 'draw' else None, r.number('full', 0) or None)
        failed += not result.ok
        print(f'{r.key} {r.kind} {new.shape[1]}x{new.shape[0]} mean {result.mean} p99 {result.p99} {"" if result.ok else "FAILS"}')
        (folder / f'{r.key}.png').write_bytes(small_enough(new, r.key))
    sys.exit(bool(failed))


if __name__ == '__main__':
    main()
