#!/usr/bin/env python3
"""The material "clouds": clouds.py SOURCES LIBRARY. A square of the sky photo of sources.tsv, 1.4 to 60 degrees above the horizon."""
import sys
from pathlib import Path

from PIL import Image

NAME, LEFT, TOP, SIDE = 'kloofendal_48d_partly_cloudy_puresky', 5200, 680, 1336

sources, library = Path(sys.argv[1]), Path(sys.argv[2])
Image.open(sources / NAME / f'{NAME}.jpg').convert('RGBA').crop((LEFT, TOP, LEFT + SIDE, TOP + SIDE)).save(library / 'clouds.png')
table = library / 'library.tsv'
lines = [line for line in table.read_text().splitlines() if line.split('\t')[0] != 'clouds']
table.write_text('\n'.join([*lines, f'clouds\tclouds.png\t{SIDE}']) + '\n')  # one "metre" is the whole square
