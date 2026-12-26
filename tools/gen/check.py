"""Compile and tier checks equivalent to rewrite/check.sh, for staged output."""
import concurrent.futures
import json
import os
import re
import subprocess
import tempfile

from . import inputs as inp

PSPGCC = os.environ.get('PSPGCC', os.path.expanduser('~/pspdev/bin/psp-gcc'))
PSPREADELF = os.environ.get('PSPREADELF', PSPGCC[:-3] + 'readelf' if PSPGCC.endswith('gcc') else 'psp-readelf')
PROTOS = ['-Wstrict-prototypes', '-Wmissing-prototypes', '-Wold-style-definition']
GHIDRA_RE = re.compile(r'\b(?:param_[0-9]+|arg[0-9]+|[a-z]*Var[0-9]+|local_[0-9a-f]+|LAB_[0-9a-f]+)\b')
RAW_DEREF_RE = re.compile(r'\*\s*\(\s*(const\s+)?[A-Za-z0-9_]+\s*\*+\s*\)\s*\(\s*uintptr_t\s*\)')
PTRINT_RE = re.compile(r'\b(?:u?intptr_t)\b|\(\s*(?:unsigned\s+)?long(\s+long)?\s*\)|\(\s*(?:size_t|ptrdiff_t)\s*\)')
OFFSET_HELPER_RE = re.compile(r'\b[A-Za-z0-9]+_(?:ld|st|load|store|rd|wr|read|write)_?(?:8|16|32|u8|u16|u32|s8|s16|s32|ptr)\s*\(|\bg[0-9]+\s*=')
PTR_CAST_PRAGMA_RE = re.compile(r'diagnostic\s+ignored\s+"-W(?:pointer-to-int-cast|int-to-pointer-cast)"')
INCLUDE_LOCAL_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
_ALLOWLIST_CACHE = None


def _legacy_ptr_cast_allowlist():
    global _ALLOWLIST_CACHE
    if _ALLOWLIST_CACHE is None:
        p = os.path.join(inp.ROOT, 'config', 'legacy_ptr_cast_allowlist.txt')
        if os.path.exists(p):
            with open(p, encoding='utf-8') as f:
                _ALLOWLIST_CACHE = {line.strip() for line in f if line.strip()}
        else:
            _ALLOWLIST_CACHE = set()
    return _ALLOWLIST_CACHE


def _is_allowlisted_ptr_pragma(path):
    rel = os.path.relpath(os.path.abspath(path), inp.ROOT).replace(os.sep, '/')
    return rel in _legacy_ptr_cast_allowlist()


def _run(cmd, cwd=inp.ROOT):
    return subprocess.run(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)


def _first_error(out, label):
    for line in out.splitlines():
        if 'error:' in line:
            return label + ': ' + line.strip()
    return label + ': ' + (out.strip().splitlines()[-1] if out.strip() else 'failed')


def _tier_checks(path):
    with open(path, errors='ignore') as f:
        text = f.read()
    if 'tier: mechanical' in text:
        return []
    errs = []
    if GHIDRA_RE.search(text):
        errs.append('Ghidra names')
    if RAW_DEREF_RE.search(text):
        errs.append('raw offset deref')
    if PTRINT_RE.search(text):
        errs.append('pointer/integer conversion')
    if OFFSET_HELPER_RE.search(text) and 'gt-byte-format:' not in text:
        errs.append('offset load/store helper')
    if PTR_CAST_PRAGMA_RE.search(text) and not _is_allowlisted_ptr_pragma(path):
        errs.append('pointer-cast pragma')
    else:
        fdir = os.path.dirname(os.path.abspath(path))
        for inc_name in INCLUDE_LOCAL_RE.findall(text):
            if inc_name.startswith('..'):
                continue
            hp = os.path.join(fdir, inc_name)
            if os.path.isfile(hp) and not _is_allowlisted_ptr_pragma(hp):
                with open(hp, errors='ignore') as hf:
                    if PTR_CAST_PRAGMA_RE.search(hf.read()):
                        errs.append('pointer-cast pragma in ' + inc_name)
                        break
    return errs


def check_file(path, header_dir=None):
    """Return (ok, messages). Compiles the staged .c with both targets and applies tier checks."""
    msgs = []
    tier = _tier_checks(path)
    if tier:
        return False, ['tier: ' + ', '.join(tier)]
    inc = os.path.join(inp.ROOT, 'rewrite', 'include')
    with tempfile.TemporaryDirectory() as td:
        o32 = os.path.join(td, 'a32.o')
        cmd = [PSPGCC, '-std=gnu89', '-O2', '-G0', '-Wall', '-Wextra'] + PROTOS + \
              ['-Werror', '-I', inc, '-c', path, '-o', o32]
        r = _run(cmd)
        if r.returncode != 0:
            return False, [_first_error(r.stdout, 'psp-gcc')]
        o64 = os.path.join(td, 'a64.o')
        cmd = ['gcc', '-m64', '-std=gnu89', '-O2', '-Wall', '-Wextra'] + PROTOS + \
              ['-Wpointer-to-int-cast', '-Wint-to-pointer-cast', '-Wstrict-aliasing=2',
               '-Wcast-align=strict', '-Werror', '-I', inc, '-c', path, '-o', o64]
        r = _run(cmd)
        if r.returncode != 0:
            return False, [_first_error(r.stdout, 'gcc64')]
        # Own static data: EBOOT data must be extern (Decisions § EBOOT data by address).
        o = os.path.join(td, 'lit.o')
        cmd = [PSPGCC, '-std=gnu89', '-O2', '-G0', '-fno-jump-tables', '-I', inc, '-c', path, '-o', o]
        r = _run(cmd)
        if r.returncode == 0:
            with open(path, errors='ignore') as _lf:
                _has_local_literal = 'gt-local-literal:' in _lf.read()
            rr = _run([PSPREADELF, '-rW', o])
            own = set()
            in_text = False
            for line in rr.stdout.splitlines():
                if line.startswith('Relocation section'):
                    in_text = '.rel.text' in line
                    continue
                if in_text and len(line.split()) >= 5:
                    sec = line.split()[4]
                    if re.match(r'^\.(rodata|data|bss|sdata|sbss)', sec) and not sec.startswith('.rodata.cst'):
                        own.add(sec)
            if own and not _has_local_literal:
                return False, ['own static data: ' + ', '.join(sorted(own))]
    return True, []


def check_folder(folder, stage_root=None, jobs=1):
    stage_root = stage_root or os.path.join(inp.ROOT, 'work', 'gen', 'out')
    outdir = os.path.join(stage_root, folder)
    hdr = os.path.join(outdir, folder + '.h')
    if not os.path.isdir(outdir):
        raise RuntimeError('no staged folder ' + outdir)
    files = sorted(f for f in os.listdir(outdir) if f.endswith('.c'))
    results = {}
    def one(f):
        p = os.path.join(outdir, f)
        ok, msgs = check_file(p)
        return f[:-2], {'ok': ok, 'messages': msgs, 'path': p}
    if jobs and jobs > 1:
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
            for name, r in ex.map(one, files):
                results[name] = r
    else:
        for f in files:
            name, r = one(f)
            results[name] = r
    # Update the manifest with compile status.
    mpath = os.path.join(stage_root, folder + '.manifest.json')
    if os.path.exists(mpath):
        m = json.load(open(mpath))
        for row in m.get('functions', []):
            if row.get('name') in results:
                row['compile_clean'] = results[row['name']]['ok']
                row['compile_messages'] = results[row['name']]['messages']
        json.dump(m, open(mpath, 'w'), indent=1)
    return results
