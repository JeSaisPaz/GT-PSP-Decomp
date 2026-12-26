#!/usr/bin/env python3
"""Command line for the shared generator.

Usage:
  python3 -m tools.gen.cli sample [--count 50] [--ranges r2,r4u,...]
  python3 -m tools.gen.cli inventory [--range r2]
  python3 -m tools.gen.cli generate <folder> <topic> <list-file> [--limit N] [--prefix gen]
  python3 -m tools.gen.cli check <folder>
  python3 -m tools.gen.cli land <folder> [--replace-existing] [--replace-header]
  python3 -m tools.gen.cli report <folder>...
"""
import argparse
import json
import os
import sys

from . import check as checkmod
from . import generate as genmod
from . import inputs as inp
from . import land as landmod
from . import unwritten as unwrittenmod


def _read_list(path):
    out = []
    for line in open(path):
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        tok = line.split()[0]
        if tok.startswith('0x') or all(c in '0123456789abcdefABCDEF' for c in tok):
            out.append(int(tok, 16) if not tok.startswith('0x') else int(tok, 16))
    return out


def cmd_sample(args):
    inputs = inp.Inputs()
    cov = genmod.Coverage(inputs)
    ranges = args.ranges.split(',') if args.ranges else list(genmod.RANGE_BOUNDS)
    outdir = os.path.join(inp.ROOT, 'work', 'gen', 'sample')
    os.makedirs(outdir, exist_ok=True)
    summary = {}
    for r in ranges:
        lo, hi = genmod.RANGE_BOUNDS[r]
        cand = []
        for a in sorted(inputs.decomp_file):
            if not (lo <= a <= hi):
                continue
            if cov.status(a) == 'readable':
                continue
            cand.append(a)
        if not cand:
            summary[r] = {'candidates': 0, 'sample': 0}
            continue
        n = min(args.count, len(cand))
        # Deterministic evenly spaced fixed sample (recorded for reproducibility).
        sample = [cand[round(i * (len(cand) - 1) / max(1, n - 1))] for i in range(n)]
        sample = sorted(set(sample))
        path = os.path.join(outdir, r + '.lst')
        with open(path, 'w') as f:
            f.write('# %s candidates=%d sample=%d rule=evenly-spaced-sorted\n' % (r, len(cand), len(sample)))
            for a in sample:
                f.write('0x%08x %s %s\n' % (a, cov.status(a), inputs.row(a)['name']))
        summary[r] = {'candidates': len(cand), 'sample': len(sample), 'path': path,
                      'readable': sum(1 for a in range(lo, hi + 1) if cov.status(a) == 'readable')}
    json.dump(summary, open(os.path.join(outdir, 'summary.json'), 'w'), indent=1)
    print(json.dumps(summary, indent=1))


def cmd_inventory(args):
    inputs = inp.Inputs()
    cov = genmod.Coverage(inputs)
    if args.all:
        bounds = genmod.BAND_BOUNDS
        out = {}
        tot = {'total': 0, 'readable': 0, 'mechanical': 0, 'unwritten': 0, 'no_decomp': 0, 'bytes_total': 0, 'bytes_readable': 0}
        for b, (lo, hi) in bounds.items():
            counts = {'total': 0, 'readable': 0, 'mechanical': 0, 'unwritten': 0, 'no_decomp': 0, 'bytes_total': 0, 'bytes_readable': 0}
            for a, meta in inputs.funcs.items():
                if not (lo <= a <= hi):
                    continue
                sz = int(meta.get('size') or 0)
                st = cov.status(a)
                counts['total'] += 1
                counts['bytes_total'] += sz
                counts[st] = counts.get(st, 0) + 1
                if st == 'readable':
                    counts['bytes_readable'] += sz
                if a not in inputs.decomp_file:
                    counts['no_decomp'] += 1
            out[b] = counts
            for k in tot:
                tot[k] += counts[k]
        out['_total'] = tot
        print(json.dumps(out, indent=1))
        return
    ranges = [args.range] if args.range else list(genmod.RANGE_BOUNDS)
    out = {}
    for r in ranges:
        lo, hi = genmod.RANGE_BOUNDS[r] if r in genmod.RANGE_BOUNDS else genmod.BAND_BOUNDS[r]
        counts = {'readable': 0, 'mechanical': 0, 'unwritten': 0, 'no_decomp': 0}
        for a in range(lo, hi + 1):
            if a not in inputs.decomp_file:
                continue
            st = cov.status(a)
            counts[st] = counts.get(st, 0) + 1
        out[r] = counts
    print(json.dumps(out, indent=1))


def cmd_list_unwritten(args):
    inputs = inp.Inputs()
    cov = genmod.Coverage(inputs)
    if args.band:
        lo, hi = genmod.BAND_BOUNDS[args.band]
    else:
        lo, hi = 0x00000000, 0x0047ffff
    rows = []
    for a in sorted(inputs.funcs):
        if not (lo <= a <= hi):
            continue
        st = cov.status(a)
        if st == 'readable':
            continue
        if not args.include_mechanical and st == 'mechanical':
            continue
        meta = inputs.funcs[a]
        sz = int(meta.get('size') or 0)
        if args.min_size is not None and sz < args.min_size:
            continue
        if args.max_size is not None and sz > args.max_size:
            continue
        am = inputs.amt_map.get(a) or {}
        has_amt = bool(am.get('their_file')) and not am.get('gpl_derived')
        if args.amt_only and not has_amt:
            continue
        rows.append((a, sz, st, 'amt' if has_amt else 'ghidra', meta.get('name') or ('FUN_%08x' % a)))
    lines = ['# band=%s count=%d' % (args.band or 'all', len(rows))]
    for a, sz, st, src, nm in rows:
        lines.append('0x%08x %d %s %s %s' % (a, sz, st, src, nm))
    txt = '\n'.join(lines) + '\n'
    if args.out:
        os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
        with open(args.out, 'w') as f:
            f.write(txt)
        print('wrote %d unwritten addresses to %s' % (len(rows), args.out))
    else:
        sys.stdout.write(txt)


def cmd_unwritten(args):
    summary = unwrittenmod.build(write=not args.dry)
    print(json.dumps(summary, indent=1))
    if args.top:
        data = json.load(open(os.path.join(inp.ROOT, 'work', 'gen', 'unwritten_inventory.json')))
        rows = data['ours'][:args.top]
        for r in rows:
            print('0x%08x %s %s' % (r['addr'], r['name'], r['band']))


def cmd_generate(args):
    addrs = _read_list(args.list)
    if args.limit:
        addrs = addrs[:args.limit]
    g = genmod.Generator()
    results = g.folder(args.folder, addrs, topic=args.topic, prefix=args.prefix)
    n_ok = sum(1 for r in results if r.status == 'generated')
    print('folder=%s candidates=%d generated=%d skipped=%d' % (
        args.folder, len(results), n_ok, len(results) - n_ok))
    reasons = {}
    for r in results:
        if r.status != 'generated':
            reasons[r.reason or 'unknown'] = reasons.get(r.reason or 'unknown', 0) + 1
    for k, v in sorted(reasons.items(), key=lambda kv: -kv[1]):
        print('  %4d %s' % (v, k))


def cmd_check(args):
    res = checkmod.check_folder(args.folder, jobs=args.jobs)
    ok = sum(1 for v in res.values() if v['ok'])
    print('folder=%s files=%d compile_clean=%d failed=%d' % (args.folder, len(res), ok, len(res) - ok))
    for name, v in res.items():
        if not v['ok']:
            print('FAIL', name, '; '.join(v['messages']))
    return 0 if ok == len(res) else 1


def cmd_land(args):
    r = landmod.land(args.folder, replace_existing=args.replace_existing,
                     replace_header=args.replace_header)
    print(json.dumps(r, indent=1))


def cmd_report(args):
    all_rows = []
    for folder in args.folders:
        mpath = os.path.join(inp.ROOT, 'work', 'gen', 'out', folder + '.manifest.json')
        if not os.path.exists(mpath):
            print('missing', mpath)
            continue
        m = json.load(open(mpath))
        rows = m.get('functions', [])
        gen = [r for r in rows if r.get('status') == 'generated']
        cc = [r for r in gen if r.get('compile_clean')]
        land = [r for r in gen if r.get('landed')]
        all_rows.append((folder, len(rows), len(gen), len(cc), len(land)))
    for row in all_rows:
        print('%s candidates=%d generated=%d compile_clean=%d landed=%d' % row)


def main(argv=None):
    ap = argparse.ArgumentParser(prog='tools.gen')
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('sample')
    p.add_argument('--count', type=int, default=50)
    p.add_argument('--ranges')
    p.set_defaults(func=cmd_sample)
    p = sub.add_parser('inventory')
    p.add_argument('--range')
    p.add_argument('--all', action='store_true')
    p.set_defaults(func=cmd_inventory)
    p = sub.add_parser('list-unwritten')
    p.add_argument('--band')
    p.add_argument('--min-size', type=int)
    p.add_argument('--max-size', type=int)
    p.add_argument('--amt-only', action='store_true')
    p.add_argument('--include-mechanical', action='store_true')
    p.add_argument('--out')
    p.set_defaults(func=cmd_list_unwritten)
    p = sub.add_parser('unwritten')
    p.add_argument('--dry', action='store_true')
    p.add_argument('--top', type=int, default=0)
    p.set_defaults(func=cmd_unwritten)
    p = sub.add_parser('generate')
    p.add_argument('folder')
    p.add_argument('topic')
    p.add_argument('list')
    p.add_argument('--limit', type=int)
    p.add_argument('--prefix', default='gen')
    p.set_defaults(func=cmd_generate)
    p = sub.add_parser('check')
    p.add_argument('folder')
    p.add_argument('--jobs', type=int, default=1)
    p.set_defaults(func=cmd_check)
    p = sub.add_parser('land')
    p.add_argument('folder')
    p.add_argument('--replace-existing', action='store_true')
    p.add_argument('--replace-header', action='store_true')
    p.set_defaults(func=cmd_land)
    p = sub.add_parser('report')
    p.add_argument('folders', nargs='+')
    p.set_defaults(func=cmd_report)
    args = ap.parse_args(argv)
    return args.func(args)


if __name__ == '__main__':
    sys.exit(main())
