#!/usr/bin/env python3
"""Restore signed tests that the rewrite spells on unsigned values (always true/false).

Ghidra's `(int)x < 0` / `-1 < (int)x` (bltz/bgez in the EBOOT) reached many rewrites as
`((u32) x) < 0`, `(-1) < ((u32) x)` or `R8U_A(x) < 0`: psp-gcc folds them to a constant and drops the
branch. The folder headers and files silence -Wtype-limits/-Wsign-compare, so check.sh never shows it.

For every canonical file this compiles a copy with those pragmas removed and
-Wtype-limits -Wsign-compare, and on each line where the compiler reports an always-true/false
comparison it turns the 32-bit unsigned operand of a comparison with 0 or -1 into s32:

  ((u32) e) < 0      -> ((s32) e) < 0          (also >= 0, > -1, <= -1, mirrored forms)
  (-1) < ((u32) e)   -> (-1) < ((s32) e)
  R8U_A(e) < 0       -> ((s32) R8U_A(e)) < 0

A line is kept only when its warning is gone afterwards; other always-constant comparisons are listed.

Usage: python3 -m tools.gen.sign_tests [--apply] [--folders a,b] [--report path.json]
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

from . import inputs as inp

ROOT = inp.ROOT
PSPGCC = os.environ.get('PSPGCC', os.path.expanduser('~/pspdev/bin/psp-gcc'))
PRAGMA = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+GCC[ \t]+diagnostic[ \t]+ignored[ \t]+"-W(?:type-limits|sign-compare)"[ \t]*$',
                    re.M)
ALWAYS = re.compile(r'^(?P<f>[^:]+):(?P<l>\d+):(?P<c>\d+): warning: (?P<m>comparison (?:of unsigned expression in '
                    r"'(?:< 0|>= 0)' is always (?:true|false)|is always (?:true|false) due to limited range of data type"
                    r'|of integer expressions of different signedness[^\[]*))', re.M)
U32 = r'\(\s*u32\s*\)'


def canonical_by_folder():
    out = {}
    for line in open(os.path.join(ROOT, 'config', 'link_manifest.tsv')):
        if line.startswith('#'):
            continue
        p = line.rstrip('\n').split('\t')
        if len(p) > 1 and p[1].startswith('rewrite/'):
            out.setdefault(p[1].split('/')[1], []).append(os.path.join(ROOT, p[1]))
    return out


def _balanced_left(s, end):
    """Start of the operand ending at s[end-1] (a parenthesised group, call or identifier)."""
    k = end - 1
    while k >= 0 and s[k] == ' ':
        k -= 1
    if k < 0:
        return None
    if s[k] == ')':
        depth = 0
        while k >= 0:
            if s[k] == ')':
                depth += 1
            elif s[k] == '(':
                depth -= 1
                if depth == 0:
                    break
            k -= 1
        if k < 0:
            return None
        j = k
        while j > 0 and (s[j - 1].isalnum() or s[j - 1] == '_'):
            j -= 1         # a call: R8U_A(...)
        return j
    j = k
    while j >= 0 and (s[j].isalnum() or s[j] in '_.>-'):
        j -= 1
    return j + 1


def _balanced_right(s, start):
    k = start
    while k < len(s) and s[k] == ' ':
        k += 1
    if k >= len(s):
        return None
    j = k
    while j < len(s) and (s[j].isalnum() or s[j] == '_'):
        j += 1
    if j < len(s) and s[j] == '(' or s[k] == '(':
        depth = 0
        m = j if s[k] != '(' else k
        while m < len(s):
            if s[m] == '(':
                depth += 1
            elif s[m] == ')':
                depth -= 1
                if depth == 0:
                    return m + 1
            m += 1
        return None
    return j


def _signed(operand):
    """s32 spelling of a 32-bit unsigned operand, or None when the form is not recognised."""
    o = operand.strip()
    m = re.match(r'^\(\s*' + U32 + r'(.*)\)$', o, re.S)
    if m and _balanced_right(o, 0) == len(o):
        return '((s32)' + m.group(1) + ')'
    m = re.match(r'^' + U32 + r'(.*)$', o, re.S)
    if m:
        return '(s32)' + m.group(1)
    if (re.match(r'^[A-Za-z_]\w*\(', o) or o.startswith('(')) and _balanced_right(o, 0) == len(o):
        return '((s32) ' + o + ')'     # R8U_A(e), ((u32 expr) << n): the recompile check confirms it
    if re.match(r'^[A-Za-z_][\w.]*(->\w+)*$', o):
        return '((s32) ' + o + ')'
    return None


def fix_line(line):
    """Rewrite comparisons of an unsigned operand with 0 or -1 on one source line."""
    out = line
    changed = 0
    # left operand: X < 0, X >= 0, X > -1, X <= -1   (also with (-1))
    cmp_op = r'(?<![<>=!-])(<=|>=|<(?![<=])|>(?![>=]))'
    for m in reversed(list(re.finditer(cmp_op + r'\s*(\(-1\)|-1|0)(?![\w.x])', out))):
        op, lit = m.group(1), m.group(2)
        if lit == '0' and op not in ('<', '>='):
            continue
        if lit != '0' and op not in ('>', '<='):
            continue
        st = _balanced_left(out, m.start())
        if st is None:
            continue
        new = _signed(out[st:m.start()])
        if new is None:
            continue
        out = out[:st] + new + ' ' + out[m.start():]
        changed += 1
    # right operand: (-1) < X, -1 < X, 0 > X, 0 <= X, (-1) >= X
    for m in reversed(list(re.finditer(r'(?<![\w.)])(\(-1\)|-1|0)\s*' + cmp_op, out))):
        lit, op = m.group(1), m.group(2)
        if lit == '0' and op not in ('>', '<='):
            continue
        if lit != '0' and op not in ('<', '>='):
            continue
        en = _balanced_right(out, m.end())
        if en is None:
            continue
        new = _signed(out[m.end():en])
        if new is None:
            continue
        out = out[:m.end()] + ' ' + new + out[en:]
        changed += 1
    return out, changed


def warnings(cpath, incdir):
    r = subprocess.run([PSPGCC, '-std=gnu89', '-O2', '-G0', '-fno-strict-aliasing', '-fsyntax-only',
                        '-Wtype-limits', '-Wsign-compare', '-I' + incdir, '-I' + os.path.join(ROOT, 'rewrite', 'include'),
                        cpath], capture_output=True, text=True)
    base = os.path.basename(cpath)
    lines = {}
    for m in ALWAYS.finditer(r.stderr):
        if os.path.basename(m.group('f')) == base:
            lines.setdefault(int(m.group('l')), []).append(m.group('m'))
    return r.returncode == 0, lines


def process_folder(folder, files):
    fdir = os.path.join(ROOT, 'rewrite', folder)
    rep = {'folder': folder, 'files': []}
    with tempfile.TemporaryDirectory() as td:
        cp = os.path.join(td, folder)
        shutil.copytree(fdir, cp)
        for h in glob.glob(os.path.join(cp, '*.h')):
            t = open(h).read()
            t2 = PRAGMA.sub('', t)
            if t2 != t:
                open(h, 'w').write(t2)
        for f in files:
            orig = open(f).read()
            if not re.search(r'<|>', orig):
                continue
            work = os.path.join(cp, os.path.basename(f))
            neutral = PRAGMA.sub('', orig)      # same line count: the pragma line stays as an empty line
            open(work, 'w').write(neutral)
            ok, warns = warnings(work, cp)
            if not ok or not warns:
                continue
            src = orig.split('\n')
            info = {'file': os.path.relpath(f, ROOT), 'fixed': [], 'left': []}
            new_lines = list(src)
            for ln, msgs in sorted(warns.items()):
                if 'different signedness' in ' '.join(msgs) and not re.search(r'-1\b', src[ln - 1]):
                    continue    # mixed-sign comparisons of variables are not always-constant
                fixed, n = fix_line(src[ln - 1])
                if n:
                    new_lines[ln - 1] = fixed
            if new_lines == src:
                info['left'] = [(ln, src[ln - 1].strip()[:160], msgs) for ln, msgs in sorted(warns.items())
                                if 'different signedness' not in ' '.join(msgs) or re.search(r'-1\b', src[ln - 1])]
                if info['left']:
                    rep['files'].append(info)
                continue
            open(work, 'w').write(PRAGMA.sub('', '\n'.join(new_lines)))
            ok2, warns2 = warnings(work, cp)
            for ln in sorted(warns):
                if new_lines[ln - 1] == src[ln - 1]:
                    continue
                if not ok2 or ln in warns2:
                    new_lines[ln - 1] = src[ln - 1]      # not resolved: keep the original line
                    info['left'].append((ln, src[ln - 1].strip()[:160], warns[ln]))
                else:
                    info['fixed'].append((ln, src[ln - 1].strip()[:160], new_lines[ln - 1].strip()[:160]))
            for ln, msgs in sorted(warns.items()):
                if new_lines[ln - 1] == src[ln - 1] and not any(x[0] == ln for x in info['left']):
                    if 'different signedness' not in ' '.join(msgs) or re.search(r'-1\b', src[ln - 1]):
                        info['left'].append((ln, src[ln - 1].strip()[:160], msgs))
            info['_new'] = '\n'.join(new_lines)
            if info['fixed'] or info['left']:
                rep['files'].append(info)
    return rep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--folders')
    ap.add_argument('--report')
    ap.add_argument('--jobs', type=int, default=int(os.environ.get('JOBS', '4')))
    args = ap.parse_args()
    canon = canonical_by_folder()
    folders = args.folders.split(',') if args.folders else sorted(canon)
    with ThreadPoolExecutor(max_workers=max(1, min(args.jobs, 4))) as ex:
        reps = list(ex.map(lambda fd: process_folder(fd, canon.get(fd, [])), folders))
    nfix = nleft = nfiles = 0
    for r in reps:
        for f in r['files']:
            new = f.pop('_new', None)
            if f['fixed']:
                nfiles += 1
                nfix += len(f['fixed'])
                if args.apply and new is not None:
                    open(os.path.join(ROOT, f['file']), 'w').write(new)
            nleft += len(f['left'])
    reps = [r for r in reps if r['files']]
    summ = {'files_fixed': nfiles, 'lines_fixed': nfix, 'lines_left': nleft, 'applied': bool(args.apply)}
    if args.report:
        json.dump({'summary': summ, 'folders': reps}, open(args.report, 'w'), indent=1)
    print(json.dumps(summ))


if __name__ == '__main__':
    sys.exit(main())
