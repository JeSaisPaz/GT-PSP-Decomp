#!/usr/bin/env python3
"""Check that a caller parameter passed to a direct call is the one the EBOOT forwards.

Ghidra lists $f12.. parameters before the GPR ones, and the generator filled call arguments that
Ghidra omitted (`FUN_00173260()` where 0x173260 reads a0) by position. After float_params made the
first parameter the float, such calls pass the float's bits where the original forwards its a0
(0x1737e0: `FUN_00173260(value)`, value = gt_fpu_bits(value_float), the original passes a0 =
value2 untouched).

For every direct call `sym_XXXXXXXX(...)` in a canonical definition, the k-th call is matched to
the k-th `jal`/tail-call `j` to that address. An argument in integer position j (register aj) that is a bare
caller parameter, or a `u32 v = gt_fpu_bits(f)` alias of a float parameter, is checked: when aj is
untouched since entry within the call's basic block (float_args.Eboot.f_origin == 'param'), the
argument must be the caller's integer parameter j and is replaced when it is not. Calls whose count
does not match the jal sites, or whose register is not provably the incoming one, are not edited.

Usage: python3 -m tools.gen.forward_check [--apply] [--files list.txt] [--report path.json]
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
REGS = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
CALL_RE = re.compile(r'(?<![\w.>])([A-Za-z_]\w*_([0-9a-fA-F]{8}))\s*\(')
ALIAS_RE = re.compile(r'\bu32\s+(\w+)\s*=\s*gt_fpu_bits\(\s*(\w+)\s*\)\s*;')


def call_sites(eboot, caddr, addr):
    """Indices of `jal addr` and tail-call `j addr` in the caller, in address order."""
    ins, _ = eboot.insns(caddr)
    return [k for k, (a, mn, ops) in enumerate(ins)
            if mn in ('jal', 'j') and ops and ops[0].startswith('0x') and int(ops[0], 16) == addr]


def float_params_read(eboot, caddr):
    """$f12..$f19 the caller reads before writing them (linear scan): its float parameters."""
    ins, _ = eboot.insns(caddr)
    written, read = set(), set()
    for _, mn, ops in ins:
        dst = ops[0] if ops and eboot._writes(mn, ops, ops[0]) else None
        if mn == 'mtc1' and len(ops) > 1:
            dst = ops[1]
        for o in ops:
            for r in re.findall(r'\bf(1[2-9])\b', o):
                reg = 'f' + r
                if reg != dst and reg not in written:
                    read.add(reg)
        if dst:
            written.add(dst)
    return read


def view_params(headers, sym):
    for ht in headers:
        m = re.search(r'\b' + re.escape(sym) + r'\s*\(([^;{}()]*)\)\s*;', ht)
        if m:
            return fa.split_params(m.group(1))
    return None


def convert(name, have, want):
    if have == want or 'ptr' not in (have, want):
        return name
    return ('gt_ptr_from_u32(%s)' if want == 'ptr' else 'gt_u32_from_ptr(%s)') % name


def check_file(rel, eboot, headers_of):
    path = os.path.join(ROOT, rel)
    text = open(path, errors='ignore').read()
    out = {'file': rel, 'edits': [], 'manual': [], '_text': None}
    em = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]{8})', text[:400])
    blank = re.sub(r'/\*.*?\*/', lambda x: ' ' * len(x.group(0)), text, flags=re.S)
    dm = fa.DEF_RE.search(blank)
    if not em or not dm:
        return out
    caddr = int(em.group(1), 16)
    cparams = fa.split_params(dm.group(3))
    ints = [(fa.param_name(p, i), fa.param_class(p)) for i, p in enumerate(cparams) if fa.param_class(p) != 'float']
    int_index = {n: q for q, (n, _) in enumerate(ints)}
    floats = {fa.param_name(p, i) for i, p in enumerate(cparams) if fa.param_class(p) == 'float'}
    # a float parameter declared as an integer (0x3e4e28: `u32 value` holds $f12) shifts the integer
    # positions, so plain parameter swaps need the definition's floats to match what the bytes read
    floats_agree = len(float_params_read(eboot, caddr)) == len(floats)
    aliases = {a for a, f in ALIAS_RE.findall(blank) if f in floats}
    headers = headers_of(os.path.dirname(rel))
    cs = fa.comment_spans(text)
    edits = []
    for sym, hexaddr in sorted({(m.group(1), m.group(2)) for m in CALL_RE.finditer(blank[dm.end():])}):
        if sym.startswith('gt_'):
            continue
        calls = fa.find_calls(text, sym, cs)
        if not calls:
            continue
        addr = int(hexaddr, 16)
        vp = view_params(headers, sym)
        if vp is None:
            continue
        ks = call_sites(eboot, caddr, addr)
        if len(ks) != len(calls):
            if any(text[a:b] in int_index or text[a:b] in aliases
                   for _, lp, rp in calls for a, b in fa.split_args(text, lp, rp)):
                out['manual'].append('%s: %d EBOOT calls, %d rewrite calls' % (sym, len(ks), len(calls)))
            continue
        for k, (_, lp, rp) in zip(ks, calls):
            args = fa.split_args(text, lp, rp)
            j = -1
            for i, (a, b) in enumerate(args):
                pclass = fa.param_class(vp[i]) if i < len(vp) else 'int'
                if pclass == 'float':
                    continue
                j += 1
                if j >= len(REGS):
                    break
                arg = text[a:b]
                if arg not in int_index and arg not in aliases:
                    continue
                if int_index.get(arg) == j:
                    continue
                o = eboot.f_origin(caddr, k, REGS[j])
                if o[0] != 'param':
                    if arg in aliases:
                        out['manual'].append('%s arg %d: float bits %s, %s from %s' % (sym, i, arg, REGS[j], o[0]))
                    continue
                if j >= len(ints):
                    out['manual'].append('%s arg %d: %s is the incoming %s, caller has no such parameter'
                                         % (sym, i, REGS[j], REGS[j]))
                    continue
                if arg not in aliases and not floats_agree:
                    out['manual'].append('%s arg %d: %s where %s is the incoming %s, but the definition '
                                         'declares %d float parameters and the bytes read %d'
                                         % (sym, i, arg, REGS[j], REGS[j], len(floats),
                                            len(float_params_read(eboot, caddr))))
                    continue
                name, have = ints[j]
                new = convert(name, have, pclass)
                edits.append((a, b, new))
                out['edits'].append('%s arg %d: %s -> %s' % (sym, i, arg, new))
    for a, b, new in sorted(edits, reverse=True):
        text = text[:a] + new + text[b:]
    out['_text'] = text if edits else None
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--files', help='list of rewrite/... .c paths (default: every canonical file)')
    ap.add_argument('--report')
    args = ap.parse_args()
    eboot = fa.Eboot(inp.Inputs())
    if args.files:
        files = [l.split()[-1] for l in open(args.files) if l.strip()]
    else:
        files = sorted(set(fa.canonical_rows().values()))
    cache = {}

    def headers_of(d):
        if d not in cache:
            full = os.path.join(ROOT, d)
            cache[d] = [open(os.path.join(full, h), errors='ignore').read()
                        for h in sorted(os.listdir(full)) if h.endswith('.h')]
        return cache[d]

    with ThreadPoolExecutor(max_workers=8) as ex:
        reps = list(ex.map(lambda f: check_file(f, eboot, headers_of), files))
    changed = 0
    for r in reps:
        t = r.pop('_text')
        if t is not None:
            changed += 1
            if args.apply:
                open(os.path.join(ROOT, r['file']), 'w').write(t)
    reps = [r for r in reps if r['edits'] or r['manual']]
    summ = {'files_checked': len(files), 'files_changed': changed,
            'edits': sum(len(r['edits']) for r in reps), 'manual': sum(len(r['manual']) for r in reps)}
    if args.report:
        json.dump({'summary': summ, 'files': reps}, open(args.report, 'w'), indent=1)
    print(json.dumps(summ))


if __name__ == '__main__':
    sys.exit(main())
