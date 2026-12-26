"""Global unwritten-function inventory and ownership filtering.

Cross-checks decomp/functions.jsonl against:
  - every rewrite/<folder>/*.c file (header EBOOT 0xADDR, fallback filename suffix)
  - staged/generated files under work/gen/out/<folder>/*.c
and filters ranges held by live range agents plus BulkGen2's bulk2 lists.

Writes work/gen/unwritten_inventory.json, work/gen/ours_unwritten.txt,
work/gen/excluded_live.txt and work/gen/excluded_bulk2.txt.
"""
import glob
import json
import os
import re

from . import inputs as inp

# Ranges held by live / reserved range agents (do not generate these here).
LIVE_RANGES = [
    ('Range2/Range2j', 0x0a1cc0, 0x1366bc),
    ('Range3k/Range3', 0x136764, 0x183fff),
    ('Core2j/Core2b', 0x184000, 0x1d17ac),
    ('Range4/Range4y-save-low', 0x1d17ec, 0x218000),
    ('Range4/Range4y-r4u', 0x240000, 0x260f10),
    ('Range5w/Range5u', 0x260f50, 0x2cc75c),
    ('Range8y/Core2j-Range8u', 0x426000, 0x476688),
]


def _addr_from_rewrite(path, text):
    m = re.search(r'EBOOT\s+0x([0-9a-fA-F]{8})', text[:4000])
    if m:
        return int(m.group(1), 16)
    m = re.search(r'^\s*/\*\s*0x([0-9a-fA-F]{8})\b', text[:200])
    if m:
        return int(m.group(1), 16)
    m = re.search(r'_([0-9a-fA-F]{8})\.c$', path)
    if m:
        return int(m.group(1), 16)
    return None


def _load_bulk2_addrs():
    addrs = set()
    files = []
    for p in sorted(glob.glob(os.path.join(inp.ROOT, 'work', 'gen', 'out', 'bulk2_*.lst'))):
        files.append(p)
        try:
            lines = open(p, errors='ignore')
        except Exception:
            continue
        for line in lines:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            tok = line.split()[0]
            if tok.startswith('0x') or (len(tok) == 8 and all(c in '0123456789abcdefABCDEF' for c in tok)):
                try:
                    addrs.add(int(tok, 16))
                except ValueError:
                    pass
    return addrs, files


def _band(addr):
    return '0x%02x0000' % (addr >> 16)


def build(write=True):
    root = inp.ROOT
    funcs = {}
    for line in open(os.path.join(inp.DECOMP, 'functions.jsonl')):
        try:
            r = json.loads(line)
            a = int(r['addr'], 16)
        except Exception:
            continue
        r['addr_int'] = a
        funcs[a] = r

    # Existing rewrite coverage.
    cov = {}
    rewrite_files = 0
    for p in glob.glob(os.path.join(root, 'rewrite', '*', '*.c')):
        if os.sep + 'include' + os.sep in p:
            continue
        try:
            text = open(p, errors='ignore').read(4000)
        except Exception:
            continue
        a = _addr_from_rewrite(p, text)
        if a is None:
            continue
        rewrite_files += 1
        cov.setdefault(a, []).append(('rewrite', p))

    # Staged/generated files under work/gen/out (not landed).
    staged = {}
    for p in glob.glob(os.path.join(root, 'work', 'gen', 'out', '*', '*.c')):
        if p.endswith('.h'):
            continue
        try:
            text = open(p, errors='ignore').read(4000)
        except Exception:
            continue
        a = _addr_from_rewrite(p, text)
        if a is None:
            continue
        staged.setdefault(a, []).append(p)

    bulk_addrs, bulk_files = _load_bulk2_addrs()

    missing = []
    excluded_live = []
    excluded_bulk = []
    ours = []
    for a in sorted(funcs):
        if a in cov:
            continue
        r = funcs[a]
        rec = {
            'addr': a,
            'name': r.get('name'),
            'c_file': r.get('c_file'),
            'size': r.get('size'),
            'band': _band(a),
            'has_decomp': bool(r.get('c_file')) and not r.get('decompile_error'),
            'decompile_error': bool(r.get('decompile_error')),
            'staged': [os.path.relpath(p, root) for p in staged.get(a, [])],
        }
        missing.append(rec)
        if a in bulk_addrs:
            rec['excluded'] = 'bulk2'
            excluded_bulk.append(rec)
            continue
        live_owner = None
        for owner, lo, hi in LIVE_RANGES:
            if lo <= a <= hi:
                live_owner = owner
                break
        if live_owner:
            rec['excluded'] = 'live:' + live_owner
            excluded_live.append(rec)
            continue
        rec['excluded'] = None
        ours.append(rec)

    # Counts by band and top names.
    by_band = {}
    for rec in ours:
        b = by_band.setdefault(rec['band'], {'ours': 0, 'has_decomp': 0, 'staged': 0})
        b['ours'] += 1
        b['has_decomp'] += 1 if rec['has_decomp'] else 0
        b['staged'] += 1 if rec['staged'] else 0

    names = {}
    for rec in ours:
        pref = (rec['name'] or '').split('_')[0]
        names[pref] = names.get(pref, 0) + 1

    summary = {
        'functions_total': len(funcs),
        'rewrite_files_with_addr': rewrite_files,
        'rewrite_covered_addrs': len(cov),
        'missing_rewrite_file': len(missing),
        'excluded_live': len(excluded_live),
        'excluded_bulk2': len(excluded_bulk),
        'ours_unwritten': len(ours),
        'ours_staged': sum(1 for r in ours if r['staged']),
        'ours_no_decomp': sum(1 for r in ours if not r['has_decomp']),
        'ours_thunks': sum(1 for r in ours if (r['name'] or '').startswith('thunk')),
        'meta': {'bulk2_lists': len(bulk_files), 'staged_files': sum(len(v) for v in staged.values())},
        'live_ranges': [{'owner': o, 'lo': '0x%08x' % lo, 'hi': '0x%08x' % hi} for o, lo, hi in LIVE_RANGES],
        'ours_by_band': dict(sorted(by_band.items())),
        'ours_by_name_prefix_top': sorted(names.items(), key=lambda kv: -kv[1])[:20],
    }
    if write:
        outdir = os.path.join(root, 'work', 'gen')
        os.makedirs(outdir, exist_ok=True)
        with open(os.path.join(outdir, 'unwritten_inventory.json'), 'w') as f:
            json.dump({'summary': summary, 'ours': ours, 'excluded_live': excluded_live,
                       'excluded_bulk2': excluded_bulk, 'missing': missing}, f, indent=1)
        for name, rows in [('ours_unwritten.txt', ours), ('excluded_live.txt', excluded_live),
                           ('excluded_bulk2.txt', excluded_bulk)]:
            with open(os.path.join(outdir, name), 'w') as f:
                f.write('# addr name band has_decomp staged\n')
                for r in rows:
                    f.write('0x%08x %s %s %d %s\n' % (
                        r['addr'], r['name'] or '-', r['band'], 1 if r['has_decomp'] else 0,
                        r['staged'][0] if r['staged'] else '-'))
    return summary
