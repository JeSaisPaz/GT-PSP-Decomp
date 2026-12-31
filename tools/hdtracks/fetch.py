#!/usr/bin/env python3
"""Fetches what sources.tsv names (CC0, polyhaven.com) and checks it: fetch.py OUT [--pin]

sources.tsv: asset, author, file below OUT/asset, address, SHA-256. --pin writes the hashes of files that have none yet.
"""
import hashlib
import sys
import urllib.request
from pathlib import Path

TABLE = Path(__file__).with_name('sources.tsv')


def main():
    out, pin = Path(sys.argv[1]), '--pin' in sys.argv
    lines, wrong = [], 0
    for line in TABLE.read_text().splitlines():
        if not line or line.startswith('#'):
            lines.append(line)
            continue
        asset, author, name, url, sha = (line.split('\t') + [''])[:5]
        file = out / asset / name
        if not file.exists():
            file.parent.mkdir(parents=True, exist_ok=True)
            with urllib.request.urlopen(urllib.request.Request(url, headers={'User-Agent': 'gt-beyond'}), timeout=300) as r:
                file.write_bytes(r.read())
        have = hashlib.sha256(file.read_bytes()).hexdigest()
        if pin and not sha:
            sha = have
        if have != sha:
            wrong += 1
            print(f'{asset}/{name}: not the file of sources.tsv')
        lines.append('\t'.join((asset, author, name, url, sha)))
    if pin:
        TABLE.write_text('\n'.join(lines) + '\n')
    print(f'{len([x for x in lines if x and x[0] != "#"])} files, {wrong} wrong')
    sys.exit(bool(wrong))


if __name__ == '__main__':
    main()
