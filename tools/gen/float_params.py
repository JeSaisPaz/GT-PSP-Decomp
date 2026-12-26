#!/usr/bin/env python3
"""Float parameters that the rewrites declare as integers.

Ghidra lists a function's $f12.. parameters before its GPR ones and prints the ones it cannot type
as `undefined4`, which the generators turned into u32. psp-gcc then passes such a value in a GPR,
and every later integer parameter arrives one register late: 0x62da4 reads its object from $a1
where the original reads $a0, and faults.

For a function whose original reads m float argument registers ($f12.. in argmask) while Ghidra's
first m parameters are not pointers, every prototype of the address takes `float` for those
parameters (definition, folder prototypes, callers' FUN_/gen_callee_ views), with integer code
kept on the same bits:

  void f(u32 value, Obj *o)          void f(float value_float, Obj *o)
  {                            ->    {
                                       u32 value = gt_fpu_bits(value_float);
  g(value, o);                       g(gt_fpu_from_bits(value), o);      <- g's view takes float

A call argument that already has type float is passed as it is (the old u32 view converted it
numerically). Files whose edits do not compile keep their old text and are reported, and so do callers
whose own $f12.. are live-in but which declare no float parameter (`forwards_live_float`): wrapping one
of their integers would replace the float they forward.

Usage: python3 -m tools.gen.float_params [--apply] [--band lo:hi] [--addrs file] [--report path.json]
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

from . import inputs as inp
from . import subword_args as sw

ROOT = inp.ROOT
PSPGCC = os.environ.get('PSPGCC', os.path.expanduser('~/pspdev/bin/psp-gcc'))
INTS = {'u32', 's32', 'int', 'unsigned', 'unsigned int', 'uint', 'u16', 's16', 'u8', 's8', 'undefined4'}
FPU_INCLUDE = '#include "../include/gt_fpu.h"\n'
FLOAT_EXPR = re.compile(r'^(?:[-+]?(?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?[fF]?|[-+]?\d+[eE][-+]?\d+[fF]?'
                        r'|(?:GenBitsF32|gt_fpu_from_bits|gt_fpu_\w+)\s*\(.*\)|\(\s*float\s*\).*)$', re.S)


INT_CONST = re.compile(r'^\(?\s*(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\s*\)?$')


def forwards_live_float(text, addr, inputs):
    """True when the function at `addr` reads float argument registers but its definition in `text`
    declares no float parameter. Its $f12.. are live-in, so no integer it passes holds that float's bits:
    `j callee` thunks such as 0x1c04a8 and 0x21fa3c, or 0x114cdc, which forwards $f12 to 0x103a44."""
    if not float_arg_count(inputs, addr):
        return False
    name = sw.definition_name(text, addr)
    d = sw.find_definition(text, name) if name else None
    if not d:
        return False
    plist = text[d[0] + 1:d[1] - 1].strip()
    params = [] if plist in ('', 'void') else sw._split_params(plist)
    return not any(_ptype(p) == 'float' for p in params)


def float_arg_count(inputs, addr):
    """m when the original reads $f12..$f(11+m) as arguments (contiguous argmask bits), else 0."""
    m = inputs.argmask_for(addr)
    if not m:
        return 0
    fl = (m >> 8) & 0xff
    return fl.bit_length() if fl and fl == (1 << fl.bit_length()) - 1 else 0


def ghidra_params(inputs, addr):
    p = inputs.decomp_file.get(addr)
    if not p:
        return None
    t = open(p, errors='replace').read()
    m = re.search(r'^\w[^\n]*?\b\w+\s*\(([^)]*)\)\s*$', t, re.M)
    if not m:
        return None
    return [] if m.group(1).strip() in ('', 'void') else [x.strip() for x in m.group(1).split(',')]


def _ptype(prm):
    return re.sub(r'\s+', ' ', sw._base_type(sw._param_type_name(prm)[0]))


def plan(inputs, lo, hi, only=None):
    """[(addr, rel, name, m, {index: int type})] of definitions to retype, and skipped reasons."""
    out, skipped = [], []
    for a, rel in sw.canonical_rows(lo, hi):
        if only is not None and a not in only:
            continue
        m = float_arg_count(inputs, a)
        if not m:
            continue
        text = open(os.path.join(ROOT, rel), errors='replace').read()
        name = sw.definition_name(text, a)
        d = sw.find_definition(text, name) if name else None
        if not d:
            skipped.append((a, rel, 'no definition'))
            continue
        plist = text[d[0] + 1:d[1] - 1].strip()
        params = [] if plist in ('', 'void') else sw._split_params(plist)
        gp = ghidra_params(inputs, a)
        if gp is None or len(gp) < m or any('*' in x for x in gp[:m]):
            skipped.append((a, rel, 'Ghidra parameters %s' % gp))
            continue
        if len(params) != len(gp):
            skipped.append((a, rel, 'parameter count %d vs Ghidra %d' % (len(params), len(gp))))
            continue
        floats = [i for i, p in enumerate(params) if _ptype(p) == 'float']
        if len(floats) >= m and not any(re.fullmatch(r'float\s+\w+_float', params[i].strip()) for i in floats):
            continue                                   # already declares its floats (any order is the same ABI)
        retype, bad = {}, None
        for i in range(m):
            t = _ptype(params[i])
            if t == 'float':
                continue
            if t not in INTS or not sw._param_type_name(params[i])[1]:
                bad = params[i]
                break
            retype[i] = t
        if bad:
            skipped.append((a, rel, 'parameter %r' % bad))
            continue
        if retype or any(re.fullmatch(r'float\s+\w+_float', p.strip()) for p in params[:m]):
            out.append((a, rel, name, m, retype))       # retype {}: an earlier run; views still follow
    return out, skipped


def _calls(text, name):
    """(index of '(', index past ')') of every call of `name` (not prototypes or definitions)."""
    decl = {lp for lp, _ in sw.find_declarations(text, name)}
    d = sw.find_definition(text, name)
    if d:
        decl.add(d[0])
    out = []
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
        lp = m.end() - 1
        if lp in decl:
            continue
        rp = sw._match_paren(text, lp)
        if rp:
            out.append((lp, rp))
    return out


def _function_at(text, pos):
    """Text of the function body containing pos (for local declarations)."""
    start = text.rfind('\n{', 0, pos)
    head = text.rfind('\n', 0, max(start, 0)) if start >= 0 else 0
    return text[max(head, 0):pos]


def is_float_expr(arg, scope):
    a = arg.strip()
    while a.startswith('(') and sw._match_paren(a, 0) == len(a):
        a = a[1:-1].strip()
    if FLOAT_EXPR.match(a):
        return True
    if re.fullmatch(r'[A-Za-z_]\w*', a):
        return bool(re.search(r'\bfloat\s+(?:[A-Za-z_]\w*\s*(?:=[^,;]*)?,\s*)*%s\b' % re.escape(a), scope))
    return bool(re.search(r'(?:->|\.)\s*(?:f32_[0-9a-fA-F]+|float_\w+|fvalue\w*)\s*$', a))


def edit_definition(text, name, retype):
    d = sw.find_definition(text, name)
    lp, rp, lb = d
    params = sw._split_params(text[lp + 1:rp - 1])
    new, lines = {}, []
    for i, t in sorted(retype.items()):
        nm = sw._param_type_name(params[i])[1]
        new[i] = 'float %s_float' % nm
        conv = 'gt_fpu_bits(%s_float)' % nm
        lines.append('%s %s = %s;' % (t, nm, conv if t == 'u32' else '(%s) %s' % (t, conv)))
    body = text[lb + 1:]
    ind = re.match(r'\n([ \t]+)\S', body)
    ind = ind.group(1) if ind else '  '
    text = text[:lb + 1] + ''.join('\n' + ind + ln for ln in lines) + text[lb + 1:]
    return sw._replace_params(text, lp, rp, new)


def view_retype(params, m):
    """{index: new text} when a prototype lists Ghidra's m float parameters first as integers, else None.

    A prototype that already declares m floats, or whose first m parameters include a pointer, keeps its
    own (ABI-equivalent or unknown) order."""
    if len(params) < m or params == ['']:
        return None
    types = [_ptype(p) for p in params]
    if sum(t == 'float' for t in types) >= m or any(t not in INTS and t != 'float' for t in types[:m]):
        return None
    new = {}
    for i in range(m):
        if types[i] in INTS:
            nm = sw._param_type_name(params[i])[1]
            new[i] = 'float %s' % nm if nm else 'float'
    return new or None


def views_to_retype(texts, names, m):
    """The subset of `names` whose prototypes among `texts` (one folder) all list the floats first."""
    out = set()
    for name in names:
        decls = [sw._split_params(t[lp + 1:rp - 1]) for t in texts for lp, rp in sw.find_declarations(t, name)]
        if decls and all(view_retype(p, m) is not None for p in decls):
            out.add(name)
    return out


def edit_views(text, names, m):
    """Retype the float parameters of every prototype of `names` and wrap their call arguments.

    Returns (text, edits, non-constant arguments wrapped)."""
    n, wrapped = 0, []
    for name in names:
        for lp, rp in reversed(sw.find_declarations(text, name)):
            new = view_retype(sw._split_params(text[lp + 1:rp - 1]), m)
            if new:
                text = sw._replace_params(text, lp, rp, new)
                n += 1
        for lp, rp in reversed(_calls(text, name)):
            args = sw._split_params(text[lp + 1:rp - 1])
            if len(args) < m or args == ['']:
                continue
            scope = _function_at(text, lp)
            new = {i: 'gt_fpu_from_bits(%s)' % args[i] for i in range(m)
                   if not is_float_expr(args[i], scope) and not args[i].startswith('gt_fpu_from_bits(')}
            if new:
                wrapped += [args[i] for i in new if not INT_CONST.match(args[i].strip())]
                text = sw._replace_params(text, lp, rp, new)
                n += 1
    return text, n, wrapped


def ensure_fpu_include(text, header_texts):
    if 'gt_fpu.h' in text or any('gt_fpu.h' in h for h in header_texts):
        return text
    m = re.search(r'^#include[^\n]*\n', text, re.M)
    return text[:m.end()] + FPU_INCLUDE + text[m.end():] if m else FPU_INCLUDE + text


def compiles(path, text):
    """psp-gcc and gcc -m64 accept `text` in place of `path` (check.sh flags)."""
    d = os.path.dirname(path)
    with tempfile.NamedTemporaryFile('w', suffix='.c', dir=d, delete=False, prefix='.fp_') as f:
        f.write(text)
        tmp = f.name
    try:
        protos = ['-Wstrict-prototypes', '-Wmissing-prototypes', '-Wold-style-definition']
        inc = ['-I' + os.path.join(ROOT, 'rewrite', 'include')]
        r1 = subprocess.run([PSPGCC, '-std=gnu89', '-O2', '-G0', '-fno-strict-aliasing', '-Wall', '-Wextra', *protos,
                             '-Werror', *inc, '-fsyntax-only', tmp], capture_output=True, text=True)
        r2 = subprocess.run(['gcc', '-m64', '-std=gnu89', '-O2', '-fno-strict-aliasing', '-Wall', '-Wextra', *protos,
                             '-Werror', *inc, '-fsyntax-only', tmp], capture_output=True, text=True)
        # a float argument wrapped as bits converts numerically: never keep that
        r3 = subprocess.run([PSPGCC, '-std=gnu89', '-O2', '-G0', '-Wfloat-conversion', *inc, '-fsyntax-only', tmp],
                            capture_output=True, text=True)
        wraps = [l for l in r3.stderr.splitlines() if 'float-conversion' in l and 'gt_fpu_from_bits' in l]
        errs = [l for l in (r1.stderr + r2.stderr).splitlines() if 'error' in l]
        return r1.returncode == 0 and r2.returncode == 0, '\n'.join(errs[:6]), wraps
    finally:
        os.unlink(tmp)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--band', default='0:0x240000')
    ap.add_argument('--addrs')
    ap.add_argument('--report')
    ap.add_argument('--jobs', type=int, default=4)
    args = ap.parse_args()
    lo, hi = (int(x, 0) for x in args.band.split(':'))
    only = None
    if args.addrs:
        only = {int(l.split()[0], 16) for l in open(args.addrs) if l.strip() and not l.startswith('#')}
    inputs = inp.Inputs()
    todo, skipped = plan(inputs, lo, hi, only)
    alias = {}
    r = subprocess.run(['grep', '-rhE', '--include=*.h', r'^\s*#\s*define\s+\w+\s+\w+\s*$',
                        os.path.join(ROOT, 'rewrite')], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        a, b = line.split()[-2:]
        alias.setdefault(a, set()).add(b)
        alias.setdefault(b, set()).add(a)
    by_addr = {a: (rel, name, m, rt) for a, rel, name, m, rt in todo}
    names = {}                                        # view name -> addr
    for a, (rel, name, m, rt) in by_addr.items():
        stack = [name]
        while stack:
            x = stack.pop()
            if x not in names:
                names[x] = a
                stack.extend(alias.get(x, ()))
    if by_addr:
        pat = r'\b[A-Za-z_]\w*_(%s)\s*\(' % '|'.join('%08x' % a for a in sorted(by_addr))
        r = subprocess.run(['grep', '-rhoE', '--include=*.c', '--include=*.h', pat, os.path.join(ROOT, 'rewrite')],
                           capture_output=True, text=True)
        for x in set(r.stdout.split('\n')):
            mm = re.match(r'(\w+_([0-9a-f]{8}))\s*\($', x.strip())
            if mm:
                names.setdefault(mm.group(1), int(mm.group(2), 16))
    files = []
    if names:
        r = subprocess.run(['grep', '-rlwF', '--include=*.c', '--include=*.h', '-f', '/dev/stdin',
                            os.path.join(ROOT, 'rewrite')], input='\n'.join(sorted(names)) + '\n',
                           capture_output=True, text=True)
        files = sorted(f for f in r.stdout.split() if not os.path.basename(f).startswith('.fp_'))
    defs = {os.path.join(ROOT, rel): (name, rt) for a, (rel, name, m, rt) in by_addr.items()}
    def_names = {name for rel, name, m, rt in by_addr.values()}
    # decide per folder: a view is retyped (and its calls wrapped) only where all its prototypes in the
    # folder list Ghidra's float parameters first
    folder_files = {}
    for f in files:
        folder_files.setdefault(os.path.dirname(f), []).append(f)
    texts = {f: open(f, errors='replace').read() for f in files}
    chosen, view_skips = {}, []
    for d, fs in folder_files.items():
        present, stale = set(), set()
        for f in fs:
            found = set(re.findall(r'\b\w+\b', texts[f])) & set(names)
            present |= found
            if f not in defs:     # a non-canonical copy of a definition keeps its folder's prototypes
                stale |= {x for x in found if sw.find_definition(texts[f], x)}
        present -= stale
        ok = set()
        for a in {names[x] for x in present}:
            cand = {x for x in present if names[x] == a}
            ok |= views_to_retype([texts[f] for f in fs], cand, by_addr[a][2])
            view_skips += [(os.path.relpath(d, ROOT), x) for x in cand - ok if x not in def_names]
        chosen[d] = ok
    inc_dirs = [os.path.join(ROOT, 'rewrite', 'include')]

    def chosen_for(f):
        """Views retyped for a file: its folder's, plus those of headers it includes from elsewhere."""
        out = set(chosen.get(os.path.dirname(f), ()))
        for inc in re.findall(r'^\s*#\s*include\s+"([^"]+)"', texts[f], re.M):
            for base in [os.path.dirname(f)] + inc_dirs:
                h = os.path.normpath(os.path.join(base, inc))
                if os.path.exists(h):
                    out |= chosen.get(os.path.dirname(h), set())
                    break
        return out

    new_text, live_float = {}, []
    for f in files:
        text = texts[f]
        orig = text
        if f in defs and defs[f][1]:
            text = edit_definition(text, *defs[f])
        present = set(re.findall(r'\b\w+\b', text)) & chosen_for(f)
        wrapped = []
        for a in sorted({names[x] for x in present}):
            text, _, w = edit_views(text, sorted(x for x in present if names[x] == a), by_addr[a][2])
            wrapped += w
        own = re.search(r'GT PSP EBOOT 0x([0-9a-fA-F]{8})', text) if f.endswith('.c') else None
        if wrapped and own and forwards_live_float(text, int(own.group(1), 16), inputs):
            live_float.append((f, wrapped))
            continue                                  # keeps its old text; reported
        if text != orig:
            new_text[f] = (orig, text)
    # .c files: include gt_fpu.h when they now use it; headers are checked through their .c files
    hdr_cache = {}

    def folder_headers(f):
        d = os.path.dirname(f)
        if d not in hdr_cache:
            hdr_cache[d] = [new_text.get(h, (None, open(h, errors='replace').read()))[1]
                            for h in glob.glob(os.path.join(d, '*.h'))]
        return hdr_cache[d]

    for f, (o, t) in list(new_text.items()):
        if f.endswith('.c') and 'gt_fpu_' in t:
            new_text[f] = (o, ensure_fpu_include(t, folder_headers(f)))
    # compile every .c file of a folder whose header changed, and every changed .c file
    check = {f for f in new_text if f.endswith('.c')}
    for f in new_text:
        if f.endswith('.h'):
            check.update(glob.glob(os.path.join(os.path.dirname(f), '*.c')))
    canon = {os.path.join(ROOT, rel) for _, rel in sw.canonical_rows(0, 1 << 32)}
    check = sorted(f for f in check if f in canon or f in new_text)
    # headers must be in place for the probe: write them to the tree, restore on failure/dry-run
    hdr = {f: v for f, v in new_text.items() if f.endswith('.h')}
    for f, (o, t) in hdr.items():
        open(f, 'w').write(t)
    try:
        def probe(f):
            t = new_text[f][1] if f in new_text else open(f, errors='replace').read()
            ok, err, wraps = compiles(f, t)
            return f, ok, err, wraps
        with ThreadPoolExecutor(max_workers=max(1, min(args.jobs, 4))) as ex:
            res = list(ex.map(probe, check))
    finally:
        if not args.apply:
            for f, (o, t) in hdr.items():
                open(f, 'w').write(o)
    failed = [(f, err) for f, ok, err, _ in res if not ok]
    wrapped_float = [(f, w) for f, ok, _, ws in res for w in ws]
    if args.apply:
        for f, (o, t) in new_text.items():
            if f.endswith('.c'):
                open(f, 'w').write(t)
    rep = {'summary': {'definitions': len(by_addr), 'views': len(names), 'files_written': len(new_text),
                       'compile_failures': len(failed), 'float_args_wrapped': len(wrapped_float),
                       'live_float_callers': len(live_float), 'applied': bool(args.apply)},
           'definitions': [{'addr': '0x%08x' % a, 'file': rel, 'name': nm, 'floats': m,
                            'retyped': {str(i): t for i, t in rt.items()}} for a, (rel, nm, m, rt) in sorted(by_addr.items())],
           'skipped': [{'addr': '0x%08x' % a, 'file': rel, 'why': why} for a, rel, why in skipped],
           'views_kept': [{'folder': d, 'name': x} for d, x in sorted(set(view_skips))],
           'compile_failures': [{'file': os.path.relpath(f, ROOT), 'stderr': e} for f, e in failed],
           'float_args_wrapped': [{'file': os.path.relpath(f, ROOT), 'warning': w} for f, w in wrapped_float],
           'live_float_callers': [{'file': os.path.relpath(f, ROOT), 'args': w} for f, w in live_float],
           'files': sorted(os.path.relpath(f, ROOT) for f in new_text)}
    if args.report:
        json.dump(rep, open(args.report, 'w'), indent=1)
    print(json.dumps(rep['summary']))


if __name__ == '__main__':
    sys.exit(main())
