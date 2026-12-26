#!/usr/bin/env python3
"""Pass the arguments a caller forwards unchanged from its own parameters.

Ghidra printed many calls with the callee's signature of the time, so generated folder views list
fewer integer parameters than the canonical definition has and than the EBOOT callee reads
(argmask): `FUN_00294674(void *object)` for `adhoc_as_class_00294674(void *out_slot, void
*source_slot)`. Where the original caller leaves that argument register untouched since its entry,
it forwards its own incoming parameter (0x296a30 passes its a1 to 0x294674); psp-gcc passes
whatever the register holds and x86-64 passes nothing.

For a view with fewer integer parameters than the canonical definition, every call in the folder
is checked against its EBOOT `jal` (k-th call to k-th jal): each missing register must hold the
caller's incoming register of the same number, and the caller's definition must have that
parameter. Then the view gets the canonical's extra parameters (pointers as void *) and every call
passes those caller parameters (gt_ptr_from_u32 / gt_u32_from_ptr when one side is a pointer and
the other a u32). A view with any call that does not settle is left unchanged and reported.

Usage: python3 -m tools.gen.passthru_args [--apply] [--band lo:hi] [--folders a,b] [--exclude a,b] [--report path.json]
"""
import argparse
import glob
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

from . import inputs as inp
from . import float_args as fa

ROOT = inp.ROOT
REGS = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
VIEW_RE = (r'^(?P<pre>[ \t]*(?:extern[ \t]+)?)(?P<ret>[A-Za-z_][\w \t]*?[\s\*]+)(?P<sym>[A-Za-z_]\w*_(?P<addr>[0-9a-fA-F]{8}))'
           r'\s*\((?P<params>[^;{}()]*)\)(?P<post>\s*;)')


def canonical_params(path):
    text = re.sub(r'/\*.*?\*/', '', open(os.path.join(ROOT, path), errors='ignore').read(), flags=re.S)
    m = fa.DEF_RE.search(text)
    return fa.split_params(m.group(3)) if m else None


def int_params(params):
    return [p for p in params if fa.param_class(p) != 'float']


def view_type(p):
    """The view's spelling of a canonical parameter: pointers become void *, scalars keep their type."""
    if fa.param_class(p) == 'ptr':
        return 'void *'
    t = re.sub(r'\s*\b[A-Za-z_]\w*\s*$', '', p).strip() or p
    return t if re.fullmatch(r'(?:const\s+)?(?:u8|s8|u16|s16|u32|s32|int|unsigned(?: int)?)', t) else 'u32'


def process_folder(name, eboot, canon_rows, band):
    fdir = os.path.join(ROOT, 'rewrite', name)
    headers = {h: open(h).read() for h in sorted(glob.glob(os.path.join(fdir, '*.h')))}
    cfiles = sorted(glob.glob(os.path.join(fdir, '*.c')))
    texts = {c: open(c, errors='ignore').read() for c in cfiles}
    rep = {'folder': name, 'views': [], 'manual': []}
    new_h = dict(headers)
    new_c = dict(texts)
    for h, ht in headers.items():
        cs = fa.comment_spans(ht)
        for m in re.finditer(VIEW_RE, ht, re.M):
            if fa.in_spans(m.start('sym'), cs):
                continue
            addr = int(m.group('addr'), 16)
            sym = m.group('sym')
            cpath = canon_rows.get(addr)
            if not cpath or cpath.startswith('rewrite/%s/' % name):
                continue
            cp = canonical_params(cpath)
            am = eboot.inputs.argmask_for(addr)
            if cp is None or am in (None, 0xffff):
                continue
            old = fa.split_params(m.group('params'))
            if any(fa.param_class(p) == 'float' for p in old + cp):
                continue                                   # float slots: float_args/float_params
            nold, ncan = len(int_params(old)), len(int_params(cp))
            if ncan <= nold or not all((am >> r) & 1 for r in range(nold, ncan)):
                continue
            extra = cp[nold:ncan]
            plan, why = {}, None
            for c, t in texts.items():
                calls = fa.find_calls(t, sym)
                if not calls:
                    continue
                em = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]{8})', t[:400])
                dm = fa.DEF_RE.search(re.sub(r'/\*.*?\*/', lambda x: ' ' * len(x.group(0)), t, flags=re.S))
                if not em or not dm:
                    why = '%s: no EBOOT address or definition' % os.path.basename(c)
                    break
                caddr = int(em.group(1), 16)
                if not band[0] <= caddr < band[1]:
                    why = '%s: caller outside the band' % os.path.basename(c)
                    break
                ks = eboot.jal_sites(caddr, addr)
                if len(ks) != len(calls):
                    why = '%s: %d EBOOT calls, %d rewrite calls' % (os.path.basename(c), len(ks), len(calls))
                    break
                cparams = int_params(fa.split_params(dm.group(3)))
                edits = []
                for k, (start, lp, rp) in zip(ks, calls):
                    args = fa.split_args(t, lp, rp)
                    if len(args) != nold:
                        why = '%s: call with %d arguments' % (os.path.basename(c), len(args))
                        break
                    add = []
                    for i in range(nold, ncan):
                        o = eboot.f_origin(caddr, k, REGS[i])
                        if o[0] != 'param' or i >= len(cparams):
                            why = '%s: %s at the call comes from %s' % (os.path.basename(c), REGS[i], o[0])
                            break
                        pn = fa.param_name(cparams[i], i)
                        cc, vc = fa.param_class(cparams[i]), fa.param_class(cp[i])
                        if cc == vc:
                            add.append(pn)
                        elif vc == 'ptr':
                            add.append('gt_ptr_from_u32(%s)' % pn)
                        else:
                            add.append('gt_u32_from_ptr(%s)' % pn)
                    if why:
                        break
                    edits.append((rp, (', ' if nold else '') + ', '.join(add)))
                if why:
                    break
                plan[c] = edits
            info = {'header': os.path.relpath(h, ROOT), 'symbol': sym, 'old': m.group(0).strip(),
                    'files': sorted(os.path.basename(c) for c in plan)}
            if why or not plan:
                info['status'] = 'manual' if why else 'no-calls'
                if why:
                    info['why'] = why
                    rep['manual'].append('%s %s: %s' % (name, sym, why))
                rep['views'].append(info)
                continue
            names = {fa.param_name(p, i) for i, p in enumerate(old)}
            params = list(old)
            for j, p in enumerate(extra):
                nm = fa.param_name(p, nold + j)
                nm = nm if nm not in names else '%s_%d' % (nm, nold + j)
                names.add(nm)
                vt = view_type(p)
                params.append(vt + ('' if vt.endswith('*') else ' ') + nm)
            newdecl = '%s%s%s(%s)%s' % (m.group('pre'), m.group('ret'), sym, ', '.join(params), m.group('post'))
            new_h[h] = new_h[h].replace(m.group(0), newdecl, 1)
            for c, edits in plan.items():
                t = texts[c]                               # positions were taken on this text
                for rp, add in sorted(edits, reverse=True):
                    t = t[:rp] + add + t[rp:]
                new_c[c] = texts[c] = t
            info['status'] = 'converted'
            info['new'] = newdecl.strip()
            rep['views'].append(info)
    rep['_h'] = {h: t for h, t in new_h.items() if t != headers[h]}
    rep['_c'] = {c: t for c, t in new_c.items() if t != open(c, errors='ignore').read()}
    return rep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--band', default='0x240000:0x480000')
    ap.add_argument('--folders')
    ap.add_argument('--exclude', default='', help='folders left alone (owned elsewhere)')
    ap.add_argument('--report')
    args = ap.parse_args()
    band = tuple(int(x, 0) for x in args.band.split(':'))
    inputs = inp.Inputs()
    eboot = fa.Eboot(inputs)
    rows = fa.canonical_rows()
    folders = args.folders.split(',') if args.folders else sorted({p.split('/')[1] for p in rows.values()})
    folders = [f for f in folders if f not in args.exclude.split(',')]
    with ThreadPoolExecutor(max_workers=4) as ex:
        reps = list(ex.map(lambda f: process_folder(f, eboot, rows, band), folders))
    reps = [r for r in reps if r['views']]
    for r in reps:
        r['applied'] = bool(args.apply and (r['_h'] or r['_c']))
        if r['applied']:
            for p, t in list(r['_h'].items()) + list(r['_c'].items()):
                open(p, 'w').write(t)
        r['headers_changed'] = sorted(os.path.relpath(p, ROOT) for p in r.pop('_h'))
        r['files_changed'] = sorted(os.path.relpath(p, ROOT) for p in r.pop('_c'))
    summ = {'views_converted': sum(1 for r in reps for v in r['views'] if v['status'] == 'converted'),
            'views_manual': sum(1 for r in reps for v in r['views'] if v['status'] == 'manual'),
            'files_changed': sum(len(r['files_changed']) for r in reps)}
    if args.report:
        json.dump({'summary': summ, 'folders': reps}, open(args.report, 'w'), indent=1)
    print(json.dumps(summ))


if __name__ == '__main__':
    sys.exit(main())
