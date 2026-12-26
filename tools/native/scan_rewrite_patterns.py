#!/usr/bin/env python3
"""Static scan of rewrite/**/*.c for three decompiler fault patterns.

Class (a): dead assignments (`v = X +/- const` overwritten before any read)
           and loops whose simple condition variable is never updated.
Class (b): byte/void pointer + identifier index candidates (scale to check
           against EBOOT `sll index,2` before `addu`).
Class (c): `&frame.slot_X` passed to a call where the header declares
           `unused_4`/`unused_8` padding immediately after the slot (and
           slot-to-slot copies that leave such padding unwritten).

Usage: python3 tools/native/scan_rewrite_patterns.py [rewrite root]
Writes work/lanes/failsb/pattern_candidates.tsv and prints counts.
"""
import os, re, sys, json, struct
from collections import Counter, defaultdict
try:
    from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
except Exception:
    Cs = None

ROOT = sys.argv[1] if len(sys.argv) > 1 else "rewrite"
OUT = "work/lanes/failsb/pattern_candidates.tsv"

ID = re.compile(r'[A-Za-z_]\w*')
NUM = re.compile(r'^(?:0x[0-9a-fA-F]+|\d+)[uUlL]*$')
KEYWORDS = set('if else while do for return switch case break continue goto sizeof void int char short long unsigned signed float double u8 u16 u32 u64 s8 s16 s32 s64 bool struct union enum const volatile static inline extern sizeof typeof __INTPTR_TYPE__ __UINTPTR_TYPE__'.split())

TOK = re.compile(r'''
    //[^\n]*|/\*.*?\*/|
    "(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|
    >>=|<<=|->|\+\+|--|\+=|-=|\*=|/=|%=|&=|\|=|\^=|==|!=|<=|>=|&&|\|\||<<|>>|
    [A-Za-z_]\w*|0x[0-9a-fA-F]+|\d+[uUlL]*|.
''', re.S | re.X)

def strip_comments(s):
    return re.sub(r'//[^\n]*|/\*.*?\*/', lambda m: ' ' * len(m.group(0)), s, flags=re.S)

def tokens(s):
    return TOK.findall(strip_comments(s))

def addr_of(path):
    m = re.search(r'([0-9a-fA-F]{8}|[0-9a-fA-F]{6})\.c$', path)
    return m.group(1).lower() if m else ''

def line_of(s, pos):
    return s.count('\n', 0, pos) + 1

# ---------- headers: frame struct fields ----------
FIELD_RE = re.compile(r'^\s*(?:u8|u16|u32|u64|s8|s16|s32|s64|float|void\s*\*)\s+([A-Za-z_]\w*)(?:\[[^\]]*\])?\s*;')
UNUSED_RE = re.compile(r'^unused_[0-9a-fA-F]+$')

def parse_headers():
    """folder -> {structname: [(field, offset, size_or_None)]}"""
    out = {}
    for dp, dns, fns in os.walk(ROOT):
        for fn in fns:
            if not fn.endswith('.h'):
                continue
            p = os.path.join(dp, fn)
            st = open(p, errors='ignore').read()
            for m in re.finditer(r'struct\s+(?:__attribute__\(\([^)]*\)\)\s+)?([A-Za-z_]\w*)\s*\{(.*?)\};', st, re.S):
                name, body = m.group(1), m.group(2)
                fields = []
                for line in body.splitlines():
                    fm = FIELD_RE.match(line)
                    if fm:
                        fname = fm.group(1)
                        fields.append(fname)
                    elif re.match(r'^\s*u8\s+[A-Za-z_]\w*\[[^\]]*\]\s*;', line):
                        fm2 = re.match(r'^\s*u8\s+([A-Za-z_]\w*)\[', line)
                        if fm2:
                            fields.append(fm2.group(1))
                out[(dp, name)] = fields
    return out

HEADERS = parse_headers()
FIELD_NEXT_PAD = {}
for (dp, sname), fields in HEADERS.items():
    for i, f in enumerate(fields[:-1]):
        nxt = fields[i+1]
        if UNUSED_RE.match(nxt):
            FIELD_NEXT_PAD[(dp, sname, f)] = nxt

# ---------- scan ----------
rows = []
counts = Counter()

for dp, dns, fns in os.walk(ROOT):
    dns[:] = [d for d in dns if d not in ('.git',)]
    for fn in fns:
        if not fn.endswith('.c'):
            continue
        p = os.path.join(dp, fn)
        s = strip_comments(open(p, errors='ignore').read())
        t = [x for x in tokens(s) if x.strip()]
        n = len(t)
        addr = addr_of(fn)
        # byte pointer variables
        byte_ptrs = set(re.findall(r'\b(?:u8|s8|unsigned\s+char)\s*\*\s*([A-Za-z_]\w*)', s))
        byte_ptrs |= set(re.findall(r'\b([A-Za-z_]\w*)\s*=\s*\(\s*u8\s*\*\s*\)', s))
        # ---- class (a): dead assignments with var +/- const RHS ----
        func_end = n
        for i in range(n-2):
            if t[i] == 'ident': pass
            if not ID.fullmatch(t[i]): continue
            if i+1 >= n or t[i+1] != '=': continue
            if i > 0 and t[i-1] in ('.', '->', '&'): continue
            if i > 0 and (ID.fullmatch(t[i-1]) and t[i-1] not in KEYWORDS):
                # could be declaration `Type var =`; only skip if prev looks like type
                continue
            if i > 0 and t[i-1] in ('*', ']', ')'): continue
            # statement RHS end (depth 0 semicolon)
            j = i + 2; depth = 0
            while j < n:
                if t[j] in ('(', '[', '{'): depth += 1
                elif t[j] in (')', ']', '}'):
                    if depth == 0: break
                    depth -= 1
                elif t[j] == ';' and depth == 0:
                    break
                j += 1
            rhs = t[i+2:j]
            # require +/- and a number in RHS
            if not (any(x in ('+', '-') for x in rhs) and any(NUM.match(x) for x in rhs)):
                continue
            var = t[i]
            # dead: find next occurrence after statement end
            k = j + 1
            dead = None; live = False
            while k < n:
                if t[k] == var:
                    prev = t[k-1] if k > 0 else ';'
                    nxt = t[k+1] if k+1 < n else ';'
                    if prev in ('.', '->'):
                        k += 1; continue
                    if nxt == '=' and prev not in ('!', '=', '<', '>'):
                        dead = k; break
                    live = True; break
                k += 1
        # ---- class (a2): loops whose simple condition variable never changes ----
        i = 0
        while i < n:
            if t[i] in ('while', 'for') and i+1 < n and t[i+1] == '(':
                j = i + 2; depth = 1
                while j < n and depth:
                    if t[j] == '(': depth += 1
                    elif t[j] == ')': depth -= 1
                    if depth == 0: break
                    j += 1
                cond = t[i+2:j]
                for_inc = []
                if t[i] == 'for':
                    d = 0; parts = [[]]
                    for x in cond:
                        if x in ('(', '['): d += 1
                        elif x in (')', ']'): d -= 1
                        if x == ';' and d == 0: parts.append([])
                        else: parts[-1].append(x)
                    cond = parts[1] if len(parts) > 1 else []
                    if len(parts) > 2: for_inc = parts[2]
                # body
                body_start = j + 1
                if t[i] == 'for':
                    b = j+1
                    if t[b] == '{':
                        b += 1; d = 1; body_start = b
                        while b < n and d:
                            if t[b] == '{': d += 1
                            elif t[b] == '}': d -= 1
                            b += 1
                        body = t[body_start:b-1] + for_inc
                    else:
                        bb = b; body_start = b
                        while bb < n and t[bb] != ';': bb += 1
                        body = t[b:bb+1] + for_inc
                elif j+1 < n and t[j+1] == '{':
                    b = j+2; d = 1; body_start = b
                    while b < n and d:
                        if t[b] == '{': d += 1
                        elif t[b] == '}': d -= 1
                        b += 1
                    body = t[j+2:b-1]
                else:
                    b = j+1; body_start = b
                    while b < n and t[b] != ';': b += 1
                    body = t[j+1:b]
                if t[i] == 'while' and i > 0 and t[i-1] == '}':
                    q = i-1; d = 0
                    while q >= 0:
                        if t[q] == '}': d += 1
                        elif t[q] == '{':
                            d -= 1
                            if d == 0:
                                if q > 0 and t[q-1] == 'do':
                                    body = t[q+1:i-1]; body_start = q+1
                                break
                        q -= 1
                # candidates: simple local identifiers in cond (skip calls/fields/
                # global gen_* flags changed by calls, and for-loop updates in cond)
                if any(x in ('(', '->', '[', '.') for x in cond):
                    i = j + 1; continue
                if any(x in cond for x in ('++', '--', '+=', '-=', '*=', '/=', '=', '|', '&')):
                    i = j + 1; continue
                vars_ = []
                for ci, x in enumerate(cond):
                    if ID.fullmatch(x) and x not in KEYWORDS and not NUM.match(x):
                        if ci > 0 and cond[ci-1] in ('.', '->'): continue
                        if x.startswith('gen_'): continue
                        vars_.append(x)
                if not vars_: i = j + 1; continue
                upd_vars = set()
                for v in set(vars_):
                    for q in range(len(body)):
                        if body[q] == v:
                            prev = body[q-1] if q else ';'
                            nxt = body[q+1] if q+1 < len(body) else ';'
                            if nxt in ('=', '+=', '-=', '*=', '/=', '&=', '|=', '^=', '<<=', '>>=', '++', '--') and prev not in ('!', '=', '<', '>', '.'):
                                upd_vars.add(v); break
                            if prev in ('++', '--', '&'):
                                upd_vars.add(v); break
                if not upd_vars:
                    ln = line_of(s, 0)
                    mm = re.search(r'\b(?:while|for)\s*\([^)]*\b' + re.escape(vars_[0]) + r'\b', s)
                    ln = line_of(s, mm.start()) if mm else line_of(s, 0)
                    rows.append(('a_loop_cond_fixed', addr, p, ln, ' '.join(cond[:20]) + ' ; vars=' + ','.join(sorted(set(vars_)))))
                    counts['a_loop_cond_fixed'] += 1
                # dependencies of condition vars: RHS identifiers of assignments to a cond var
                deps = set()
                for q in range(len(body)-2):
                    if body[q] in vars_ and body[q+1] in ('=', '+=', '-=', '*=', '/=', '&=', '|=', '^=', '<<=', '>>=') and not (q > 0 and body[q-1] in ('.', '->')):
                        z = q+2; depth = 0
                        while z < len(body):
                            tok = body[z]
                            if tok in ('(', '[', '{'): depth += 1
                            elif tok in (')', ']', '}'):
                                if depth == 0: break
                                depth -= 1
                            elif tok == ';' and depth == 0: break
                            if depth == 0 and ID.fullmatch(tok) and tok not in KEYWORDS and not NUM.match(tok):
                                if not (z > 0 and body[z-1] in ('.', '->')):
                                    deps.add(tok)
                            z += 1
                # loop-var that is never updated in the body
                candidate_vars = (set(vars_) | deps) - upd_vars
                for X in sorted(candidate_vars):
                    if X in KEYWORDS: continue
                    for q in range(len(body)-2):
                        if ID.fullmatch(body[q]) and body[q+1] == '=' and body[q] not in KEYWORDS and body[q] != X and body[q] not in vars_:
                            if q > 0 and body[q-1] in ('.', '->', '&', '*', ']', ')'): continue
                            lhs = body[q]
                            z = q+2; depth = 0; rhs = []
                            while z < len(body):
                                tok = body[z]
                                if tok in ('(', '[', '{'): depth += 1
                                elif tok in (')', ']', '}'):
                                    if depth == 0: break
                                    depth -= 1
                                elif tok == ';' and depth == 0: break
                                rhs.append(tok); z += 1
                            if X not in rhs: continue
                            okpat = False
                            xi = rhs.index(X); u = xi + 1
                            while u < len(rhs) and rhs[u] == ')': u += 1
                            if u < len(rhs) and rhs[u] in ('+', '-'):
                                u += 1
                                while u < len(rhs) and rhs[u] in ('(', '-', '+'): u += 1
                                if u < len(rhs) and NUM.match(rhs[u]): okpat = True
                            if not okpat: continue
                            read = False
                            for w in range(len(body)):
                                if body[w] == lhs and w != q:
                                    pv = body[w-1] if w else ';'; nx = body[w+1] if w+1 < len(body) else ';'
                                    if pv in ('.', '->', '&', '*'): read = True; break
                                    if nx == '=' and pv not in ('!', '=', '<', '>'): continue
                                    read = True; break
                            if read: continue
                            # global next occurrence of lhs after this statement
                            g = body_start + q
                            zz = g + 2; dd = 0
                            while zz < n:
                                tok = t[zz]
                                if tok in ('(', '[', '{'): dd += 1
                                elif tok in (')', ']', '}'):
                                    if dd == 0: break
                                    dd -= 1
                                elif tok == ';' and dd == 0: break
                                zz += 1
                            kk = zz + 1; next_read = False; next_assign = False
                            while kk < n:
                                if t[kk] == lhs:
                                    pv = t[kk-1] if kk else ';'; nx = t[kk+1] if kk+1 < n else ';'
                                    if pv in ('.', '->'): kk += 1; continue
                                    if nx == '=' and pv not in ('!', '=', '<', '>') and pv != '*':
                                        next_assign = True; break
                                    next_read = True; break
                                kk += 1
                            if next_read: continue
                            if not next_assign and zz >= n: continue
                            # require that this assignment is in a loop where a condition var depends on X unchanged
                            mm = re.search(r'\b' + re.escape(lhs) + r'\s*=\s*[^;]*\b' + re.escape(X) + r'\b', s)
                            ln = line_of(s, mm.start()) if mm else line_of(s, 0)
                            rows.append(('a_dead_loopvar', addr, p, ln, f'{lhs} = ...{X}...+/-const in loop; cond={" ".join(cond[:12])}'))
                            counts['a_dead_loopvar'] += 1
                            break
                i = j + 1
                continue
            i += 1
        # ---- class (b): byte/void pointer + index ----
        cast_ptrs = set(re.findall(r'\(\s*(?:u8|s8|unsigned\s+char|void)\s*\*\s*\)\s*([A-Za-z_]\w*)', s))
        for ln, line in enumerate(s.splitlines(), 1):
            if '+' not in line: continue
            found = []
            for pat in (
                r'\(\s*(?:u8|s8|void)\s*\*\s*\)\s*([A-Za-z_]\w*)\s*\+\s*(?:\([^()]*\)\s*)*([A-Za-z_]\w*)\b',
                r'\b([A-Za-z_]\w*_bytes)\s*\+\s*(?:\([^()]*\)\s*)*([A-Za-z_]\w*)\b',
            ):
                for m in re.finditer(pat, line):
                    idx = m.group(2)
                    if idx not in KEYWORDS and not NUM.match(idx):
                        found.append((m.group(0), idx))
            for bp in byte_ptrs | cast_ptrs:
                for m in re.finditer(r'\b' + re.escape(bp) + r'\s*\+\s*(?:\([^()]*\)\s*)*([A-Za-z_]\w*)\b', line):
                    idx = m.group(1)
                    if idx not in KEYWORDS and not NUM.match(idx):
                        found.append((m.group(0), idx))
            seen = set()
            for txt, idx in found:
                if (txt, idx) in seen: continue
                seen.add((txt, idx))
                # skip obvious struct field/element index a[e] / a->x
                rows.append(('b_ptr_plus_index', addr, p, ln, txt.strip()[:120]))
                counts['b_ptr_plus_index'] += 1
        # ---- class (c): addressed slot followed by unused padding; slot copy ----
        if 'frame.slot_' in s:
            # only the struct this function declares as `Frame_xxx frame;`
            fm = re.search(r'\b(Frame_[0-9a-fA-F]+)\s+frame\s*;', s)
            target_struct = fm.group(1) if fm else None
            includes = re.findall(r'#include\s+"([^"]+\.h)"', s)
            for inc in includes:
                if not target_struct: break
                hp = os.path.normpath(os.path.join(dp, inc))
                if not os.path.exists(hp): continue
                hs = open(hp, errors='ignore').read()
                for sm in re.finditer(r'struct\s+(?:__attribute__\s*\(\(.*?\)\)\s+)?([A-Za-z_]\w*)\s*\{(.*?)\};', hs, re.S):
                    sname, sbody = sm.group(1), sm.group(2)
                    if target_struct and sname != target_struct: continue
                    fields = []
                    for line in sbody.splitlines():
                        m1 = re.match(r'^\s*((?:u8|u16|u32|u64|s8|s16|s32|s64|float|void\s*\*))\s+([A-Za-z_]\w*)(?:\[([^\]]*)\])?', line)
                        if m1:
                            fields.append((m1.group(2), m1.group(3) or '', m1.group(1).strip()))
                    for ii, (f, _sz, fty) in enumerate(fields[:-2]):
                        nxt, nsz, _nty = fields[ii+1]
                        if nxt.startswith('unused_') and nsz.strip() in ('4', '8') and fty in ('u32', 's32', 'float'):
                            l1 = f'&frame.{f}'
                            if l1 in s:
                                for ln, line in enumerate(s.splitlines(), 1):
                                    if l1 in line:
                                        rows.append(('c_addr_slot_pad', addr, p, ln, f'{sname}.{f} next={nxt}[{nsz}]: ' + line.strip()[:120]))
                                        counts['c_addr_slot_pad'] += 1
                                        break
                    for ii, (f, _sz, fty) in enumerate(fields[:-1]):
                        nxt, nsz, _nty = fields[ii+1]
                        if nxt.startswith('unused_') and nsz.strip() in ('4', '8') and fty in ('u32', 's32', 'float'):
                            for ln, line in enumerate(s.splitlines(), 1):
                                if re.search(r'\bframe\.(\w+)\s*=\s*frame\.' + re.escape(f) + r'\b', line) or re.search(r'\bframe\.' + re.escape(f) + r'\s*=\s*frame\.(\w+)\s*;', line):
                                    rows.append(('c_slot_copy_pad', addr, p, ln, f'{sname}.{f} next={nxt}[{nsz}]: ' + line.strip()[:120]))
                                    counts['c_slot_copy_pad'] += 1
                                    break
# ---------- class (b) exact-instruction verdict ----------
TYPE_SIZE = {'u8':1,'s8':1,'char':1,'unsigned char':1,'void':1,'u16':2,'s16':2,
             'u32':4,'s32':4,'float':4,'int':4,'u64':8,'s64':8,'double':8}
LOAD_STORE_MN = {'lw':4,'sw':4,'lbu':1,'sb':1,'lb':1,'lhu':2,'sh':2,'lh':2,
                 'lwc1':4,'swc1':4,'lwl':4,'lwr':4,'swl':4,'swr':4,'ld':8,'sd':8}
BRANCH_MN = {'b','beq','bne','beqz','bnez','bltz','bgez','blez','bgtz','blt','bgt','ble','bge',
             'bnel','beql','bltzl','bgezl','blezl','bgtzl','j','jal','jr','jalr','jalx',
             'bgezal','bltzal','bgezall','bltzall','bc1f','bc1t','bc1tl','bc1fl'}

def _load_mach():
    if Cs is None:
        return None
    reg = {e['addr']: e for e in json.load(open('registry/functions.json'))['entries']}
    b = open('build/EBOOT.dec.BIN', 'rb').read()
    e_shoff = struct.unpack_from('<I', b, 32)[0]
    e_shentsize = struct.unpack_from('<H', b, 46)[0]
    e_shnum = struct.unpack_from('<H', b, 48)[0]
    shdrs = [struct.unpack_from('<IIIIIIIIII', b, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    def off_of(va):
        for sh in shdrs:
            if sh[2] & 4 and sh[3] <= va < sh[3] + sh[5]:
                return sh[4] + (va - sh[3])
        return None
    return reg, b, off_of

_MACH = _load_mach()
_ins_cache = {}
def _load_manifest_paths():
    mp = {}
    try:
        for line in open('config/link_manifest.tsv', errors='ignore'):
            if not line.startswith('0x'): continue
            p = line.rstrip('\n').split('\t')
            if len(p) >= 2:
                ap = p[0].lower().lstrip('0x')
                mp.setdefault(p[1], ap)
    except Exception:
        pass
    return mp
_PATH_ADDR = _load_manifest_paths()

def function_instructions(addr):
    if not _MACH or not addr or not re.fullmatch(r'[0-9a-fA-F]+', addr):
        return []
    if addr in _ins_cache:
        return _ins_cache[addr]
    reg, b, off_of = _MACH
    e = reg.get('0x%08x' % int(addr, 16))
    off = off_of(int(addr, 16))
    if not e or off is None:
        _ins_cache[addr] = []
        return []
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.skipdata = True
    ins = [(x.mnemonic, x.op_str, x.address) for x in md.disasm(b[off:off + e['size']], int(addr, 16))]
    _ins_cache[addr] = ins
    return ins

def _regs(ops):
    return re.findall(r'\$([a-z0-9]+)', ops)

def _mem_operand(ops):
    m = re.search(r'(-?0x[0-9a-fA-F]+|-?\d+)?\(\s*\$([a-z0-9]+)\s*\)', ops)
    if not m:
        return None
    off = int(m.group(1), 0) if m.group(1) else 0
    return m.group(2), off

def trace_scale(ins, index, reg, depth=0):
    """Trace one register backwards through its own definition chain in the
    straight-line block before ins[index]. Returns (scale_factor, addend) where
    addend is a constant folded into a non-sp/fp base, or 'undecided'."""
    if depth > 10:
        return 'undecided'
    if reg in ('sp', 'fp', 's8', 'gp', 'zero'):
        return (1, 0)
    j = index - 1
    steps = 0
    while j >= 0 and steps < 40:
        mn, ops, ia = ins[j]
        if mn in BRANCH_MN:
            # Calls/jumps and backward branches end the straight-line path:
            # an incoming register is an unscaled base/index.
            if mn in ('jal', 'jalr', 'jalx', 'jr'):
                return (1, 0)
            tm = re.search(r'(0x[0-9a-fA-F]+|\d+)\s*$', ops)
            if mn in ('j', 'b') and tm and int(tm.group(1), 0) < ia:
                return (1, 0)
            if mn not in ('j', 'b') and tm and int(tm.group(1), 0) < ia:
                return (1, 0)
            j -= 1; steps += 1
            continue
        rs = _regs(ops)
        if mn in ('sw', 'swc1', 'sb', 'sh', 'swl', 'swr', 'sd', 'mult', 'multu',
                  'div', 'divu', 'mtc1', 'mtlo', 'mthi', 'nop', 'syscall', 'break'):
            dest = None
        else:
            dest = rs[0] if rs else None
        if dest == reg:
            if mn == 'sll' and len(rs) >= 2:
                try: k = int(ops.rsplit(',', 1)[1].strip(), 0)
                except Exception: return 'undecided'
                return ((1 << k), 0) if 1 <= k <= 5 else 'undecided'
            if mn in ('addu', 'subu', 'add', 'sub') and len(rs) >= 3:
                s1 = trace_scale(ins, j, rs[1], depth + 1)
                s2 = trace_scale(ins, j, rs[2], depth + 1)
                if s1 == 'undecided' or s2 == 'undecided':
                    # if one side is a definite scaled index and the other unknown/base,
                    # preserve the scale only when the other is clearly no scale? mark undecided
                    return 'undecided'
                f1, a1 = s1; f2, a2 = s2
                sc = [x for x in (f1, f2) if x > 1]
                if len(sc) == 0:
                    f = 1
                elif len(sc) == 1 or len(set(sc)) == 1:
                    f = sc[0]
                else:
                    return 'undecided'
                # constant addend is only meaningful on the unscaled pointer side
                add = 0
                if f1 == 1: add += a1
                if f2 == 1: add += a2
                return (f, add)
            if mn in ('move', 'or') and len(rs) >= 2:
                return trace_scale(ins, j, rs[-1], depth + 1)
            if mn in ('addiu', 'addi') and len(rs) >= 2:
                base = trace_scale(ins, j, rs[1], depth + 1)
                if base == 'undecided': return 'undecided'
                try: imm = int(ops.rsplit(',', 1)[1].strip(), 0)
                except Exception: imm = 0
                f, a = base
                if rs[1] in ('sp', 'fp', 's8'):
                    return (f, a)
                return (f, a + imm)
            if mn in ('andi', 'ori', 'xori', 'lui', 'li', 'la'):
                return (1, 0)
            if mn in ('lw','lwc1','lbu','lb','lhu','lh','lwl','lwr'):
                return (1, 0)
            return 'undecided'
        j -= 1; steps += 1
    return (1, 0)

def find_reg_def(ins, index, reg):
    """Return index of the last instruction before index writing reg, or -1."""
    j = index - 1; steps = 0
    while j >= 0 and steps < 40:
        mn, ops, ia = ins[j]
        if mn in ('sw', 'swc1', 'sb', 'sh', 'swl', 'swr', 'sd', 'mult', 'multu',
                  'div', 'divu', 'mtc1', 'mtlo', 'mthi', 'nop', 'syscall', 'break'):
            j -= 1; steps += 1; continue
        if mn in BRANCH_MN:
            if mn in ('jal','jalr','jalx','jr'):
                return -1
            tm = re.search(r'(0x[0-9a-fA-F]+|\d+)\s*$', ops)
            if tm and int(tm.group(1), 00) < ia:
                return -1
            j -= 1; steps += 1; continue
        rs = _regs(ops)
        if rs and rs[0] == reg:
            return j
        j -= 1; steps += 1
    return -1

def trace_chain(ins, index, reg, depth=0, out=None):
    """Return (scale, addend, chain) for reg before instruction index."""
    if out is None: out = []
    if depth > 10: return ('undecided', 0, out)
    if reg in ('sp', 'fp', 's8', 'gp', 'zero'): return (1, 0, out)
    j = find_reg_def(ins, index, reg)
    if j < 0:
        return (1, 0, out)
    mn, ops, ia = ins[j]
    rs = _regs(ops)
    out.append((ia, mn, ops))
    if mn == 'sll' and len(rs) >= 2:
        try: k = int(ops.rsplit(',', 1)[1].strip(), 0)
        except Exception: return ('undecided', 0, out)
        return ((1 << k), 0, out) if 1 <= k <= 5 else ('undecided', 0, out)
    if mn in ('addu', 'subu', 'add', 'sub') and len(rs) >= 3:
        f1, a1, _ = trace_chain(ins, j, rs[1], depth+1, out)
        f2, a2, _ = trace_chain(ins, j, rs[2], depth+1, out)
        if f1 == 'undecided' or f2 == 'undecided': return ('undecided', 0, out)
        sc = [x for x in (f1, f2) if x > 1]
        if not sc: f = 1
        elif len(sc) == 1 or len(set(sc)) == 1: f = sc[0]
        else: return ('undecided', 0, out)
        add = (a1 if f1 == 1 else 0) + (a2 if f2 == 1 else 0)
        return (f, add, out)
    if mn in ('move', 'or') and len(rs) >= 2:
        return trace_chain(ins, j, rs[-1], depth+1, out)
    if mn in ('addiu', 'addi') and len(rs) >= 2:
        f, a, _ = trace_chain(ins, j, rs[1], depth+1, out)
        if f == 'undecided': return ('undecided', 0, out)
        try: imm = int(ops.rsplit(',', 1)[1].strip(), 0)
        except Exception: imm = 0
        if rs[1] in ('sp', 'fp', 's8'): return (f, a, out)
        return (f, a + imm, out)
    return (1, 0, out)

def fmt_chain(chain):
    return '; '.join(f'0x{ia:08x} {mn} {ops}' for ia, mn, ops in chain[:8])

def find_use_addu_for_line(f, ln, det, addr, cscale, src, lines):
    """For pointer assignment/return/call/store expressions, find the original
    producing addu and compare its index scale with cscale. Returns (verdict, reason)."""
    ins = function_instructions(addr)
    if not ins: return ('UNDECIDED', 'no function bytes')
    line = lines[ln-1] if 0 < ln <= len(lines) else ''
    base = line.strip()
    # 1) return: last jr ra, trace v0
    if re.match(r'\s*return\b', base):
        jr = [i for i, x in enumerate(ins) if x[0] == 'jr' and 'ra' in x[1]]
        if jr:
            j = jr[-1]
            fi, ai, chain = trace_chain(ins, j, 'v0')
            if fi != 'undecided' and chain:
                if fi != cscale:
                    return ('WRONG_SCALE', f'C line {ln}: {base[:120]} | original {fmt_chain(chain)} ; return v0 traces scale {fi} vs C scale {cscale}')
                return ('OK', f'C line {ln}: {base[:120]} | original {fmt_chain(chain)} ; return v0 scale {fi} matches C scale {cscale}')
    # 2) call argument: callee suffix address -> jal target; arg position
    m = re.search(r'\b([A-Za-z_]\w*)\s*\(', line)
    if m and ('(' in line):
        # find call containing ptr/idx expression: take first identifier before '(' before the index occurrence
        pos_idx = line.find(m.group(0))
        # determine arg index by top-level commas between '(' and matching ')'
        callee = m.group(1)
        hexm = re.search(r'_([0-9a-fA-F]{6,8})$', callee) or re.search(r'([0-9a-fA-F]{8})$', callee)
        if hexm:
            calladdr = int(hexm.group(1), 16)
            # locate call op '(' start/end
            op = line.find('(', m.start())
            depth = 0; argidx = 0; argstart = op+1; arg_end = None; end = None
            for k in range(op, len(line)):
                ch = line[k]
                if ch == '(': depth += 1
                elif ch == ')':
                    depth -= 1
                    if depth == 0: end = k; break
                elif ch == ',' and depth == 1:
                    if 'ptr' in line[argstart:k] and idx if False else False: pass
                    argstart = k+1; argidx += 1
            # find which arg contains our detail ptr/idx (reconstruct args)
            args = []; depth = 0; a0 = op+1
            for k in range(op+1, end if end else len(line)):
                ch = line[k]
                if ch == '(': depth += 1
                elif ch == ')': depth -= 1
                elif ch == ',' and depth == 0:
                    args.append(line[a0:k]); a0 = k+1
            if end: args.append(line[a0:end])
            reg = ['a0','a1','a2','a3','t0','t1','t2','t3']
            # locate arg containing the C expression tokens from det
            pname = re.match(r'(?:\([^)]*\)\s*)?([A-Za-z_]\w*)', det)
            idxm = re.findall(r'[A-Za-z_]\w*', det.rsplit('+',1)[-1])
            keyp = pname.group(1) if pname else ''
            keyi = idxm[-1] if idxm else ''
            apos = None
            for ai, aa in enumerate(args):
                if keyp in aa and keyi in aa:
                    apos = ai; break
            if apos is not None and apos < len(reg):
                jal_i = None
                for i, x in enumerate(ins):
                    if x[0] in ('jal',) and re.search(r'0x([0-9a-fA-F]+)', x[1]):
                        tgt = int(re.search(r'0x([0-9a-fA-F]+)', x[1]).group(1), 16)
                        if tgt == calladdr:
                            jal_i = i; break
                if jal_i is not None:
                    fi, ai2, chain = trace_chain(ins, jal_i, reg[apos])
                    if fi != 'undecided' and chain:
                        if fi != cscale:
                            return ('WRONG_SCALE', f'C line {ln}: {base[:120]} | 0x{ins[jal_i][2]:08x} jal {ins[jal_i][1]} ; arg {reg[apos]} chain {fmt_chain(chain)} scale {fi} vs C scale {cscale}')
                        return ('OK', f'C line {ln}: {base[:120]} | 0x{ins[jal_i][2]:08x} jal {ins[jal_i][1]} ; arg {reg[apos]} chain {fmt_chain(chain)} scale {fi} matches C scale {cscale}')
    # 3) field store GT_STORE_P(field, expr) or field = expr: match sw offset
    off = None
    fm = re.search(r'(?:->|\.)(?:[A-Za-z_]*?)([0-9a-fA-F]+)\b', line)
    if fm:
        try: off = int(fm.group(1), 16)
        except Exception: off = None
    if off is not None:
        cands = []
        for j, (mn, ops, ia) in enumerate(ins):
            if mn not in ('sw','swl','swr'): continue
            mo = _mem_operand(ops)
            if not mo: continue
            base_reg, o = mo
            if o != off: continue
            rs = _regs(ops)
            if not rs: continue
            fi, add, chain = trace_chain(ins, j, rs[0])
            if fi != 'undecided' and chain:
                cands.append((ia, mn, ops, fi, chain))
        if len(cands) == 1:
            ia, mn, ops, fi, chain = cands[0]
            if fi != cscale:
                return ('WRONG_SCALE', f'C line {ln}: {base[:120]} | 0x{ia:08x} {mn} {ops} ; stored value chain {fmt_chain(chain)} scale {fi} vs C scale {cscale}')
            return ('OK', f'C line {ln}: {base[:120]} | 0x{ia:08x} {mn} {ops} ; stored value chain {fmt_chain(chain)} scale {fi} matches C scale {cscale}')
        if len(cands) > 1:
            factors = sorted(set(x[3] for x in cands))
            if len(factors) == 1:
                ia, mn, ops, fi, chain = cands[0]
                if fi != cscale:
                    return ('WRONG_SCALE', f'C line {ln}: {base[:120]} | 0x{ia:08x} {mn} {ops} ; stored value chain {fmt_chain(chain)} scale {fi} vs C scale {cscale}')
                return ('OK', f'C line {ln}: {base[:120]} | 0x{ia:08x} {mn} {ops} ; stored value chain {fmt_chain(chain)} scale {fi} matches C scale {cscale}')
    # 4) assignment var = expr: follow later use as call argument or return or store
    va = re.match(r'\s*([A-Za-z_]\w*)\s*=', line)
    if va:
        var = va.group(1)
        for k in range(ln, min(len(lines), ln+70)):
            l2 = lines[k]
            if re.search(r'\b' + re.escape(var) + r'\b', l2) and l2.strip() != line.strip():
                # recursive quick check for call or return or GT_STORE_P use on this later line
                vm = re.search(r'\b([A-Za-z_]\w*)\s*\(', l2)
                if vm:
                    # try call target/arg with var as key
                    det2 = var
                    hv = re.search(r'_([0-9a-fA-F]{6,8})$', vm.group(1)) or re.search(r'([0-9a-fA-F]{8})$', vm.group(1))
                    if hv:
                        calladdr = int(hv.group(1), 16)
                        jal_i = None
                        for i, x in enumerate(ins):
                            if x[0] == 'jal' and re.search(r'0x([0-9a-fA-F]+)', x[1]) and int(re.search(r'0x([0-9a-fA-F]+)', x[1]).group(1),16) == calladdr:
                                jal_i = i; break
                        if jal_i is not None:
                            # find arg containing var
                            op = l2.find('(', vm.start()); args=[]; dep=0; st=op+1; end=None
                            for q in range(op, len(l2)):
                                ch=l2[q]
                                if ch=='(': dep+=1
                                elif ch==')':
                                    dep-=1
                                    if dep==0: end=q; break
                                elif ch==',' and dep==1:
                                    args.append(l2[st:q]); st=q+1
                            if end is not None: args.append(l2[st:end])
                            regs=['a0','a1','a2','a3','t0','t1','t2','t3']
                            ap=None
                            for ai, aa in enumerate(args):
                                if re.search(r'\b'+re.escape(var)+r'\b', aa): ap=ai; break
                            if ap is not None and ap < len(regs):
                                fi, add, chain = trace_chain(ins, jal_i, regs[ap])
                                if fi != 'undecided' and chain:
                                    if fi != cscale:
                                        return ('WRONG_SCALE', f'C line {ln}: {base[:120]} -> 0x{l2[0] if False else ins[jal_i][2]:08x} jal {ins[jal_i][1]} ; arg {regs[ap]} chain {fmt_chain(chain)} scale {fi} vs C scale {cscale}')
                                    return ('OK', f'C line {ln}: {base[:120]} -> 0x{ins[jal_i][2]:08x} jal {ins[jal_i][1]} ; arg {regs[ap]} chain {fmt_chain(chain)} scale {fi} matches C scale {cscale}')
        return ('FALSE_POSITIVE', f'C line {ln}: {base[:120]} ; pointer result has no load/store/call use in function; scale {cscale} not contradicted')
    return ('FALSE_POSITIVE', f'C line {ln}: {base[:120]} ; no load/store use of pointer expression; scale {cscale} not contradicted')

def c_decl_size(src, var):
    if var.endswith('_bytes'):
        return 1
    # array declaration (float ptr8[5] decays to float *)
    m = re.search(r'\b(u8|s8|u16|s16|u32|s32|u64|s64|float|double|char|void)\s+' + re.escape(var) + r'\s*\[', src)
    if m: return TYPE_SIZE.get(m.group(1), 4)
    m = re.search(r'\b(u8|s8|u16|s16|u32|s32|u64|s64|float|double|char|void)\s*\*\s*' + re.escape(var) + r'\b', src)
    if m: return TYPE_SIZE.get(m.group(1), 4)
    m = re.search(r'GT_PTR32\s*\(\s*(u8|s8|u16|s16|u32|s32|u64|s64|float|double|char|void)\s*\)\s*\*\s*' + re.escape(var) + r'\b', src)
    if m: return TYPE_SIZE.get(m.group(1), 4)
    if re.search(r'\b[A-Za-z_]\w*\s*\*\s*' + re.escape(var) + r'\b', src): return 4
    return 1

def c_scale_from_line(src, line, ptr, idx):
    # explicit factor on index in this line
    m = re.search(r'\b' + re.escape(idx) + r'\b\s*(?:\*\s*(0x[0-9a-fA-F]+|\d+)|<<\s*(\d+))', line)
    factor = None
    if m:
        factor = int(m.group(1), 0) if m.group(1) else (1 << int(m.group(2)))
    base = None
    if re.search(r'\(\s*(?:u8|s8|char|unsigned\s+char|void)\s*\*\s*\)', line.split('+')[0]):
        base = 1
    elif re.search(r'\(\s*(?:u32|s32|float|u64|s64|double)\s*\*\s*\)\s*(?:\(\s*void\s*\*\s*\))?\s*' + re.escape(ptr), line):
        base = TYPE_SIZE.get(re.search(r'\(\s*(u32|s32|float|u64|s64|double)\s*\*', line).group(1), 4)
    else:
        base = c_decl_size(src, ptr)
    return (base if factor is None else base * factor)

def c_accesses_for(src, lines, ln, det, ptr, idx):
    """Return list of (width, offset, description) for C memory accesses using
    ptr + idx on this line or through the pointer variable assigned on it."""
    out = []
    line = lines[ln - 1]
    # direct deref / cast access on the same line
    is_deref = bool(re.match(r'\s*\*', line) or re.search(r'=\s*\*', line)) and not line.strip().startswith('//')
    if is_deref and ptr in line and idx in line:
        casts = re.findall(r'\(\s*(u8|s8|u16|s16|u32|s32|u64|s64|float|double|char|void)\s*\*\s*\)', line)
        width = None
        for ty in casts:
            w = TYPE_SIZE.get(ty, None)
            if w: width = w; break
        if width is None:
            width = c_decl_size(src, ptr)
        # offsets after the index occurrence (literal + 0xNN)
        pos = line.find(idx)
        tail = line[pos:]
        off = 0
        mm = re.search(r'\+\s*\(\s*(-?0x[0-9a-fA-F]+|-?\d+)\s*\)|\+\s*(0x[0-9a-fA-F]+|\d+)|-\s*(0x[0-9a-fA-F]+|\d+)', tail)
        if mm:
            tok = next(g for g in mm.groups() if g is not None)
            off = int(tok, 0) if not (mm.group(3) is not None) else -int(tok, 0)
        out.append((width, off, line.strip()[:100]))
        return out
    # pointer variable assignment followed by a dereference
    m = re.search(r'\b([A-Za-z_]\w*)\s*=\s*[^;]*\b' + re.escape(ptr) + r'\b[^;]*\b' + re.escape(idx) + r'\b', line)
    if m:
        var = m.group(1)
        pos = line.find(idx)
        tail = line[pos:]
        poff = 0
        mm0 = re.search(r'\+\s*\(\s*(-?0x[0-9a-fA-F]+|-?\d+)\s*\)|\+\s*(0x[0-9a-fA-F]+|\d+)|-\s*(0x[0-9a-fA-F]+|\d+)', tail)
        if mm0:
            tok = next(g for g in mm0.groups() if g is not None)
            poff = -int(tok, 0) if mm0.group(3) is not None else int(tok, 0)
        for k in range(ln, min(len(lines), ln + 70)):
            l2 = lines[k]
            mm = re.search(r'\b' + re.escape(var) + r'\s*->\s*([A-Za-z_]\w*)', l2)
            if mm:
                fld = mm.group(1)
                fw = 4
                if 'u8' in fld or 's8' in fld: fw = 1
                elif 'u16' in fld or 's16' in fld: fw = 2
                elif 'u64' in fld or 's64' in fld: fw = 8
                out.append((fw, poff, line.strip()[:90] + ' / ' + l2.strip()[:90]))
                return out
            # genuine dereference: *var, *(var), *var[..], not a cast `(type *) var`
            if re.search(r'(?:^|[=(,;!&|])\s*\*\s*' + re.escape(var) + r'\b', l2) or re.search(r'\*\s*\(\s*' + re.escape(var) + r'\s*\)', l2) or re.search(r'\b' + re.escape(var) + r'\s*\[', l2):
                casts = re.findall(r'\(\s*(u8|s8|u16|s16|u32|s32|u64|s64|float|double|char|void)\s*\*\s*\)', l2)
                width = TYPE_SIZE.get(casts[0], None) if casts else None
                if width is None:
                    width = c_decl_size(src, var)
                out.append((width, poff, line.strip()[:90] + ' / ' + l2.strip()[:90]))
                return out
    return out

verdict_rows = []
_cross = 0
for k, addr, f, ln, det in rows:
    if k == 'b_ptr_plus_index':
        if not addr or not re.fullmatch(r'[0-9a-fA-F]+', addr):
            maddr = _PATH_ADDR.get(f)
            if not maddr:
                verdict_rows.append(('b', '', f, ln, det, 'NOT_LINKED', 'path not present in config/link_manifest.tsv; no EBOOT address'))
                continue
            addr = maddr
        src = open(f, errors='ignore').read() if os.path.exists(f) else ''
        lines = src.splitlines()
        m = re.match(r'(?:\([^)]*\)\s*)?([A-Za-z_]\w*)\s*\+\s*(?:\([^)]*\)\s*)*([A-Za-z_]\w*)', det)
        if not m:
            verdict_rows.append(('b', addr, f, ln, det, 'UNDECIDED', 'could not parse C pointer/index expression'))
            continue
        ptr, idx = m.group(1), m.group(2)
        line = lines[ln - 1] if 0 < ln <= len(lines) else ''
        cscale = c_scale_from_line(src, line, ptr, idx)
        accesses = c_accesses_for(src, lines, ln, det, ptr, idx)
        if not accesses:
            src_lines = src.splitlines()
            cc = c_scale_from_line(src, line, ptr, idx)
            uv, ur = find_use_addu_for_line(f, ln, det, addr, cc, src, src_lines)
            verdict_rows.append(('b', addr, f, ln, det, uv, ur))
            continue
        ins = function_instructions(addr)
        matches = []
        for j, (mn, ops, ia) in enumerate(ins):
            if mn not in LOAD_STORE_MN: continue
            width = LOAD_STORE_MN[mn]
            mo = _mem_operand(ops)
            if not mo: continue
            base, off = mo
            sc = trace_scale(ins, j, base)
            fac, add = (sc if isinstance(sc, tuple) else (None, 0))
            eff = None if fac is None else off + add
            for (cw, coff, cdesc) in accesses:
                if width == cw and eff == coff:
                    matches.append((ia, mn, ops, base, off, width, fac, eff))
        if not matches:
            undm = []
            # report any access at same width/offset without folded addend? keep undecided
            verdict_rows.append(('b', addr, f, ln, det, 'UNDECIDED',
                f'C {accesses[0][0]}B+0x{accesses[0][1]:x} scale {cscale}; no original load/store with same width and effective offset'))
            continue
        scaled = [x for x in matches if isinstance(x[6], int) and x[6] != 1]
        und = [x for x in matches if x[6] is None]
        # For a scaled index access, compare the scaled-instruction factor with C scale;
        # unscaled (factor 1) matches at the same width/offset are other accesses unless
        # there is no scaled one.
        pool = scaled if scaled else [x for x in matches if isinstance(x[6], int)]
        if pool:
            factors = sorted(set(x[6] for x in pool))
            if len(factors) > 1:
                if cscale in factors and all(f == cscale for f in factors):
                    pass
                elif cscale in factors:
                    x = next(x for x in pool if x[6] == cscale)
                    verdict_rows.append(('b', addr, f, ln, det, 'UNDECIDED',
                        f'C {accesses[0][0]}B+0x{accesses[0][1]:x} scale {cscale}; original paths disagree {factors} (e.g. 0x{x[0]:08x} {x[1]} {x[2]})'))
                    continue
                else:
                    x = pool[0]
                    verdict_rows.append(('b', addr, f, ln, det, 'UNDECIDED',
                        f'C {accesses[0][0]}B+0x{accesses[0][1]:x} scale {cscale}; original paths disagree {factors} (e.g. 0x{x[0]:08x} {x[1]} {x[2]})'))
                    continue
            if cscale in factors:
                x = next(x for x in pool if x[6] == cscale)
                verdict_rows.append(('b', addr, f, ln, det, 'OK',
                    f'C {accesses[0][0]}B+0x{accesses[0][1]:x} scale {cscale} matches 0x{x[0]:08x} {x[1]} {x[2]} (width {x[5]} offset 0x{x[4]:x} factor {x[6]})'))
            else:
                x = max(pool, key=lambda y: y[0])
                verdict_rows.append(('b', addr, f, ln, det, 'WRONG_SCALE',
                    f'C line {ln}: {line.strip()[:120]} | original 0x{x[0]:08x} {x[1]} {x[2]} width {x[5]} offset 0x{x[4]:x} base ${x[3]} traces to scale {x[6]}, C scale {cscale}'))
        elif und:
            x = und[0]
            verdict_rows.append(('b', addr, f, ln, det, 'UNDECIDED',
                f'C {accesses[0][0]}B+0x{accesses[0][1]:x} scale {cscale}; base path undecided at 0x{x[0]:08x} {x[1]} {x[2]}'))
        else:
            x = matches[0]
            verdict_rows.append(('b', addr, f, ln, det, 'OK',
                f'C {accesses[0][0]}B+0x{accesses[0][1]:x} scale {cscale} matches 0x{x[0]:08x} {x[1]} {x[2]} (unscaled base)'))
    elif k == 'a_loop_cond_fixed':
        if 'c2i_stage' in f:
            verdict_rows.append(('a', addr, f, ln, det, 'STALE_DUP', 'linked c2r3_rest/r8u_fn_001a5654.c already has fixed condition'))
        else:
            verdict_rows.append(('a', addr, f, ln, det, 'UNDECIDED', 'loop condition candidate needs manual review'))
    elif k in ('c_addr_slot_pad', 'c_slot_copy_pad'):
        if '+ 1;' in det or '+ offset;' in det or '|' in det:
            verdict_rows.append(('c', addr, f, ln, det, 'NOT_COPY', 'arithmetic update, not a struct copy'))
        else:
            verdict_rows.append(('c', addr, f, ln, det, 'UNDECIDED', 'padded slot candidate needs class d/byte review'))

with open(OUT, 'w') as f:
    f.write('kind\taddr\tfile\tline\tdetail\n')
    for r in rows:
        f.write('\t'.join(str(x) for x in r) + '\n')
with open('work/lanes/failsb/verdicts.tsv', 'w') as f:
    f.write('class\taddr\tfile\tline\tdetail\tverdict\treason\n')
    for r in verdict_rows:
        f.write('\t'.join(str(x) for x in r) + '\n')
from collections import Counter as _C
print('counts:', dict(counts), 'total', len(rows), 'out', OUT)
print('verdicts:', dict(_C(r[0] + ':' + r[5] for r in verdict_rows)), 'rows', len(verdict_rows))