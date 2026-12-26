#!/usr/bin/env python3
"""Retype float globals declared as integers in the canonical rewrite folders.

fieldtypes.float_global_addrs() lists the EBOOT addresses the original reads and writes only as
floats (lwc1/swc1, VFPU), never through a GPR. A folder header that declares such a symbol
`extern u32` / `extern s32` makes psp-gcc convert its bit pattern numerically wherever the rewrite
uses it as a float (fvalue * gen_data_x). The header declaration becomes `extern float`, and every
use in the folder's .c files is adapted:

  GenBitsF32(sym) / GenBitsF32((u32) sym) / (float) sym      -> sym        (a float read)
  a use in integer context (bits moved or compared as u32)    -> gt_fpu_bits(sym)
  sym = <integer expression>                                  -> sym = GenBitsF32(<expression>)

A bare use counts as a float read when dropping gt_fpu_bits() adds no conversion warning
(-Wconversion -Wfloat-conversion -Wdouble-promotion) and does not compare the value with a nonzero
integer literal. psp-gcc folds gt_fpu_bits(sym) into the same `lw`, so a file whose uses all keep
integer context compiles byte-identically; the tool checks that by comparing objects.

Usage: python3 -m tools.gen.float_globals [--apply] [--folders a,b] [--report path.json]
"""
import argparse
import glob
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

from . import fieldtypes
from . import inputs as inp

ROOT = inp.ROOT
PSPGCC = os.environ.get('PSPGCC', os.path.expanduser('~/pspdev/bin/psp-gcc'))
OBJDUMP = PSPGCC[:-3] + 'objdump'
INT_TYPES = ('u32', 's32')
DECL_RE = re.compile(r'^(?P<pre>[ \t]*extern[ \t]+)(?P<ty>u32|s32)(?P<mid>[ \t]+)'
                     r'(?P<sym>[A-Za-z_]\w*_(?P<addr>[0-9a-fA-F]{8}))(?P<post>[ \t]*;)', re.M)
PROBE = ['-Wconversion', '-Wfloat-conversion', '-Wdouble-promotion', '-Werror=implicit-function-declaration']
FPU_INCLUDE = '#include "../include/gt_fpu.h"\n'
WARN_RE = re.compile(r':(\d+):\d+: warning: (.*\[-W(?:float-conversion|conversion|double-promotion)\])')


def canonical_folders():
    out = set()
    for line in open(os.path.join(ROOT, 'config', 'link_manifest.tsv')):
        if line.startswith('#'):
            continue
        p = line.rstrip('\n').split('\t')
        if len(p) > 1 and p[1].startswith('rewrite/'):
            out.add(p[1].split('/')[1])
    return sorted(out)


def sibcall_addrs():
    out = set()
    for line in open(os.path.join(ROOT, 'config', 'sibcall_functions.txt')):
        tok = line.split('#', 1)[0].strip()
        if tok:
            out.add(int(tok, 16))
    return out


def compile_flags(path, text, sib):
    """check.sh's psp-gcc flags for this file (stack and sibling-call opt-outs included)."""
    f = ['-std=gnu89', '-O2', '-G0', '-fno-strict-aliasing']
    if 'gt-stack8:' not in text:
        f.append('-mpreferred-stack-boundary=4')
    m = re.search(r'EBOOT +(?:0x)?([0-9a-fA-F]{8})', text)
    if not (m and int(m.group(1), 16) in sib):
        f.append('-fno-optimize-sibling-calls')
    return f + ['-I' + os.path.join(ROOT, 'rewrite', 'include')]


def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True)


def probe(cfile, incdir):
    """(compiles, {line: [conversion warnings]}) for a file with the folder copy at incdir."""
    r = run([PSPGCC, '-std=gnu89', '-O2', '-G0', '-fno-strict-aliasing', '-fsyntax-only'] + PROBE +
            ['-I' + incdir, '-I' + os.path.join(ROOT, 'rewrite', 'include'), cfile])
    ok = r.returncode == 0
    warns = {}
    for m in WARN_RE.finditer(r.stderr):
        warns.setdefault(int(m.group(1)), []).append(re.sub(r"'[^']*'", 'T', m.group(2)))
    return ok, warns


def objdump(cfile, incdir, flags, out):
    r = run([PSPGCC] + flags + ['-I' + incdir, '-c', cfile, '-o', out])
    if r.returncode != 0:
        return None
    d = run([OBJDUMP, '-d', '-r', out]).stdout
    return '\n'.join(d.splitlines()[2:])


def _expr_end(text, i):
    """End of the assignment expression starting at i: ';', ',' or an unmatched ')' at depth 0."""
    depth = 0
    for k in range(i, len(text)):
        ch = text[k]
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            if depth == 0:
                return k
            depth -= 1
        elif ch in ';,' and depth == 0:
            return k
    return len(text)


def _matching_paren(text, i):
    depth = 0
    for k in range(i, len(text)):
        if text[k] == '(':
            depth += 1
        elif text[k] == ')':
            depth -= 1
            if depth == 0:
                return k
    return -1


def wrap_all(text, alt, from_bits, info=None):
    """Every use in integer context: reads -> gt_fpu_bits(sym), `sym = e` -> `sym = from_bits(e)`,
    `&sym` -> `((u32 *) &sym)`. With the float declaration this is exactly the u32 program."""
    occ = re.compile(r'(?<![\w.>@])(' + alt + r')\b')     # '@FR@sym' marks a float read already decided
    comments = [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/|//[^\n]*', text, re.S)]
    stores = []
    out, pos = [], 0
    for m in occ.finditer(text):
        s, e = m.start(1), m.end(1)
        if any(a <= s < b for a, b in comments):
            continue
        pre = text[:s].rstrip()
        if pre.endswith('&') and not pre.endswith('&&') and not re.search(r'[\w)\]]\s*&$', pre):
            amp = len(pre) - 1
            out.append(text[pos:amp])
            out.append('((u32 *) &' + text[s:e] + ')')
            pos = e
            if info is not None:
                info['notes'].append('address use kept as u32 *: line %d' % (text.count('\n', 0, s) + 1))
            continue
        if re.match(r'\s*=(?!=)', text[e:]):
            stores.append(len(''.join(out)) + (s - pos) + (e - s))   # position after `sym` in the new text
            continue
        if info is not None and (re.match(r'\s*(\+|-|\*|/|\||&|\^|<<|>>|%)=', text[e:]) or
                                 re.match(r'\s*(\+\+|--)', text[e:]) or re.search(r'(\+\+|--)\s*$', text[:s])):
            info['notes'].append('compound assignment: line %d' % (text.count('\n', 0, s) + 1))
        out.append(text[pos:s])
        out.append('gt_fpu_bits(' + text[s:e] + ')')
        pos = e
    out.append(text[pos:])
    text = ''.join(out)
    # stores, last first so earlier positions stay valid
    for p in sorted(stores, reverse=True):
        am = re.match(r'\s*=', text[p:])
        rs = p + am.end()
        end = _expr_end(text, rs)
        expr = text[rs:end]
        lead = len(expr) - len(expr.lstrip())
        body = expr[lead:].rstrip()
        cm = re.fullmatch(r'gt_fpu_bits\((' + alt + r')\)', body)
        # a copy between two retyped globals stays a plain (bit-exact) float copy
        new = cm.group(1) if cm else from_bits + '(' + body + ')'
        text = text[:rs] + expr[:lead] + new + expr[len(expr.rstrip()):] + text[end:]
    return text


def _norm(dis):
    """objdump text with addresses/encodings dropped and the data register of word loads/stores
    collapsed: lw/sw and lwc1/swc1 moving the same word compare equal (Allegrex FPU word moves are
    bit-exact)."""
    out = []
    for line in dis.splitlines():
        m = re.match(r'\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(\S+)\s*(.*)$', line)
        if m:
            mn, ops = m.group(1), m.group(2)
            if mn in ('lw', 'lwc1', 'sw', 'swc1'):
                mn = 'L' if mn[0] == 'l' else 'S'
                ops = re.sub(r'^[^,]+,', 'R,', ops)
            out.append(mn + ' ' + ops)
            continue
        m = re.match(r'\s*[0-9a-f]+:\s+(R_MIPS_\S+\s+\S+)', line)
        out.append(m.group(1) if m else line.strip())
    return out


def same_code(a, b):
    return a is not None and b is not None and (a == b or _norm(a) == _norm(b))


def rewrite_file(cpath, syms, folder_copy, from_bits):
    """New text for one .c file; returns (text, info). Works on the folder copy (new header)."""
    name = os.path.basename(cpath)
    work = os.path.join(folder_copy, name)
    text = open(work).read()
    alt = '|'.join(re.escape(s) for s in sorted(syms, key=len, reverse=True))
    info = {'file': os.path.relpath(cpath, ROOT), 'float_reads': 0, 'bits_reads': 0,
            'bits_stores': 0, 'float_stores': 0, 'int_literal_kept': 0, 'notes': []}
    fb = re.escape(from_bits)
    # the old program, spelled with the float declaration (checked byte-identical by the caller)
    info['_wrapped'] = wrap_all(text, alt, from_bits)
    # 1. explicit reinterpretations and float casts are float reads
    neg = 'GenNegF' if from_bits == 'GenBitsF32' else 'gt_fpu_neg'
    pat = re.compile(r'(?:GenBitsF32|gt_fpu_from_bits)\s*\(\s*\(\s*u32\s*\)\s*\(\s*-\s*\b(' + alt + r')\b\s*\)\s*\)')
    text, n0 = pat.subn(neg + r'(@FR@\1)', text)     # the reinterpreted negation is neg.s on the float
    pat = re.compile(r'(?:GenBitsF32|gt_fpu_from_bits)\s*\(\s*(?:\(\s*u32\s*\)\s*)?\b(' + alt + r')\b\s*\)')
    text, n1 = pat.subn(r'@FR@\1', text)
    n1 += n0
    pat = re.compile(r'\(\s*float\s*\)\s*\b(' + alt + r')\b(?!\s*\[)')
    text, n2 = pat.subn(r'@FR@\1', text)
    info['float_reads'] += n1 + n2
    # 2. every other use starts in integer context
    text = wrap_all(text, alt, from_bits, info).replace('@FR@', '')
    open(work, 'w').write(text)
    ok, base_warns = probe(work, folder_copy)
    if not ok:
        info['error'] = 'does not compile with every use in integer context'
        return None, info
    # 3. try each site in float context
    def site_spans(t):
        spans = []
        for m in re.finditer(r'gt_fpu_bits\((' + alt + r')\)', t):
            spans.append(('read', m.start(), m.end(), m.group(1)))
        for m in re.finditer(r'(?<![\w.>])(' + alt + r')\s*=\s*' + fb + r'\(', t):
            k = _matching_paren(t, m.end() - 1)
            spans.append(('store', m.start(), k + 1, m.group(1), m.end() - len(from_bits) - 1, m.end()))
        return sorted(spans, key=lambda x: x[1])
    idx = 0
    while True:
        spans = site_spans(text)
        if idx >= len(spans):
            break
        sp = spans[idx]
        line = text.count('\n', 0, sp[1]) + 1
        if sp[0] == 'read':
            cand = text[:sp[1]] + sp[3] + text[sp[2]:]
            after = text[sp[2]:sp[2] + 40]
            prior = text[max(0, sp[1] - 40):sp[1]]
            # an explicit integer cast hides the conversion from -Wconversion: keep the bits
            if re.search(r'\(\s*[us](?:8|16|32)\s*\)\s*(?:\(\s*)*-?\s*(?:\(\s*)*$', prior):
                info['bits_reads'] += 1
                idx += 1
                continue
            lit = re.match(r'\s*(==|!=|<=|>=|<|>|\+|-|\*|/)\s*(0[xX][0-9a-fA-F]+|[1-9]\d*)[uUlL]*\b(?![.\w])', after) \
                or re.search(r'(?<![\w.])(0[xX][0-9a-fA-F]+|[1-9]\d*)[uUlL]*\s*(==|!=|<=|>=|<|>|\+|-|\*|/)\s*$', prior)
            if lit:
                info['int_literal_kept'] += 1
                idx += 1
                continue
        else:
            open_s, open_e = sp[4], sp[5]
            cand = text[:open_s] + text[open_e:sp[2] - 1] + text[sp[2]:]
        open(work, 'w').write(cand)
        ok, warns = probe(work, folder_copy)
        new = [w for w in warns.get(line, [])]
        old = [w for w in base_warns.get(line, [])]
        if ok and len(new) <= len(old) and all(new.count(w) <= old.count(w) for w in new):
            text = cand
            base_warns = warns
            if sp[0] == 'read':
                info['float_reads'] += 1
            else:
                info['float_stores'] += 1
            continue   # spans shift; the same index now names the next site
        open(work, 'w').write(text)
        if sp[0] == 'read':
            info['bits_reads'] += 1
        else:
            info['bits_stores'] += 1
        idx += 1
    open(work, 'w').write(text)
    return text, info


def process_folder(folder, fl_addrs, sib):
    fdir = os.path.join(ROOT, 'rewrite', folder)
    hdrs = sorted(glob.glob(os.path.join(fdir, '*.h')))
    syms = {}
    for h in hdrs:
        for m in DECL_RE.finditer(open(h, errors='ignore').read()):
            if int(m.group('addr'), 16) in fl_addrs:
                syms[m.group('sym')] = int(m.group('addr'), 16)
    if not syms:
        return None
    alt = re.compile(r'\b(' + '|'.join(re.escape(s) for s in syms) + r')\b')
    users = [c for c in sorted(glob.glob(os.path.join(fdir, '*.c'))) if alt.search(open(c, errors='ignore').read())]
    rep = {'folder': folder, 'symbols': sorted(syms), 'files': [], 'header_changes': 0}
    with tempfile.TemporaryDirectory() as td:
        old_copy = os.path.join(td, 'old', folder)
        new_copy = os.path.join(td, 'new', folder)
        shutil.copytree(fdir, old_copy)
        shutil.copytree(fdir, new_copy)
        new_hdr = {}
        # gt_fpu_bits/gt_fpu_from_bits come from gt_fpu.h; a folder header without it gets the include
        # (dropped again below when no use needs it)
        has_fpu = any('gt_fpu.h' in open(h, errors='ignore').read() for h in hdrs)
        main_hdr = os.path.join(fdir, folder + '.h')
        added_include = None
        for h in hdrs:
            t = open(h).read()
            t2, n = DECL_RE.subn(lambda m: (m.group('pre') + 'float' + m.group('mid') + m.group('sym') + m.group('post'))
                                 if m.group('sym') in syms else m.group(0), t)
            if not has_fpu and h == main_hdr:
                m = re.search(r'^#include "\.\./include/gt_types\.h"\n', t2, re.M)
                if m:
                    t2 = t2[:m.end()] + FPU_INCLUDE + t2[m.end():]
                    added_include = h
            if t2 != t:
                rep['header_changes'] += sum(1 for m in DECL_RE.finditer(t) if m.group('sym') in syms)
                new_hdr[h] = t2
                open(os.path.join(new_copy, os.path.basename(h)), 'w').write(t2)
        from_bits = 'GenBitsF32' if any('define GenBitsF32' in open(h, errors='ignore').read() for h in hdrs) \
            else 'gt_fpu_from_bits'
        new_c = {}
        for c in users:
            used = set(alt.findall(open(c).read()))
            text, info = rewrite_file(c, used, new_copy, from_bits)
            orig = open(c).read()
            flags = compile_flags(c, orig, sib)
            o_old = objdump(os.path.join(old_copy, os.path.basename(c)), old_copy, flags, os.path.join(td, 'o.o'))
            o_new = objdump(os.path.join(new_copy, os.path.basename(c)), new_copy, flags, os.path.join(td, 'n.o')) \
                if text is not None else None
            info['identical'] = same_code(o_old, o_new)
            # every use in integer context must reproduce the old object (literal stores as integer stores)
            lit = re.compile(r'(?<![\w.>])(' + '|'.join(re.escape(s) for s in syms) + r')\s*=\s*'
                             + re.escape(from_bits) + r'\(\s*(0[xX][0-9a-fA-F]+|\d+)[uU]?\s*\)')
            wrapped = info.pop('_wrapped', None)
            mech_ok = False
            if wrapped is not None and o_old is not None:
                pc = os.path.join(new_copy, os.path.basename(c))
                open(pc, 'w').write(lit.sub(r'*(u32 *) &\1 = \2', wrapped))
                mech_ok = same_code(objdump(pc, new_copy, flags, os.path.join(td, 'w.o')), o_old)
                open(pc, 'w').write(text if text is not None else wrapped)
            info['integer_context_identical'] = mech_ok
            if text is None or o_new is None:
                info['status'] = 'error'
            elif info['identical']:
                info['status'] = 'identical'
            elif info['float_reads'] or info['float_stores']:
                info['status'] = 'float-read'
            else:
                # A float global stored from an integer literal loads the constant from the pool
                # (lwc1) instead of lui/ori, and a copy between two retyped globals goes through an
                # FPU register: the same bits either way. Prove those are the only differences by
                # compiling them as integer stores again.
                copy = re.compile(r'(?<![\w.>])(' + '|'.join(re.escape(s) for s in syms) + r')\s*=\s*('
                                  + '|'.join(re.escape(s) for s in syms) + r')\s*;')
                probe_text, nlit = lit.subn(r'*(u32 *) &\1 = \2', text)
                probe_text, ncopy = copy.subn(r'*(u32 *) &\1 = *(u32 *) &\2;', probe_text)
                info['status'] = 'changed-without-float-use'
                if nlit or ncopy:
                    pc = os.path.join(new_copy, os.path.basename(c))
                    open(pc, 'w').write(probe_text)
                    o_lit = objdump(pc, new_copy, flags, os.path.join(td, 'l.o'))
                    open(pc, 'w').write(text)
                    if same_code(o_lit, o_old):
                        info['status'] = 'encoding-only'
            rep['files'].append(info)
            if text is not None:
                new_c[c] = text
        # files that do not name a retyped symbol must still compile identically with the new header
        others = [c for c in sorted(glob.glob(os.path.join(fdir, '*.c'))) if c not in users]
        bad = []
        for c in others:
            orig = open(c, errors='ignore').read()
            flags = compile_flags(c, orig, sib)
            a = objdump(os.path.join(old_copy, os.path.basename(c)), old_copy, flags, os.path.join(td, 'o.o'))
            b = objdump(os.path.join(new_copy, os.path.basename(c)), new_copy, flags, os.path.join(td, 'n.o'))
            if a != b:
                bad.append(os.path.relpath(c, ROOT))
        rep['nonuser_changed'] = bad
    if added_include and not any(re.search(r'\bgt_fpu_(?:bits|from_bits)\(', t) for t in new_c.values()):
        new_hdr[added_include] = new_hdr[added_include].replace(FPU_INCLUDE, '', 1)
        if new_hdr[added_include] == open(added_include).read():
            del new_hdr[added_include]
    elif added_include:
        rep['include_added'] = os.path.relpath(added_include, ROOT)
    rep['_new_hdr'] = new_hdr
    rep['_new_c'] = new_c
    return rep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--folders')
    ap.add_argument('--report')
    ap.add_argument('--jobs', type=int, default=int(os.environ.get('JOBS', '4')))
    args = ap.parse_args()
    inputs = inp.Inputs()
    fl = fieldtypes.float_global_addrs(inputs)
    folders = args.folders.split(',') if args.folders else canonical_folders()
    sib = sibcall_addrs()
    with ThreadPoolExecutor(max_workers=max(1, min(args.jobs, 4))) as ex:
        reps = [r for r in ex.map(lambda f: process_folder(f, fl, sib), folders) if r]
    applied = 0
    for r in reps:
        unsafe = [f for f in r['files'] if f['status'] in ('error', 'changed-without-float-use')] or r['nonuser_changed']
        r['applied'] = bool(args.apply and not unsafe)
        if r['applied']:
            for h, t in r['_new_hdr'].items():
                open(h, 'w').write(t)
            for c, t in r['_new_c'].items():
                open(c, 'w').write(t)
            applied += 1
        del r['_new_hdr'], r['_new_c']
    summ = {'folders': len(reps), 'applied': applied,
            'symbols': sum(len(r['symbols']) for r in reps),
            'files': sum(len(r['files']) for r in reps)}
    for st in ('identical', 'float-read', 'encoding-only', 'changed-without-float-use', 'error'):
        summ[st] = sum(1 for r in reps for f in r['files'] if f['status'] == st)
    if args.report:
        json.dump({'summary': summ, 'folders': reps}, open(args.report, 'w'), indent=1)
    print(json.dumps(summ))
    for r in reps:
        for f in r['files']:
            if f['status'] in ('error', 'changed-without-float-use'):
                print('  %s %s %s' % (f['status'], f['file'], f.get('error', '')))
        for c in r['nonuser_changed']:
            print('  nonuser-changed %s' % c)


if __name__ == '__main__':
    sys.exit(main())
