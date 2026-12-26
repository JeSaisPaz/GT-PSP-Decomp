#!/usr/bin/env python3
"""small_courses.py [NAME...]: assets/hdart/course_logo_SS/<name>.svg from the big course logo, shrunk and moved as small_courses.tsv says.

The disc's small course logos are its big ones at about 60 %, each on its own place, so a repair of a big drawing reaches the small one by running this again.
The table was measured on the originals. A name whose big drawing does not exist yet is reported and left out."""
import re, sys
from pathlib import Path
ART = Path(__file__).resolve().parents[3] / 'assets/hdart'
W, H = 68, 40  # size of every small course logo


def small(big, s, x, y):
    t = re.sub(r'<\?xml.*?\?>|<!--.*?-->', '', big, flags=re.S).strip()
    head, body = re.match(r'<svg\b[^>]*>', t)[0], t[t.index('>') + 1:t.rindex('</svg>')].strip()
    names = ' '.join(re.findall(r'xmlns(?::\w+)?="[^"]*"', head))
    return f'<svg {names} width="{W}" height="{H}" viewBox="0 0 {W} {H}">\n<g transform="translate({x} {y}) scale({s})">\n{body}\n</g>\n</svg>\n'


if __name__ == '__main__':
    want, missing = set(sys.argv[1:]), []
    (ART / 'course_logo_SS').mkdir(exist_ok=True)
    for row in Path(__file__).with_suffix('.tsv').read_text().splitlines()[1:]:
        name, big, s, x, y = row.split('\t')[:5]
        if want and name not in want:
            continue
        src = ART / 'course_logo_S' / f'{big}.svg'
        if not src.exists():
            missing.append(name)
            continue
        (ART / 'course_logo_SS' / f'{name}.svg').write_text(small(src.read_text(), s, x, y))
    if missing:
        print('no big drawing yet:', *missing)
