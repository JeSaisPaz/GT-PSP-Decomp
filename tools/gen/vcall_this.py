#!/usr/bin/env python3
"""Pass the object to vtable calls that the EBOOT makes as this-calls.

Ghidra prints `(**(code **)(*p + 0xc))()` without the object, so the generator typed such slots
`void (*)(void)` and called `X->ptr_0->ptr_c()` (0x31e630). The original loads the vtable from the
object and calls with a0 = that object: `lw v1,0(a0); lw v0,12(v1); jalr v0`. psp-gcc may leave
the object in a0 by accident; x86-64 passes nothing.

A function qualifies when every vtable dispatch in its bytes (`lw F,off(V)` / `lw V,0(B)` feeding
a jalr or jr) is a this-call: a0 == B at the call (B is a0 and a0 is not written after the vtable
load, or `move a0,B` sits between the load and the call or in its delay slot). Then every
zero-argument vtable call in the rewrite (`X->ptr_0->ptr_N()`, raw or GT_LOAD_FN/GT_LOAD_P
spelled) becomes `...(X)`, and its slot typedef `(void)` becomes `(void *)` when no other call
uses it without that change. Mixed or unreadable dispatches are reported, never edited.

Usage: python3 -m tools.gen.vcall_this [--apply] [--files list.txt] [--report path.json]
"""
import argparse
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

from . import inputs as inp
from . import float_args as fa

ROOT = inp.ROOT
RAW = re.compile(r'(?P<obj>\w+(?:->\w+)*)->ptr_0->(?P<slot>ptr_[0-9a-f]+)\(\s*\)')
G1 = re.compile(r'GT_LOAD_FN\((?P<td>\w+),\s*GT_LOAD_P\((?P<vt>\w+),\s*(?P<obj>[^;\n]+?)->ptr_0\)->(?P<slot>ptr_[0-9a-f]+)\)\(\s*\)')
CALL_IN = re.compile(r'\b(?!GT_LOAD_P\b|GT_LOAD_FN\b|gt_ptr_from_u32\b|sizeof\b)[A-Za-z_]\w*\s*\(')


def dispatches(eboot, addr):
    """[(call index, this_call: bool|None)] for each vtable dispatch; None when unreadable."""
    ins, _ = eboot.insns(addr)
    out = []
    for k, (a, mn, ops) in enumerate(ins):
        if mn not in ('jalr', 'jr') or not ops or ops[-1] in ('ra',):
            continue
        f = ops[-1]
        fl = vl = None
        for j in range(k - 1, max(-1, k - 12), -1):
            m2, o2 = ins[j][1], ins[j][2]
            if m2.startswith('.'):
                break
            if fl is None and m2 == 'lw' and o2 and o2[0] == f:
                mo = re.fullmatch(r'(-?0x[0-9a-f]+|\d+)?\((\w+)\)', o2[1])
                if not mo:
                    break
                fl, vreg = j, mo.group(2)
                continue
            if fl is not None and m2 == 'lw' and o2 and o2[0] == vreg:
                mo = re.fullmatch(r'(0x0|0)?\((\w+)\)', o2[1])
                if mo:
                    vl, base = j, mo.group(2)
                break
        if fl is None or vl is None:
            continue                                   # not a vtable dispatch (plain function pointer)
        # the last write of a0 before the call (delay slot first) decides: `move a0,B`, the vtable
        # base itself loaded into a0, or no write at all while B is a0
        seq = ([k + 1] if k + 1 < len(ins) else []) + list(range(k - 1, max(-1, vl - 16), -1))
        verdict = None
        for j in seq:
            m2, o2 = ins[j][1], ins[j][2]
            if m2.startswith('.') or (m2 in eboot.CALLS and j != k):
                break
            if eboot._writes(m2, o2, 'a0'):
                verdict = (m2 == 'move' and o2[1:2] == [base]) or (base == 'a0' and j < vl)
                break
        else:
            verdict = base == 'a0'
        if verdict is None and base == 'a0':
            verdict = all(not eboot._writes(ins[j][1], ins[j][2], 'a0') for j in range(vl, k))
        out.append((k, verdict))
    return out


def check_file(rel, eboot, headers_of):
    path = os.path.join(ROOT, rel)
    text = open(path, errors='ignore').read()
    out = {'file': rel, 'edits': [], 'manual': [], '_text': None, '_typedefs': []}
    sites = [(m, 'raw') for m in RAW.finditer(text)] + [(m, 'g1') for m in G1.finditer(text)]
    if not sites:
        return out
    em = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]{8})', text[:400])
    if not em:
        return out
    d = dispatches(eboot, int(em.group(1), 16))
    if not d or any(t is not True for _, t in d):
        out['manual'].append('%d zero-argument vtable calls; dispatches %s'
                             % (len(sites), [t for _, t in d] or 'none found'))
        return out
    edits = []
    for m, kind in sites:
        obj = m.group('obj')
        if CALL_IN.search(obj) or obj.count('(') != obj.count(')'):
            out['manual'].append('object expression is not a plain load: %s' % obj[:80])
            return dict(out, edits=[], _text=None)
        rp = m.end() - 1
        edits.append((rp, rp, obj))
        if kind != 'g1':
            out['manual'].append('raw (untransformed) vtable call %s->ptr_0->%s(): slot typedef unknown'
                                 % (obj, m.group('slot')))
            return dict(out, edits=[], _text=None, _typedefs=[])
        out['edits'].append('%s->ptr_0->%s() -> (%s)' % (obj, m.group('slot'), obj))
        out['_typedefs'].append(m.group('td'))
    for a, b, new in sorted(edits, reverse=True):
        text = text[:a] + new + text[b:]
    out['_text'] = text
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--files')
    ap.add_argument('--report')
    args = ap.parse_args()
    eboot = fa.Eboot(inp.Inputs())
    files = ([l.split()[-1] for l in open(args.files) if l.strip()] if args.files
             else sorted(set(fa.canonical_rows().values())))
    with ThreadPoolExecutor(max_workers=8) as ex:
        reps = list(ex.map(lambda f: check_file(f, eboot, None), files))
    changed = [r for r in reps if r['_text'] is not None]
    widen = {}                                         # folder -> slot typedefs called with the object now
    for r in changed:
        widen.setdefault(os.path.dirname(r['file']), set()).update(r['_typedefs'])
    headers_changed = []
    for folder, tds in sorted(widen.items()):
        for h in sorted(f for f in os.listdir(os.path.join(ROOT, folder)) if f.endswith('.h')):
            hp = os.path.join(ROOT, folder, h)
            ht = open(hp, errors='ignore').read()
            new = ht
            for td in tds:
                new = re.sub(r'(typedef\s+[^;()]*?\(\*\s*' + re.escape(td) + r'\s*\)\s*)\(\s*void\s*\)', r'\1(void *)', new)
            if new != ht:
                headers_changed.append(os.path.relpath(hp, ROOT))
                if args.apply:
                    open(hp, 'w').write(new)
    if args.apply:
        for r in changed:
            open(os.path.join(ROOT, r['file']), 'w').write(r['_text'])
    for r in reps:
        r.pop('_text')
        r.pop('_typedefs')
    reps = [r for r in reps if r['edits'] or r['manual']]
    summ = {'files_checked': len(files), 'files_changed': len(changed), 'headers_changed': len(headers_changed),
            'edits': sum(len(r['edits']) for r in reps), 'manual': sum(len(r['manual']) for r in reps)}
    if args.report:
        json.dump({'summary': summ, 'files': reps}, open(args.report, 'w'), indent=1)
    print(json.dumps(summ))


if __name__ == '__main__':
    sys.exit(main())
