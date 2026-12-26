#!/usr/bin/env python3
"""Build cases.bin + manifest.json from all case modules.

usage: gen.py [--only name_or_family,...] [--out DIR]   (default DIR = the PSP host dir)
"""
import argparse
import importlib
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gehw  # noqa: E402

HOSTDIR = os.path.expanduser('~/psptests/gehw')
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))


def build(only=None):
    suite = gehw.Suite()
    for mod in ('cases_core', 'cases_tex', 'cases_recip', 'cases_extra'):
        if os.path.exists(os.path.join(HERE, mod + '.py')):
            importlib.import_module(mod).register(suite)
    if only:
        keep = set(only)
        suite.cases = [c for c in suite.cases if c.name in keep or c.family in keep]
    return suite


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--only', default='')
    ap.add_argument('--out', default=HOSTDIR)
    ap.add_argument('--no-manifest', action='store_true')
    a = ap.parse_args()
    suite = build([x for x in a.only.split(',') if x])
    os.makedirs(a.out, exist_ok=True)
    man_dir = os.path.join(REPO, 'work', 'hw', 'ge')
    os.makedirs(man_dir, exist_ok=True)
    n = suite.write(os.path.join(a.out, 'cases.bin'), os.path.join(man_dir, 'manifest.json' if not a.no_manifest else os.devnull))
    print('%d cases, cases.bin %d bytes' % (len(suite.cases), n))
    if n > 3_500_000:
        sys.exit('cases.bin too large for the runner heap; use --only')


if __name__ == '__main__':
    main()
