#!/usr/bin/env python3
"""return_audit.py - static audit of function return values against the EBOOT.

Finds EBOOT functions whose caller reads v0/v1/f0 after a call before writing it,
follows tail jumps, and marks possible virtual functions from data-table slot use.
Compares that use with the rewrite's C return type and return statements.
Output: TSV (addr, kinds, direct/possible, C type, C returns, file, evidence).
"""
import re, struct, sys, json
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
E = (ROOT / 'build/EBOOT.relocated.BIN').read_bytes()
IM = ROOT / 'build/EBOOT.dec.BIN'
MAN = ROOT / 'config/link_manifest.tsv'

# ---- ELF segments
def elf_segments(data):
    phoff = struct.unpack_from('<I', data, 28)[0]
    phent, phnum = struct.unpack_from('<HH', data, 42)
    out = []
    for i in range(phnum):
        p = struct.unpack_from('<8I', data, phoff + i * phent)
        if p[0] == 1 and p[4]:
            out.append((p[2], p[1], p[4], p[6]))
    return out
SEGS = elf_segments(E)
def rd(va, n):
    for v, o, sz, fl in SEGS:
        if v <= va and va + n <= v + sz:
            return E[o + va - v: o + va - v + n]
    return b''
def w32(va):
    b = rd(va, 4)
    return struct.unpack('<I', b)[0] if len(b) == 4 else 0

# ---- function table
FSIZE = {}
for line in (ROOT / 'decomp/functions.jsonl').open():
    r = json.loads(line)
    FSIZE[int(r['addr'], 16)] = r['size']
MANIFEST = {}
for line in MAN.open():
    if line.startswith('#') or not line.strip(): continue
    p = line.rstrip('\n').split('\t')
    if len(p) >= 2:
        MANIFEST[int(p[0], 16)] = p[1]
ADDRS = sorted(set(FSIZE) | set(MANIFEST))
ASET = set(ADDRS)
for _i, _a in enumerate(ADDRS):
    if _a not in FSIZE:
        _n = ADDRS[_i + 1] if _i + 1 < len(ADDRS) else 0x4d8488
        FSIZE[_a] = max(4, _n - _a)
def fend(a):
    return a + FSIZE.get(a, 4)
def next_func(a):
    import bisect
    i = bisect.bisect_right(ADDRS, a)
    return ADDRS[i] if i < len(ADDRS) else 0x4d8488

# ---- MIPS instruction access (only v0=GPR2, v1=GPR3, f0=FPR0 really matter)
# masks: GPR bit r = 1<<r ; FPR bit f = 1<<f
G0, G1 = 1 << 2, 1 << 3
F0 = 1 << 0
def acc(w):
    op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd_ = (w >> 11) & 31
    sa = (w >> 6) & 31; fn = w & 63
    rg = wg = rf = wf = 0
    if op == 0:
        if fn == 0 or fn == 2:      # sll/srl/sra
            rg |= 1 << rt; wg |= 1 << rd_
        elif fn in (3, 4, 6, 7):    # sllv/srlv/srav
            rg |= (1 << rs) | (1 << rt); wg |= 1 << rd_
        elif fn == 8:               # jr
            rg |= 1 << rs
        elif fn == 9:               # jalr
            rg |= 1 << rs; wg |= 1 << rd_
        elif fn in (0xa, 0xb):      # movz/movn
            rg |= (1 << rs) | (1 << rt); wg |= 1 << rd_
        elif fn in (0x10, 0x12):    # mfhi/mflo
            wg |= 1 << rd_
        elif fn in (0x11, 0x13):    # mthi/mtlo
            rg |= 1 << rs
        elif fn in (0x18, 0x19, 0x1a, 0x1b): # mult/div
            rg |= (1 << rs) | (1 << rt)
        elif fn in (0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
                    0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f):
            rg |= (1 << rs) | (1 << rt); wg |= 1 << rd_
        elif fn in (0x30, 0x31, 0x32, 0x33, 0x34, 0x36): # traps
            rg |= (1 << rs) | (1 << rt)
    elif op in (2, 3):              # j / jal: reads no return reg (jal links ra)
        pass
    elif op == 1:                   # regimm branch
        rg |= 1 << rs
        if rt in (16, 17): wg |= 1 << 31  # bltzal/bgezal link ra
    elif op in (4, 5):              # beq/bne
        rg |= (1 << rs) | (1 << rt)
    elif op in (6, 7):              # blez/bgtz
        rg |= 1 << rs
    elif op == 8 or op == 9 or op == 0xa or op == 0xb or op == 0xc or op == 0xd or op == 0xe:
        rg |= 1 << rs; wg |= 1 << rt
    elif op == 0xf:                 # lui
        wg |= 1 << rt
    elif op == 0x1f:                # SPECIAL3: seb/seh/wsbh, ext, ins, and PSP coprocessor word
        if rs == 0:              # PSP bit ops (wsbh/seb/seh/bitrev)
            rg |= 1 << rt; wg |= 1 << rd_
        elif fn == 4:               # ins
            rg |= (1 << rs) | (1 << rt); wg |= 1 << rt
        else:                       # ext
            rg |= 1 << rs; wg |= 1 << rt
    elif op == 0x12:                # COP2 / VFPU arithmetic: VFPU regs, not GPR
        pass
    elif op == 0x30:                # ll rt, off(base): writes rt, reads base
        rg |= 1 << rs; wg |= 1 << rt
    elif op == 0x38:                # sc rt, off(base): reads base/data, writes rt result
        rg |= (1 << rs) | (1 << rt); wg |= 1 << rt
    elif op in (0x32, 0x33, 0x34, 0x36, 0x3a, 0x3b, 0x3c, 0x3e):
        rg |= 1 << rs               # coprocessor/VFPU load/store: base only
    elif op == 0x10:                # cop0
        if rs in (0, 2): wg |= 1 << rt
        else: rg |= 1 << rt
    elif op == 0x11:                # cop1
        if rs == 0 or rs == 2:      # mfc1/cfc1
            if rs == 0: rf |= 1 << rd_
            wg |= 1 << rt
        elif rs == 4 or rs == 6:    # mtc1/ctc1
            rg |= 1 << rt
            if rs == 4: wf |= 1 << rd_
        elif rs == 8:               # bc1
            pass
        else:
            fs, ft, fd = rd_, rt, sa
            if fn >= 0x30:          # c.cond
                rf |= (1 << fs) | (1 << ft)
            elif fn in (4,5,6,7,8,9,10,11,12,13,14,15,0x20,0x21,0x24,0x25):
                rf |= 1 << fs; wf |= 1 << fd
            else:                   # add/sub/mul/div
                rf |= (1 << fs) | (1 << ft); wf |= 1 << fd
    elif op in (0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26):
        rg |= 1 << rs; wg |= 1 << rt
    elif op in (0x28, 0x29, 0x2a, 0x2b, 0x2e):
        rg |= (1 << rs) | (1 << rt)
    elif op == 0x31:                # lwc1
        rg |= 1 << rs; wf |= 1 << rt
    elif op == 0x39:                # swc1
        rg |= 1 << rs; rf |= 1 << rt
    elif op == 0x35:                # ldc1
        rg |= 1 << rs; wf |= 1 << rt
    elif op == 0x3d:                # sdc1
        rg |= 1 << rs; rf |= 1 << rt
    elif op == 0x2f:                # cache
        rg |= 1 << rs
    else:
        # conservative read of source regs, write of rt/rd for unknown arithmetic
        rg |= (1 << rs) | (1 << rt)
    return rg, wg, rf, wf

def retvy(w):
    """(reads_mask, writes_mask) for our 3 return registers: bit0=v0, bit1=v1, bit2=f0"""
    rg, wg, rf, wf = acc(w)
    r = (1 if rg & G0 else 0) | (2 if rg & G1 else 0) | (4 if rf & F0 else 0)
    wr = (1 if wg & G0 else 0) | (2 if wg & G1 else 0) | (4 if wf & F0 else 0)
    return r, wr

def is_branch(w):
    op = w >> 26; rs = (w >> 21) & 31
    return op in (4, 5, 6, 7) or op == 1 or (op == 0x11 and rs == 8) or op in (0x14,0x15,0x16,0x17)
def is_jump_j(w): return (w >> 26) == 2
def is_jal(w): return (w >> 26) == 3
def is_j(w): return (w >> 26) == 2
def is_jr(w): return (w >> 26) == 0 and (w & 63) == 8
def is_jalr(w): return (w >> 26) == 0 and (w & 63) == 9
def jtarget(a, w): return ((a + 4) & 0xf0000000) | ((w & 0x3ffffff) << 2)
def btarget(a, w):
    off = w & 0xffff
    if off & 0x8000: off -= 0x10000
    return (a + 4 + off * 4) & 0xffffffff
def call_target(a, w):
    return ((a + 4) & 0xf0000000) | ((w & 0x3ffffff) << 2)

def post_call_use(call_a, fend_a, limit=None):
    """Return mask of v0/v1/f0 read after direct call at call_a before written."""
    todo = [(call_a + 8, 7)]
    seen = set()
    used = 0
    n = 0
    while todo:
        q, live = todo.pop()
        while live and n < 4000:
            n += 1
            if q < call_a or q >= fend_a or q in ASET and q != call_a:
                break
            if (q, live) in seen: break
            seen.add((q, live))
            w = w32(q)
            if is_jal(w) or is_jalr(w):
                r, wr = retvy(w)
                used |= (r & live)
                # new call overwrites return regs; old result not used further
                break
            r, wr = retvy(w)
            if r & live:
                used |= (r & live)
            live &= ~wr
            if not live: break
            if is_branch(w):
                dw = w32(q + 4)
                dr, dwr = retvy(dw)
                if dr & live: used |= (dr & live)
                live2 = live & ~dwr
                if not live2: break
                t = btarget(q, w)
                if call_a <= t < fend_a:
                    todo.append((t, live2))
                q += 8; live = live2; continue
            if is_j(w):
                t = jtarget(q, w)
                dw = w32(q + 4)
                dr, dwr = retvy(dw)
                if dr & live: used |= (dr & live)
                live2 = live & ~dwr
                if not live2: break
                if call_a <= t < fend_a:
                    q = t; live = live2; continue
                break
            if is_jr(w):
                # return or indirect jr; delay slot executed before transfer, then result used? stop after delay
                dw = w32(q + 4)
                dr, dwr = retvy(dw)
                if dr & live: used |= (dr & live)
                break
            q += 4
    return used

# ---- scan all functions: direct calls / tail jumps / jalr slots
direct_use = {}        # callee addr -> mask from direct callers
direct_evidence = {}   # callee -> list of (caller, call_a, mask)
tail_edges = []        # (A, B) A ends with j B
jalr_sites = []        # (caller, a, slot, use_mask, target_reg)
indirect_jumps = []
for a in ADDRS:
    sz = FSIZE[a]; end = a + sz
    if sz <= 0: continue
    code = rd(a, sz)
    if len(code) < 4: continue
    n = len(code) // 4
    # quick find candidate instructions (jal/j/jalr) then post-use only for calls
    prev_words = []
    for idx in range(n):
        off = idx * 4
        w = struct.unpack_from('<I', code, off)[0]
        q = a + off
        if is_jal(w):
            t = call_target(q, w)
            if t in ASET:
                u = post_call_use(q, end)
                if u:
                    direct_use[t] = direct_use.get(t, 0) | u
                    direct_evidence.setdefault(t, []).append((a, q, u))
        elif is_jalr(w):
            # look back up to 4 instructions for lw t, imm(base) writing rs
            rs = (w >> 21) & 31
            slot = None; lw_a = None
            for j in range(idx - 1, max(-1, idx - 5), -1):
                pw = struct.unpack_from('<I', code, j * 4)[0]
                pop = pw >> 26
                if pop in (0x0, 0x1, 0x2, 0x3): break
                if pop == 0x23:  # lw rt, imm(base)
                    prt = (pw >> 16) & 31
                    if prt == rs:
                        imm = pw & 0xffff
                        if imm & 0x8000: imm -= 0x10000
                        if imm >= 0 and imm % 4 == 0:
                            slot = imm // 4; lw_a = a + j * 4
                        break
            u = post_call_use(q, end)
            if u:
                jalr_sites.append((a, q, slot, u, rs, lw_a))
        elif is_j(w):
            t = jtarget(q, w)
            if t != a and t in ASET:
                # tail jump if control leaves this function (not internal jump)
                if not (a <= t < end):
                    tail_edges.append((a, t, q))
                # also end-of-function j can be followed by nop placement; collected above
    # explicit jr ra exits are returns; tail j handled by target outside

# ---- tail propagation: caller requires result of A; A tail-jumps to B => B's result counts
req = dict(direct_use)
req_evidence = {k: list(v) for k, v in direct_evidence.items()}
changed = True
while changed:
    changed = False
    for A, B, jq in tail_edges:
        if A in req:
            m = req[A]
            old = req.get(B, 0)
            if m & ~old:
                req[B] = old | m
                req_evidence.setdefault(B, []).append(('tail', A, jq, m))
                changed = True

# ---- data tables: runs of >=2 function addresses; slot index relative to run start
table_slots = {}     # func addr -> list of (table base, slot index)
# scan all loaded segments (code/rodata/data); read words
for v, o, sz, fl in SEGS:
    data = E[o:o + sz - (sz % 4)]
    nw = len(data) // 4
    i = 0
    while i < nw:
        val = struct.unpack_from('<I', data, i * 4)[0]
        if val in ASET and val != 0:
            j = i
            while j < nw:
                vv = struct.unpack_from('<I', data, j * 4)[0]
                if vv in ASET and vv != 0:
                    j += 1
                else:
                    break
            if j - i >= 2:
                base = v + i * 4
                for k in range(i, j):
                    fa = struct.unpack_from('<I', data, k * 4)[0]
                    table_slots.setdefault(fa, []).append((base, k - i))
            i = j
        else:
            i += 1

# ---- indirect possible: jalr through slot N, post-use v0/f0
possible = {}
possible_evidence = {}
for caller, q, slot, u, reg, lw_a in jalr_sites:
    # use v0 or f0 primarily; any return reg read counts
    if not (u & 7): continue
    if slot is None: continue
    for fa, entries in table_slots.items():
        for base, si in entries:
            if si == slot:
                old = possible.get(fa, 0)
                possible[fa] = old | u
                possible_evidence.setdefault(fa, []).append((caller, q, slot, u, base))

# ---- C source return audit
def strip_c(src):
    src = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), src, flags=re.S)
    src = re.sub(r'//[^\n]*', '', src)
    # blank string literals (keep newlines)
    src = re.sub(r'"(?:\\.|[^"\\])*"', lambda m: '""', src)
    return src

def top_defs(src):
    """find top-level function definitions: (ret, name, body_start, body_end, sig)."""
    # remove preprocessor lines while preserving newlines
    txt = re.sub(r'^[ \t]*#[^\n]*', '', src, flags=re.M)
    out = []
    # find brace blocks starting from patterns at line starts/statements
    # scan for identifier( ... ) { at brace depth 0
    depth = 0; i = 0; n = len(txt)
    # simpler regex iteration: find candidate signature ending with ) { where preceding chars after last ; or } are not control
    pat = re.compile(r'([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*\{', re.M)
    for m in pat.finditer(txt):
        # ensure this is not inside a function: compute brace depth at m.start()
        depth = txt.count('{', 0, m.start()) - txt.count('}', 0, m.start())
        if depth != 0: continue
        ret = m.group(1).strip(); name = m.group(2)
        if ret in ('if','for','while','switch','else','do'): continue
        # find matching close brace
        d = 1; p = m.end()
        while p < n and d:
            c = txt[p]
            if c == '{': d += 1
            elif c == '}': d -= 1
            p += 1
        out.append((ret, name, m.end(), p - 1, m.group(0)))
    return out

def classify_cret(t):
    t = re.sub(r'\b(const|volatile|static|inline|extern|register)\b', '', t)
    t = t.replace('*', '*').strip()
    if t == 'void': return 'void', 0
    if '*' in t: return 'ptr', 32
    tl = re.sub(r'\s+', ' ', t).strip()
    low = tl.lower()
    if re.search(r'\b(float|double)\b', low): return ('f64' if 'double' in low else 'f32'), (64 if 'double' in low else 32)
    if re.search(r'\b(u?int64_t|u?int64|uint64|long\s+long|unsigned\s+long\s+long|s64|u64|int64)\b', low): return 'u64', 64
    if re.search(r'\b(u?int8_t|uint8|int8|u8|s8|char|unsigned\s+char|signed\s+char|bool|_Bool)\b', low): return 'u8', 8
    if re.search(r'\b(u?int16_t|uint16|int16|u16|s16|short|unsigned\s+short)\b', low): return 'u16', 16
    if re.search(r'\b(u?int32_t|uint32|int32|u32|s32|int|unsigned|long|size_t|ssize_t|intptr_t)\b', low): return 'u32', 32
    # typedefs named *_t or GT ones unknown
    return 'unknown', 0

def return_info(body):
    """returns: list of (expr, kind, width), missing flag, miscast."""
    out = []
    for m in re.finditer(r'\breturn\b([^;{}]*);', body):
        e = m.group(1).strip()
        if not e:
            out.append((e, 'missing', 0)); continue
        if e.startswith(';'):
            out.append(('', 'missing', 0)); continue
        ck = cw = None
        cm = re.match(r'^\(\s*(const\s+)?(unsigned\s+|signed\s+)?(char|short|int|long|void|float|double|u8|s8|u16|s16|u32|s32|u64|s64|bool|size_t|intptr_t|uintptr_t|[A-Z]\w*)\s*(\*+)?\s*\)', e)
        if cm:
            ck, cw = classify_cret((cm.group(2) or '') + (cm.group(3) or '') + (' *' if cm.group(4) else ''))
            rest = e[cm.end():]
        else:
            rest = e
        # obvious float literal suffix
        if re.search(r'(?<![\w.])\d+\.\d*(?:[eE][+-]?\d+)?[fF]?\b', rest) and ('.' in rest or re.search(r'\d+\.\d*[fF]\b', rest)):
            lk, lw = 'f32', 32
        elif cm:
            lk, lw = ck, cw
        else:
            lk, lw = None, None
        out.append((e, lk, lw))
    return out

def ret_expected_mask(kind, width):
    if kind == 'void': return 0
    if kind in ('f32','f64'): return 4
    if kind == 'u64': return 3
    if kind == 'ptr': return 1
    if kind == 'u8': return 1 | 8   # low bit + width flag
    if kind == 'u16': return 1 | 16
    if kind == 'u32': return 1
    return 7

def audit_c(addr):
    path = MANIFEST.get(addr)
    if not path: return None
    fp = ROOT / path
    try: raw = fp.read_text(errors='replace')
    except OSError: return None
    src = strip_c(raw)
    defs = top_defs(src)
    if not defs: return None
    hx = '%08x' % addr
    cand = [d for d in defs if hx in d[1].lower()]
    if not cand:
        if len(defs) == 1: cand = defs
        else:
            # name usually matches file basename
            bn = fp.stem.lower()
            cand = [d for d in defs if d[1].lower() in bn or bn in d[1].lower()]
            if not cand: cand = [defs[-1]]
    ret, name, bs, be, sig = cand[0]
    ck, cw = classify_cret(ret)
    rets = return_info(src[bs:be])
    return {'file': str(path), 'name': name, 'ret': ret.strip(), 'ck': ck, 'cw': cw, 'rets': rets, 'nret': len(rets)}

# ---- combine and report suspicious
def reasons_for(ci, use):
    ck, cw = ci['ck'], ci['cw']
    reasons = []
    if ck == 'void' and use:
        reasons.append('void_C_but_caller_uses_' + ''.join(x for b,x in ((1,'v0'),(2,'v1'),(4,'f0')) if use&b))
    elif ck in ('f32','f64') and (use & 3):
        reasons.append('float_C_but_caller_uses_int')
    elif ck not in ('f32','f64','void','unknown') and (use & 4):
        reasons.append('int_C_but_caller_uses_f0')
    if cw and cw < 32 and (use & 1) and ck not in ('void','unknown'):
        reasons.append(f'{ck}_width{cw}_caller_uses_v0_32')
    if ck not in ('u64','unknown','void') and (use & 2):
        reasons.append('caller_uses_v1_high_for_32bit_C')
    for e, ek, ew in ci['rets']:
        if ck == 'void' and ek != 'missing':
            reasons.append('void_C_returns_value')
        if ck != 'void' and ck != 'unknown' and ek == 'missing':
            reasons.append('nonvoid_C_missing_value')
        if ek and ck != 'unknown' and ek != 'missing' and ck != 'void':
            if ek != ck and not (ek in ('u8','u16','u32','ptr') and ck in ('u8','u16','u32','ptr')):
                reasons.append(f'return_kind_{ek}_decl_{ck}')
            elif ew and cw and ew != cw and ek in ('u8','u16','u32','u64','f32','f64'):
                reasons.append(f'return_width_{ew}_decl_{cw}')
    return sorted(set(reasons))

rows = []
cache = {}
for a in sorted(set(req) | set(possible)):
    duse = req.get(a, 0)
    puse = possible.get(a, 0)
    if not (duse or puse): continue
    ci = cache.get(a) or audit_c(a)
    cache[a] = ci
    if not ci: continue
    dr = reasons_for(ci, duse) if duse else []
    pr = reasons_for(ci, puse) if puse else []
    if not (dr or pr): continue
    ev = []
    if a in direct_evidence: ev.append('direct:' + ','.join(f'{c}:{q:#x}' for c,q,u in direct_evidence[a][:5]))
    if a in possible_evidence: ev.append('jalr-slot:' + ','.join(f'{c}:{q:#x}:s{sl}' for c,q,sl,u,b in possible_evidence[a][:5]))
    if a in req_evidence and a not in direct_evidence: ev.append('tail:' + ','.join(str(x[1]) for x in req_evidence[a][:4]))
    cls = 'both' if dr and pr else ('direct' if dr else 'possible')
    reasons = []
    if dr: reasons.append('D:' + ','.join(dr))
    if pr: reasons.append('P:' + ','.join(pr))
    rows.append((a, cls, duse, puse, ci['ret'].replace('\t',' '), ci['name'], ci['file'], ';'.join(reasons), ';'.join(ev)))

out = ROOT / 'work/lanes/divisions/returns_auto.tsv'
out.parent.mkdir(parents=True, exist_ok=True)
with out.open('w') as f:
    f.write('# addr\tclass\tuse_direct\tuse_possible\tC_type\tname\tfile\treasons\tevidence\n')
    for r in rows:
        f.write('\t'.join([f'{r[0]:#010x}', r[1], str(r[2]), str(r[3])] + list(r[4:])) + '\n')
print('functions', len(ADDRS), 'direct_use', len(direct_use), 'tail_edges', len(tail_edges),
      'jalr_use_sites', len(jalr_sites), 'possible_funcs', len(possible), 'candidates', len(rows),
      'direct_rows', sum(1 for r in rows if r[1] in ('direct','both')))
for r in rows:
    if r[1] in ('direct','both'):
        print(f'{r[0]:#010x}\t{r[1]}\td={r[2]}\tp={r[3]}\t{r[4]}\t{r[5]}\t{r[7]}\t{r[8]}')
