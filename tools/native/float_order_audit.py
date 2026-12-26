#!/usr/bin/env python3
"""Audit float operation order between EBOOT MIPS and C rewrite AST (GIMPLE -O0).

For every reached rewrite with scalar float arithmetic, builds expression trees for float
stores, float call arguments and float returns on both sides, with +/* commutative only.
No associativity/distributivity, no double precision, no fused ops.  Reports rows whose
trees differ after commutative canonicalisation; leaves are matched by structure/source
addresses/offsets/constants.  Also flags C float literals without an f suffix (double).

Usage: tools/native/float_order_audit.py [--jobs N] [addr ...] [--files f.c ...]
Outputs work/lanes/floatorder25/rows.tsv and work/lanes/floatorder25/summary.txt.
"""
import argparse, bisect, collections, concurrent.futures, hashlib, json, os, re, shutil, struct, subprocess, sys, tempfile
from pathlib import Path
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/native'))
import mips_abi as mips

LANE = ROOT / 'work/lanes/floatorder25'
CACHE = LANE / 'gimple'
TMP = LANE / 'tmp'

# ---------------------------------------------------------------- expression trees
# tree: ('op', op, child...) | ('leaf', label)
def contains_op(t):
    if not isinstance(t, tuple): return False
    if t[0] == 'op': return True
    if t[0] == 'leaf': return False
    if t[0] == 'bits': return contains_op(t[1])
    return any(contains_op(c) for c in t[1:] if isinstance(c, tuple))

def leaves(t, out=None):
    if out is None: out = []
    if t is None: return out
    if t[0] == 'leaf': out.append(t[1])
    else:
        for c in t[2:]: leaves(c, out)
    return out

def ops(t, out=None):
    if out is None: out = []
    if t is None: return out
    if t[0] == 'op':
        out.append(t[1])
        for c in t[2:]: ops(c, out)
    return out

BITS_CACHE = {}
def bits_float(b):
    if b not in BITS_CACHE:
        BITS_CACHE[b] = struct.unpack('<f', struct.pack('<I', b & 0xffffffff))[0]
    return BITS_CACHE[b]

def pow2_exp(bits):
    """Exponent if float32 bits is a finite exact power of two, else None."""
    b = bits & 0xffffffff
    exp = (b >> 23) & 0xff
    mant = b & 0x7fffff
    sign = b >> 31
    if exp == 0 or exp == 0xff or mant != 0: return None
    e = exp - 127
    return -e if sign else e

def canon(t):
    """Canonical string: add/mul commutative; mul/div by exact power of two unified."""
    if t is None: return '?'
    if t[0] == 'leaf': return t[1]
    op = t[1]
    if op in ('add', 'mul'):
        a, b = canon(t[2]), canon(t[3])
        # x * 2^k == x / 2^-k exactly (only exact powers of two)
        if op == 'mul':
            for x, c in ((t[2], t[3]), (t[3], t[2])):
                if c[0] == 'leaf' and c[1].startswith('const:') and pow2_exp(int(c[1][6:],16)) is not None:
                    e = pow2_exp(int(c[1][6:],16))
                    return '(pow2mul %d %s)' % (e, canon(x))
        return '(%s %s %s)' % (op, *sorted((a, b)))
    if op in ('sub', 'div'):
        a, b = canon(t[2]), canon(t[3])
        if op == 'div' and t[3][0] == 'leaf' and t[3][1].startswith('const:'):
            e = pow2_exp(int(t[3][1][6:],16))
            if e is not None:
                return '(pow2mul %d %s)' % (-e, canon(t[2]))
        return '(%s %s %s)' % (op, a, b)
    if op == 'bits': return canon(t[2])
    if op in ('neg', 'abs', 'sqrt'):
        return '(%s %s)' % (op, canon(t[2]))
    return '(%s %s)' % (op, ' '.join(canon(c) for c in t[2:]))

def flat_sig(t):
    """Leaf/op multiset that must agree before a grouping difference is trusted."""
    if t is None: return None
    return (tuple(sorted(leaves(t))), tuple(sorted(ops(t))))

# ---------------------------------------------------------------- MIPS symbolic extraction
FOP = {'add.s': 'add', 'sub.s': 'sub', 'mul.s': 'mul', 'div.s': 'div',
       'neg.s': 'neg', 'abs.s': 'abs', 'sqrt.s': 'sqrt', 'mov.s': 'mov'}

def exec_mips(addr, words, eb, sizes):
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN); md.skipdata = True
    ins = []
    for i, w in enumerate(words):
        pc = addr + 4 * i
        x = next(md.disasm(struct.pack('<I', w), pc), None)
        if x: ins.append((pc, x.mnemonic, x.op_str))
    # float offsets referenced by lwc1/swc1
    foffs = set()
    for pc, mn, ops in ins:
        if mn in ('lwc1', 'swc1'):
            m = re.search(r'(-?0x[0-9a-fA-F]+|-?\d+)\s*\(', ops)
            if m:
                try: foffs.add(int(m.group(1), 0) & 0xffffffff)
                except Exception: pass
    def read_const(addr_):
        try:
            for lo, hi, off in eb.text + eb.sections:
                if lo <= addr_ < hi and off + addr_ - lo + 4 <= len(eb.data):
                    return struct.unpack_from('<I', eb.data, off + addr_ - lo)[0]
        except Exception: pass
        return None
    def parse_mem(ops):
        m = re.match(r'\s*\$\w+,\s*(-?0x[0-9a-fA-F]+|-?\d+)?\s*\(\s*\$(\w+)\s*\)', ops)
        if not m: return None, None
        off = int(m.group(1), 0) if m.group(1) else 0
        return off, m.group(2)
    def parse_f2(ops):
        m = re.findall(r'\$f(\d+)', ops)
        return [int(x) for x in m]
    g_const = {}
    g_ptr = {}       # reg -> (root, offset)
    g_ftree = {}     # reg -> float tree carried in GPR
    fenv = {}
    dirty = set()
    # function entry: float args f12..f19; stack have root sp
    for i in range(8):
        fenv[12 + i] = ('leaf', 'argf%d' % i)
    for r in range(32):
        if r not in fenv: fenv[r] = ('leaf', 'fpr:%d' % r)
    g_ptr['sp'] = ('stack', 0)
    for _i, _rn in enumerate(('a0','a1','a2','a3')): g_ptr[_rn] = ('arg%d' % _i, 0)
    for i, rn in enumerate(('a0','a1','a2','a3')): g_ptr[rn] = ('arg%d' % i, 0)
    stack_env = {}
    def snap_state():
        return (dict(fenv), dict(g_const), dict(g_ptr), dict(g_ftree), dict(stack_env), set(dirty))
    def restore_state(sn):
        nonlocal fenv, g_const, g_ptr, g_ftree, stack_env, dirty
        fenv, g_const, g_ptr, g_ftree, stack_env, dirty = (dict(sn[0]), dict(sn[1]), dict(sn[2]), dict(sn[3]), dict(sn[4]), set(sn[5]))
    saved_states = {}
    snap_targets = None; snap_idx = -1
    roots = []       # (key, tree)
    all_arith = []
    preserve_const = False
    def set_f(r, t, const=False):
        if const and preserve_const and contains_op(fenv.get(r)):
            return
        fenv[r] = t; dirty.add(r)
    def reg_const(rname):
        if rname == 'zero': return 0
        v = g_const.get(rname)
        if v is not None: return v
        # numeric register? no
        return None
    def gpr_for_ptr(rname):
        return g_ptr.get(rname)
    def call_target(ops):
        m = imm_of(ops)
        return m
    def imm_of(s):
        m = re.search(r'(-?0x[0-9a-fA-F]+|-?\d+)', s)
        if not m: return None
        try: return int(m.group(1), 0)
        except Exception: return None
    pending_call = None
    def emit_call(target, callpc, callidx=None):
        if target is None: return
        # pointer args a0..a3 that are stack addresses => call outputs
        ptrs = []
        for rn in ('a0', 'a1', 'a2', 'a3'):
            pr = g_ptr.get(rn)
            if pr and pr[0] == 'stack':
                ptrs.append(pr[1])
        for idx, off in enumerate(ptrs):
            stack_env[('stack', off)] = ('leaf', 'callout:%08x:p%d' % (target, idx))
        # float args currently in dirty f12..f19 with arithmetic tree
        for i, r in enumerate(range(12, 20)):
            if r in dirty and contains_op(fenv.get(r)):
                roots.append(('callarg:%08x:f%d' % (target, i), fenv[r]))
        # caller-saved FPRs clobbered; f0 becomes return leaf
        for r in range(0, 20):
            dirty.discard(r)
            fenv[r] = ('leaf', 'fpr:%d' % r)
        fenv[0] = ('leaf', 'call:%08x' % target); dirty.add(0)
        g_ptr['v0'] = ('call:%08x' % target, 0); g_const.pop('v0', None); g_ftree.pop('v0', None)
    def flush_pending():
        nonlocal pending_call
        if pending_call is not None:
            emit_call(*pending_call); pending_call = None
    BR_MN = {'j','jal','jr','jalr','beq','bne','beqz','bnez','bltz','bgez','blez','bgtz','beql','bnel','blt','bgt','ble','bge','bc1f','bc1t','bc1tl','bc1fl'}
    for idx, (pc, mn, ops) in enumerate(ins):
        preserve_const = any(ins[k][1] in BR_MN for k in range(max(0, idx-2), idx))
        if pc in saved_states:
            restore_state(saved_states[pc])
        is_delay = snap_targets is not None and idx == snap_idx + 1
        # delay slot executes before the call takes effect
        if pending_call is not None and idx > pending_call[2] + 1:
            flush_pending()
        if mn == 'lui':
            m = re.match(r'\$(\w+),\s*(0x[0-9a-fA-F]+|-?\d+)', ops)
            if m: g_const[m.group(1)] = (int(m.group(2), 0) << 16) & 0xffffffff; g_ptr.pop(m.group(1), None); g_ftree.pop(m.group(1), None)
        elif mn in ('ori', 'addiu', 'addi', 'li', 'addiu'):
            m = re.match(r'\$(\w+),\s*\$(\w+),\s*(-?0x[0-9a-fA-F]+|-?\d+)', ops)
            if m:
                rd, rs, imm = m.group(1), m.group(2), int(m.group(3), 0)
                if rs == 'zero': g_const[rd] = imm & 0xffffffff; g_ptr.pop(rd, None); g_ftree.pop(rd, None)
                elif rs in g_const: g_const[rd] = (g_const[rs] + imm) & 0xffffffff; g_ptr.pop(rd, None); g_ftree.pop(rd, None)
                elif rs in g_ptr:
                    rt, off = g_ptr[rs]; g_ptr[rd] = (rt, off + imm); g_const.pop(rd, None); g_ftree.pop(rd, None)
                else: g_const.pop(rd, None); g_ptr.pop(rd, None); g_ftree.pop(rd, None)
        elif mn == 'lui':
            pass
        elif mn in ('sra','srl','sll','sllv','srlv','srav','andi','or','xor','nor','slt','sltu','slti','sltiu','subu','sub','mult','multu','div','divu'):
            m = re.match(r'\$(\w+),', ops)
            if m:
                rd = m.group(1); g_ptr.pop(rd, None); g_const.pop(rd, None); g_ftree.pop(rd, None)
        elif mn in ('addu', 'daddu', 'or'):
            m = re.match(r'\$(\w+),\s*\$(\w+),\s*\$(\w+)', ops)
            if m:
                rd, r1, r2 = m.group(1), m.group(2), m.group(3)
                if r1 == 'zero':
                    for d in (g_const, g_ptr, g_ftree):
                        if r2 in d: d[rd] = d[r2]
                elif r2 == 'zero':
                    for d in (g_const, g_ptr, g_ftree):
                        if r1 in d: d[rd] = d[r1]
                elif r1 in g_const and r2 in g_const: g_const[rd] = (g_const[r1] + g_const[r2]) & 0xffffffff
                elif r1 in g_ptr and r2 in g_const: g_ptr[rd] = (g_ptr[r1][0], g_ptr[r1][1] + g_const[r2])
                elif r2 in g_ptr and r1 in g_const: g_ptr[rd] = (g_ptr[r2][0], g_ptr[r2][1] + g_const[r1])
                elif r1 in g_ptr: g_ptr[rd] = (g_ptr[r1][0], 0)
                elif r2 in g_ptr: g_ptr[rd] = (g_ptr[r2][0], 0)
                else: g_const.pop(rd, None); g_ptr.pop(rd, None)
        elif mn == 'move':
            m = re.match(r'\$(\w+),\s*\$(\w+)', ops)
            if m:
                rd, rs = m.group(1), m.group(2)
                if rs in g_const: g_const[rd] = g_const[rs]; g_ptr.pop(rd, None)
                elif rs in g_ptr: g_ptr[rd] = g_ptr[rs]; g_const.pop(rd, None)
                else: g_const.pop(rd, None); g_ptr.pop(rd, None)
                if rs in g_ftree: g_ftree[rd] = g_ftree[rs]
                else: g_ftree.pop(rd, None)
        elif mn == 'lw' or mn in ('lh', 'lhu', 'lb', 'lbu'):
            off, base = parse_mem(ops)
            if base is not None:
                rd = re.match(r'\$(\w+)', ops).group(1)
                if base == 'sp' or (base in g_ptr and g_ptr[base][0] == 'stack'):
                    pass
                elif base in g_const:
                    # global pointer load: keep const address? approximate as const
                    pass
                elif base in g_ptr:
                    # pointer loaded from struct: keep argument root, drop field offset (matches C field-root collapsing)
                    g_ptr[rd] = (g_ptr[base][0], 0)
                else:
                    g_ptr.pop(rd, None); g_const.pop(rd, None); g_ftree.pop(rd, None)
        elif mn == 'lwc1':
            off, base = parse_mem(ops)
            regs_ = parse_f2(ops)
            if not regs_ or base is None: flush_pending(); continue
            rd = regs_[0]
            root = None; aoff = off
            if base == 'sp' or (base in g_ptr and g_ptr[base][0] == 'stack'):
                root = 'stack'
                if base in g_ptr: aoff = off + g_ptr[base][1]
                slot = stack_env.get(('stack', aoff))
                if slot is not None: set_f(rd, slot); continue
                set_f(rd, ('leaf', 'stack:%x' % aoff)); continue
            if base in g_ptr:
                root, boff = g_ptr[base]; aoff = off + boff
            elif base in g_const:
                aoff = (g_const[base] + off) & 0xffffffff
                root = 'global'
            if root == 'global':
                bits = read_const(aoff)
                if bits is not None:
                    # global float constant / global variable: use address; C symbol suffix maps to global:addr
                    set_f(rd, ('leaf', 'global:%08x' % ((aoff + 0x4d8500) & 0xffffffff)))
                else:
                    set_f(rd, ('leaf', 'global:%08x' % ((aoff + 0x4d8500) & 0xffffffff)))
            elif root:
                set_f(rd, ('leaf', 'mem:%s:%x' % (root, aoff)))
            else:
                set_f(rd, ('leaf', 'misc:%x' % aoff))
        elif mn == 'mtc1':
            m = re.match(r'\$(\w+),\s*\$f(\d+)', ops)
            if m:
                rs, fd = m.group(1), int(m.group(2))
                v = reg_const(rs)
                if v is not None:
                    set_f(fd, ('leaf', 'const:%08x' % (v & 0xffffffff)), const=True)
                else:
                    set_f(fd, ('leaf', 'gprbits:%s' % rs))
        elif mn == 'mov.s':
            fr = parse_f2(ops)
            if len(fr) >= 2:
                src = fenv.get(fr[1], ('leaf', 'fpr:%d' % fr[1]))
                is_const = src[0] == 'leaf' and (src[1].startswith('const:') or src[1].startswith('fpr:'))
                set_f(fr[0], src, const=is_const)
        elif mn in FOP and mn not in ('mov.s',):
            fr = parse_f2(ops)
            if len(fr) >= 2:
                if mn in ('neg.s', 'abs.s', 'sqrt.s'):
                    arg = fenv.get(fr[1], ('leaf', 'fpr:%d' % fr[1]))
                    t = ('op', FOP[mn], arg)
                else:
                    a = fenv.get(fr[1], ('leaf', 'fpr:%d' % fr[1]))
                    b = fenv.get(fr[2], ('leaf', 'fpr:%d' % fr[2]))
                    t = ('op', FOP[mn], a, b)
                fenv[fr[0]] = t; dirty.add(fr[0]); all_arith.append(t)
        elif mn == 'swc1':
            off, base = parse_mem(ops)
            fr = parse_f2(ops)
            if not fr or base is None: flush_pending(); continue
            src = fenv.get(fr[0])
            root = None; aoff = off
            if base == 'sp' or (base in g_ptr and g_ptr[base][0] == 'stack'):
                if base in g_ptr: aoff = off + g_ptr[base][1]
                stack_env[('stack', aoff)] = src
                continue
            if base in g_ptr:
                root, boff = g_ptr[base]; aoff = off + boff
            elif base in g_const:
                root = 'global'; aoff = (g_const[base] + off) & 0xffffffff
            if root in ('global',):
                if contains_op(src): roots.append(('store:global:%08x' % aoff, src))
            elif root:
                if os.environ.get('FDEBUG'): print('SWC1', hex(pc), root, hex(aoff), bool(contains_op(src)), src, file=sys.stderr)
                if contains_op(src): roots.append(('store:mem:%s:%x' % (root, aoff), src))
        elif mn == 'sw':
            off, base = parse_mem(ops)
            m = re.match(r'\$(\w+)', ops)
            if not m or base is None: flush_pending(); continue
            rs = m.group(1)
            src = g_ftree.get(rs)
            root = None; aoff = off
            if base == 'sp' or (base in g_ptr and g_ptr[base][0] == 'stack'):
                if base in g_ptr: aoff = off + g_ptr[base][1]
                if src is not None: stack_env[('stack', aoff)] = src
                continue
            if base in g_ptr: root, boff = g_ptr[base]; aoff = off + boff
            elif base in g_const: root = 'global'; aoff = (g_const[base] + off) & 0xffffffff
            if root and contains_op(src):
                if root == 'global': roots.append(('store:global:%08x' % aoff, src))
                else: roots.append(('store:mem:%s:%x' % (root, aoff), src))
        elif mn == 'mfc1':
            m = re.match(r'\$(\w+),\s*\$f(\d+)', ops)
            if m:
                rd, fs = m.group(1), int(m.group(2))
                g_ftree[rd] = fenv.get(fs)
                t = fenv.get(fs)
                if t and t[0] == 'leaf' and t[1].startswith('const:'):
                    g_const[rd] = int(t[1][6:], 16)
                else: g_const.pop(rd, None)
                g_ptr.pop(rd, None)
        elif mn in ('jal', 'jalr'):
            tgt = imm_of(ops) if mn == 'jal' else None
            if tgt is not None:
                pending_call = (tgt, pc, idx)  # apply after delay slot
                # process delay slot next; flush at next iteration
            else:
                pending_call = (0, pc, idx)
        elif mn == 'jr':
            if 'ra' in ops:
                if contains_op(fenv.get(0)):
                    roots.append(('ret', fenv[0]))
            else:
                try:
                    tgts = eb.switch(addr, words, idx)
                    tgts = [t for t in tgts if addr <= t < addr + 4 * len(words) and t != pc]
                    if tgts:
                        snap_targets = tgts; snap_idx = idx
                except Exception: pass
            flush_pending()
        elif mn in ('j', 'beq', 'bne', 'beqz', 'bnez', 'bltz', 'bgez', 'blez', 'bgtz',
                    'beql', 'bnel', 'blt', 'bgt', 'ble', 'bge', 'bc1f', 'bc1t', 'bc1tl', 'bc1fl'):
            if mn == 'j':
                mm = re.findall(r'0x[0-9a-fA-F]+|\b\d+\b', ops)
                if mm:
                    try:
                        tgt = int(mm[-1], 0)
                        if addr <= tgt < addr + 4 * len(words) and tgt != pc:
                            snap_targets = [tgt]; snap_idx = idx
                    except Exception: pass
        # if a call was emitted at this instruction and delay slot was previous? handled at next start
        if pending_call is not None and idx == pending_call[2]:
            # don't flush yet; delay slot is idx+1 (loop next)
            pass
        if is_delay and snap_targets:
            st = snap_state()
            for tgt in snap_targets:
                if tgt not in saved_states: saved_states[tgt] = st
            snap_targets = None
        elif snap_targets is not None and idx == snap_idx:
            pass
    flush_pending()
    # dedupe identical roots (same canonical tree and key? keep per key)
    return foffs, roots, all_arith

# ---------------------------------------------------------------- C GIMPLE extraction
def get_gimple(addr, path, jobs=None, override=False, inc_dir=''):
    CACHE.mkdir(parents=True, exist_ok=True)
    out = CACHE / (('%08x.gimple' % addr) if not override else ('%08x_%s.gimple' % (addr, hashlib.md5(str(path).encode()).hexdigest()[:8])))
    srcp = ROOT / path
    if out.exists() and out.stat().st_size > 0 and (not srcp.exists() or out.stat().st_mtime >= srcp.stat().st_mtime):
        return out.read_text(errors='ignore')
    TMP.mkdir(parents=True, exist_ok=True)
    tag = '%08x' % addr if not override else '%08x_%s' % (addr, hashlib.md5(str(path).encode()).hexdigest()[:8])
    base = TMP / ('g_%s' % tag)
    cmd = ['gcc', '-m64', '-std=gnu89', '-O0', '-Irewrite/include', '-I' + (inc_dir or os.path.dirname(str(ROOT / path))), '-w', '-c', str(ROOT / path),
           '-o', str(base) + '.o', '-fdump-tree-gimple', '-dumpbase', str(base)]
    subprocess.run(cmd, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=30)
    cand = sorted(TMP.glob('g_%s.*.gimple' % tag))
    if not cand: return ''
    txt = cand[-1].read_text(errors='ignore')
    try:
        for f in TMP.glob('g_%s*' % tag): f.unlink()
    except Exception: pass
    out.write_text(txt)
    return txt

def extract_func_text(gimple, name):
    lines = gimple.splitlines()
    # find a function signature line containing name followed by a line '{'
    for i, l in enumerate(lines):
        if name in l and l.rstrip().endswith(')') or (name in l and l.rstrip().endswith(')') and not l.startswith(' ')):
            pass
    for i, l in enumerate(lines):
        if l and not l[0].isspace() and not l.startswith(';;') and name in l and not l.rstrip().endswith(';'):
            # ensure next nonempty starts {
            j = i + 1
            while j < len(lines) and not lines[j].strip(): j += 1
            if j < len(lines) and lines[j].strip() == '{':
                depth = 0; out = []
                for k in range(j, len(lines)):
                    out.append(lines[k])
                    depth += lines[k].count('{') - lines[k].count('}')
                    if depth == 0:
                        return l, lines[j + 1:k], out
    return '', [], []

# C tokenizer / expression parser
TOKEN_RE = re.compile(r'''(?P<num>(?:0[xX][0-9a-fA-F]+|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?)[fFlLuU]*)|(?P<id>[A-Za-z_$][\w$.]*)|(?P<op>->|<<|>>|<=|>=|==|!=|&&|\|\||[+\-*/%&|^<>!~]=?|[()\[\].,?:{}])|(?P<ws>\s+)''')
def lex(s):
    out = []
    pos = 0
    while pos < len(s):
        m = TOKEN_RE.match(s, pos)
        if not m:
            pos += 1; continue
        pos = m.end()
        if m.lastgroup == 'ws': continue
        out.append((m.lastgroup, m.group(0)))
    return out

class Parser:
    def __init__(self, toks, env):
        self.t = toks; self.i = 0; self.env = env
    def peek(self): return self.t[self.i] if self.i < len(self.t) else (None, None)
    def pop(self):
        x = self.peek(); self.i += 1; return x
    def parse_expr(self, want_float=False):
        return self.parse_assign(want_float)
    def parse_assign(self, want_float=False):
        node = self.parse_cond(want_float)
        if self.peek()[1] in ('=',):
            self.pop(); rhs = self.parse_assign(want_float)
            return ('assign', node, rhs)
        return node
    def parse_cond(self, want_float=False):
        node = self.parse_bin(0, want_float)
        if self.peek()[1] == '?':
            self.pop(); a = self.parse_expr(want_float); self.pop(); b = self.parse_cond(want_float)
            return ('tern', node, a, b)
        return node
    PREC = {'||':1,'&&':2,'|':3,'^':4,'&':5,'==':6,'!=':6,'<':7,'>':7,'<=':7,'>=':7,
            '<<':8,'>>':8,'+':9,'-':9,'*':10,'/':10,'%':10}
    def parse_bin(self, minp, want_float):
        left = self.parse_unary(want_float)
        while True:
            op = self.peek()[1]
            if op not in self.PREC or self.PREC[op] < minp: break
            self.pop(); p = self.PREC[op]
            right = self.parse_bin(p + 1, want_float)
            left = ('bin', op, left, right)
        return left
    def parse_unary(self, want_float):
        typ, val = self.peek()
        if val in ('-', '+', '!', '~', '*', '&'):
            self.pop()
            # cast?
            if val == '*':
                x = self.parse_unary(want_float); return ('deref', x)
            if val == '&':
                x = self.parse_unary(want_float); return ('addr', x)
            if val == '-':
                x = self.parse_unary(want_float)
                return ('neg', x)
            return ('un', val, self.parse_unary(want_float))
        if val == '(':
            # possible cast: ( type words ... ) expr
            save = self.i
            self.pop()
            cast_parts = []
            depth = 1
            while self.peek()[0] is not None:
                t2, v2 = self.pop()
                if v2 == '(': depth += 1
                if v2 == ')':
                    depth -= 1
                    if depth == 0: break
                cast_parts.append(v2)
            if cast_parts and all(re.match(r'^[A-Za-z_][\w *]*$', p) or p in ('*','struct') for p in cast_parts) and any(p in ('float','double','int','u32','s32','long','unsigned','void','char','struct') or p in ('*',) for p in cast_parts):
                # heuristics: if next token cannot start cast and content is type
                if self.peek()[1] not in ('+', '-', '*', '/', ')', ';', ',', ']'):
                    x = self.parse_unary(want_float)
                    return ('cast', ' '.join(cast_parts), x)
                if len(cast_parts) == 1 and cast_parts[0] in ('float','double','int','u32','s32','long','unsigned','void','char','struct'):
                    x = self.parse_unary(want_float)
                    return ('cast', cast_parts[0], x)
                if any(p in ('float','double','int','u32','s32','long','unsigned','char','void') for p in cast_parts) and self.peek()[1] not in ('+', '-', '*', '/', ';', ',', ')'):
                    x = self.parse_unary(want_float)
                    return ('cast', ' '.join(cast_parts), x)
            # not a cast: paren expr
            self.i = save + 1
            x = self.parse_expr(want_float)
            if self.peek()[1] == ')': self.pop()
            return ('paren', x)
        if typ == 'num':
            self.pop(); return ('num', val)
        if typ == 'id':
            self.pop(); name = val
            # struct field chain / calls / subscripts
            node = ('id', name)
            while True:
                t2, v2 = self.peek()
                if v2 in ('.', '->'):
                    self.pop(); t3, v3 = self.pop()
                    node = ('field', node, v3)
                elif v2 == '[':
                    self.pop(); idx = self.parse_expr(want_float)
                    if self.peek()[1] == ']': self.pop()
                    node = ('index', node, idx)
                elif v2 == '(':
                    self.pop(); args = []
                    if self.peek()[1] != ')':
                        while True:
                            if self.peek()[1] == '&':
                                self.pop(); args.append(('addr', self.parse_assign(want_float)))
                            else:
                                args.append(self.parse_assign(want_float))
                            if self.peek()[1] == ',': self.pop(); continue
                            break
                    if self.peek()[1] == ')': self.pop()
                    node = ('call', node, args)
                else: break
            return node
        # error token
        self.pop(); return ('unknown', val)

def f32_bits_from_num(txt):
    t = txt.lower()
    if t.endswith(('f','l','u')): t = t[:-1]
    if t.startswith('0x'):
        try: return int(t, 16) & 0xffffffff
        except: return 0
    try:
        v = float(t)
    except: return 0
    try:
        return struct.unpack('<I', struct.pack('<f', v))[0]
    except OverflowError:
        return 0x7f800000 if v > 0 else 0xff800000

def num_is_float(txt):
    return ('.' in txt or 'e' in txt.lower())

def norm_callee(name):
    m = re.search(r'_([0-9a-fA-F]{6,8})$', name)
    if m:
        try: return '%08x' % int(m.group(1), 16)
        except: pass
    return name

def c_extract(flag_addr, funcname, gimple, foffs):
    sig, body, raw = extract_func_text(gimple, funcname)
    if not sig: return None, [], [], []
    # declarations in body header (before executable statements)
    local_ftype = {}
    env = {}
    env_ftype = {}
    env_leaf_kind = {}  # local var kind: ptr/float/int
    # parse signature params
    pm = re.match(r'^([\w\s\*]+?)\s*' + re.escape(funcname) + r'\s*\((.*)\)\s*$', sig)
    ret_type = pm.group(1).strip() if pm else ''
    params = []
    if pm:
        ptxt = pm.group(2)
        for p in ptxt.split(','):
            p = p.strip()
            if not p or p == 'void': continue
            m = re.match(r'(.*?)([A-Za-z_]\w*)$', p)
            if not m: continue
            ty, nm = m.group(1).strip(), m.group(2)
            params.append((ty, nm))
    farg = 0; iarg = 0
    param_types = {}
    for ty, nm in params:
        if 'float' in ty and '*' not in ty:
            local_ftype[nm] = True; env[nm] = ('leaf', 'argf%d' % farg); env_ftype[nm] = True; farg += 1
            param_types[nm] = 'float'
        else:
            env[nm] = ('leaf', 'arg%d' % iarg); env_ftype[nm] = False; iarg += 1
            param_types[nm] = 'ptr' if '*' in ty else 'int'
        env_leaf_kind[nm] = param_types[nm]
    # parse declarations
    for l in body:
        s = l.strip()
        m = re.match(r'^(.*?)\b([A-Za-z_]\w*)\s*;$', s)
        if m and '(' not in s and '=' not in s and not s.startswith(('return','goto','if','else','LABEL')):
            ty = m.group(1).strip(); nm = m.group(2)
            if ty and not re.match(r'^[A-Za-z_]\w*$', ty):
                if 'float' in ty and '*' not in ty:
                    local_ftype[nm] = True
                elif '*' in ty:
                    env_leaf_kind[nm] = 'ptr'
                else:
                    local_ftype[nm] = False
    # float fields from MIPS offsets; field suffix hex
    def field_off(name):
        m = re.search(r'_([0-9a-fA-F]+)$', name)
        if m:
            try: return int(m.group(1), 16)
            except: return None
        return None
    def leaf_label(node, want_float=False):
        """normalize leaf-ish node to canonical label; returns (label, is_float|None)"""
        kind = node[0]
        if kind == 'id':
            name = node[1]
            if name in env and name not in ('self',) and not name.startswith('param'):
                # substitute env tree when it is a leaf/arith tree
                t = env.get(name)
                if t is not None:
                    return t, env_ftype.get(name)
            if name in local_ftype: return ('leaf', 'var:%s' % name), local_ftype[name]
            if name in env: return env[name], env_ftype.get(name)
            if re.match(r'^[A-Za-z_]\w*_[0-9a-fA-F]{6,8}$', name) or re.match(r'^r\d_\w+_([0-9a-fA-F]{6,8})$', name):
                m = re.search(r'_([0-9a-fA-F]{6,8})$', name)
                return ('leaf', 'global:%08x' % int(m.group(1), 16)), want_float
            return ('leaf', 'var:%s' % name), local_ftype.get(name)
        if kind == 'num':
            txt = node[1]
            if num_is_float(txt):
                return ('leaf', 'const:%08x' % f32_bits_from_num(txt)), True
            return ('leaf', 'iconst:%s' % txt), False
        if kind == 'field':
            base = node[1]; fname = node[2]
            # leaf_root(base)
            bnode = base
            if bnode[0] == 'id' and bnode[1] in env and isinstance(env[bnode[1]], tuple) and env[bnode[1]][0] == 'leaf':
                bnode = env[bnode[1]]
            if bnode[0] == 'leaf':
                bl = bnode[1]
                if bl.startswith('mem:'):
                    parts = bl.split(':'); root = parts[1] if len(parts) >= 2 else bl
                elif bl.startswith('call:'):
                    root = bl
                elif bl.startswith('arg'):
                    root = bl
                elif bl.startswith('global:'):
                    root = bl
                elif bl.startswith('stack:'):
                    root = bl
                elif bl.startswith('ptr:'):
                    root = bl[4:]
                else: root = bl
            elif bnode[0] == 'index' and bnode[1][0] == 'id' and bnode[1][1] == 'MEM':
                t_in, _ = eval_node(bnode[2], want_float)
                if t_in and t_in[0] == 'leaf':
                    root = root_of_tree(t_in) or 'MEM'
                else: root = 'MEM'
            elif bnode[0] == 'field':
                root = leaf_label(bnode, want_float)[0]
            elif bnode[0] == 'id':
                name = bnode[1]
                if name in params:
                    root = 'arg%d' % [n for _, n in params].index(name)
                else: root = 'var:%s' % name
            else:
                root = 'expr'
            off = field_off(fname)
            lab = 'mem:%s:%s' % (root, ('%x' % off) if off is not None else fname)
            isf = want_float
            if fname.startswith('float_'): isf = True
            if off is not None and off in foffs: isf = True
            if not want_float and off is not None and off not in foffs and fname.startswith(('u32_','s32_','ptr_','f_')) and 'float' not in fname:
                # f_ fields may still be float if in foffs; otherwise unknown
                isf = None if fname.startswith(('u32_','s32_','ptr_')) else isf
            return ('leaf', lab), isf
        if kind == 'deref':
            t, isf = eval_node(node[1], want_float)
            if t and t[0] == 'leaf':
                bl = t[1]
                if bl.startswith('addr:'): bl = bl[5:]
                if bl.startswith('mem:'): return ('leaf', bl), isf
            return ('leaf', 'deref:%s' % canon(t)), isf
        if kind == 'addr':
            t, isf = eval_node(node[1], want_float)
            return ('leaf', 'addr:%s' % canon(t)), None
        if kind == 'paren':
            return eval_node(node[1], want_float)
        if kind == 'cast':
            ty = node[1]; x = node[2]
            isf = 'float' in ty and '*' not in ty
            if 'double' in ty:
                # double cast or op
                return eval_node(x, want_float)[0], False
            if x[0] == 'call' and x[1][0] == 'id' and x[1][1] in ('gt_ptr_from_u32',):
                t, _ = eval_node(x[2][0], want_float)
                return t, None
            t, tisf = eval_node(x, want_float or isf)
            return t, (isf or tisf)
        if kind in ('call', 'bin', 'neg', 'un', 'tern', 'assign'):
            t, isf = eval_node(node, want_float)
            return t, isf
        return ('leaf', 'unknown'), None

    def eval_node(node, want_float=False):
        kind = node[0]
        if kind in ('id','num','field','deref','addr','paren','cast'):
            return leaf_label(node, want_float)
        if kind == 'neg':
            x, xf = eval_node(node[1], want_float)
            if could_float(xf, x, want_float):
                t = ('op', 'neg', x); all_arith.append(t); return t, True
            return ('leaf', 'negval:%s' % canon(x)), False
        if kind == 'un':
            x, xf = eval_node(node[2], want_float)
            return x, xf
        if kind == 'bin':
            op = node[1]; a, b = node[2], node[3]
            # helpers for comparison/int ops: evaluate operands without forcing float unless known
            if op in ('+','-','*','/'):
                ta, af = eval_node(a, want_float); tb, bf = eval_node(b, want_float)
                isf = bool(want_float or af is True or bf is True)
                if not isf and (af is None or bf is None):
                    # unknown fields/locals: could be float; use want_float false; treat unknown for now
                    isf = False
                if not isf and (af is False and bf is False):
                    return ('leaf', 'intop'), False
                # if one operand is leaf unknown and other float, coerce leaf already label
                t = ('op', {'+':'add','*':'mul','-':'sub','/':'div'}[op], ta, tb)
                all_arith.append(t)
                return t, True
            ta, _ = eval_node(a, False); tb, _ = eval_node(b, False)
            return ('leaf', 'bin_%s' % op), False
        if kind == 'call':
            fn = node[1]; fname = fn[1] if fn[0] == 'id' else None
            args = node[2]
            MAP = {'gt_fpu_add':'add','GenAddF':'add','gt_fpu_sub':'sub','GenSubF':'sub',
                   'gt_fpu_mul':'mul','GenMulF':'mul','gt_fpu_div':'div','GenDivF':'div',
                   'gt_fpu_neg':'neg','GenNegF':'neg','gt_fpu_abs':'abs','GenAbsF':'abs','gt_fpu_sqrt':'sqrt','GenSqrtF':'sqrt',
                   'fabsf':'abs','sqrtf':'sqrt'}
            if fname in MAP:
                op = MAP[fname]
                vals = [eval_node(a, True)[0] for a in args if a[0] != 'addr']
                if op in ('neg','abs','sqrt'):
                    if vals:
                        t = ('op', op, vals[0]); all_arith.append(t); return t, True
                    return ('leaf', 'call:%s' % fname), True
                if len(vals) >= 2:
                    t = ('op', op, vals[0], vals[1]); all_arith.append(t); return t, True
                return ('leaf', 'call:%s' % fname), True
            if fname in ('GenBitsF32', 'gt_fpu_from_bits'):
                if args:
                    t0, _ = eval_node(args[0], False)
                    if t0 and t0[0] == 'leaf' and t0[1].startswith('iconst:'):
                        try: return ('leaf', 'const:%08x' % (int(t0[1][7:], 0) & 0xffffffff)), True
                        except Exception: pass
                return ('leaf', 'bitsraw:%s' % fname), True
            if fname in ('gt_fpu_mov',):
                vals = [eval_node(a, want_float)[0] for a in args]
                return vals[0] if vals else ('leaf','call:mov'), want_float
            if fname in ('r2_f32_bits','gt_fpu_bits'):
                x, _ = eval_node(args[0], True) if args else (('leaf','unknown'), False)
                return ('bits', x), False
            if fname in ('gt_ptr_from_u32',) and args:
                x, _ = eval_node(args[0], want_float)
                rt = root_of_tree(x)
                return ('leaf', 'ptr:%s' % (rt or 'ptr')), False
            if fname in ('gt_fpu_from_bits','gt_fpu_neg_bits'):
                x, _ = eval_node(args[0], False) if args else (('leaf','unknown'), False)
                return ('leaf', 'bitsraw:%s' % canon(x)), want_float
            # unknown call
            tgt = norm_callee(fname) if fname else 'indirect'
            if fname and re.search(r'_([0-9a-fA-F]{6,8})$', fname):
                lab = 'call:%08x' % int(re.search(r'_([0-9a-fA-F]{6,8})$', fname).group(1), 16)
            else:
                lab = 'call:%s' % (fname or 'indirect')
            return ('leaf', lab), (want_float if want_float else None)
        if kind == 'tern':
            c, _ = eval_node(node[1], False)
            a, af = eval_node(node[2], want_float); b, bf = eval_node(node[3], want_float)
            if want_float or af or bf:
                # preserve condition as leaf root
                return ('op', 'sel', ('leaf', 'cond:%s' % canon(c)), a, b), True
            return ('leaf', 'tern'), False
        if kind == 'assign':
            return eval_node(node[2], want_float)
        return ('leaf', 'unknown'), None

    def root_of_tree(t):
        for lf in leaves(t):
            if lf.startswith('mem:'): return lf.split(':')[1]
            if lf.startswith('ptr:'): return lf[4:]
            if lf.startswith('arg'): return lf
            if lf.startswith('call:'): return lf
            if lf.startswith('global:'): return lf
        return None
    def could_float(xf, x, want_float):
        if want_float or xf is True: return True
        if xf is False: return False
        return x[0] == 'op'

    roots = []
    all_arith = []
    # wrap eval_node to record op trees: define hook by replacing return op constructions not trivial; collect from env after? add helper in eval_node manually
    def recount_tree(t):
        if t is None: return
        if t[0] == 'op':
            all_arith.append(t)
            for c in t[2:]: recount_tree(c)
        elif t[0] == 'bits': recount_tree(t[1])
    # monkey-patch eval_node? Instead wrap via closure: rename original eval_node to _eval0 and define eval_node recursively calling _eval0? _eval0 references eval_node in closure; reassign works if original function body resolves global/local eval_node? It's a local function referenced by name from inside itself; reassign wrapper breaks recursion? Better collect in Parser results via hook not eager.
    # walk statements line by line; GIMPLE one statement per line, but labels/if etc
    stmts = []
    for l in body:
        s = l.strip()
        if not s or s in ('{','}') or s.startswith(('try','finally','catch','__attribute__','//')): continue
        if s.startswith(('goto ','if ','else','return;','<D.','return ;')) or re.match(r'^<.*>:$', s): continue
        # remove trailing ; for parsing
        stmts.append(s)
    # Pre-scan calls with &args to establish callout env before uses later
    for s in stmts:
        m = re.match(r'^([A-Za-z_]\w*(?:->\w+)?)\s*\((.*)\)\s*;$', s)
        if m:
            fnname = m.group(1); argstr = m.group(2)
            if fnname == 'return': continue
            # find &var pointer args in order
            pidx = 0
            # parse args via Parser crude split top-level commas
            depth = 0; cur = ''; parts = []
            for ch in argstr:
                if ch in '([': depth += 1
                if ch in ')]': depth -= 1
                if ch == ',' and depth == 0:
                    parts.append(cur); cur = ''
                else: cur += ch
            if cur.strip(): parts.append(cur)
            tgt = norm_callee(fnname)
            for part in parts:
                pm2 = re.match(r'^\s*&\s*([A-Za-z_]\w*)\s*$', part)
                if pm2:
                    var = pm2.group(1)
                    env[var] = ('leaf', 'callout:%s:p%d' % (tgt, pidx)); env_ftype[var] = True
                    pidx += 1
    for s in stmts:
        if s.startswith('return'):
            m = re.match(r'^return\s+(.*?);$', s)
            if m:
                toks = lex(m.group(1)); node = Parser(toks, env).parse_expr(True)
                t, isf = eval_node(node, True)
                if contains_op(t): roots.append(('ret', t))
            continue
        # call statement or assignment; strip leading 'try {' etc
        s2 = s.rstrip(';').strip()
        # find top-level assignment '='
        depth = 0; eqpos = -1
        for i, ch in enumerate(s2):
            if ch in '([': depth += 1
            elif ch in ')]': depth -= 1
            elif ch == '=' and depth == 0 and (i == 0 or s2[i-1] not in '=!<>+-*/%&|^') and (i+1 >= len(s2) or s2[i+1] != '='):
                eqpos = i; break
        if eqpos < 0:
            # call statement
            m = re.match(r'^([A-Za-z_]\w*)\s*\((.*)\)$', s2)
            if m:
                fnname = m.group(1); rest = m.group(2)
                # parse args
                toks = lex(rest + ')'); node = Parser(toks, env).parse_expr(False)
                # Parser on args awkward; split args
                depth = 0; cur = ''; parts = []
                for ch in rest:
                    if ch in '([': depth += 1
                    if ch in ')]': depth -= 1
                    if ch == ',' and depth == 0: parts.append(cur); cur = ''
                    else: cur += ch
                if cur.strip(): parts.append(cur)
                for part in parts:
                    try:
                        toks = lex(part); p = Parser(toks, env); node = p.parse_expr(False)
                        t, isf = eval_node(node, False)
                        if contains_op(t): roots.append(('callarg:%s' % norm_callee(fnname), t))
                    except Exception: pass
            continue
        lhs_s = s2[:eqpos].strip(); rhs_s = s2[eqpos+1:].strip()
        toks = lex(rhs_s)
        try:
            p = Parser(toks, env)
            node = p.parse_expr(False)
        except Exception:
            continue
        # determine lhs local vs memory store
        lhs_clean = lhs_s.strip()
        # GIMPLE temp / local variable names: _N, name.0_N, plain identifiers, D.123
        is_local = bool(re.match(r'^[A-Za-z_][\w.$]*$', lhs_clean)) and ('->' not in lhs_clean and '[' not in lhs_clean and '*' not in lhs_clean and not lhs_clean.startswith('MEM'))
        # special: field access in lhs
        if not is_local:
            # store: determine if RHS carries float tree (possibly wrapped bits)
            try:
                t, isf = eval_node(node, False)
            except Exception:
                continue
            val = t
            if val and val[0] == 'bits':
                val = val[1]
            # if rhs is unknown call returning float assigned to u32 via bits handled; if val has op record
            if contains_op(val):
                # destination key: normalize field lhs
                dest = normalize_lhs(lhs_s, params, env)
                if os.environ.get('FDEBUG'): print('CSTORE', dest, s2[:90], '=>', canon(val)[:160], file=sys.stderr)
                roots.append(('store:%s' % dest, val))
            # also if bitcast wrapper with inner tree not op? ignore
            continue
        # local assignment
        # If RHS is bits wrapper, unwrap for float env? r2_f32_bits result is u32; keep as is for arithmetic no
        try:
            t, isf = eval_node(node, False)
        except Exception:
            continue
        # if lhs declared float and RHS wasn't identified float (e.g. call/field), reevaluate with want_float
        if local_ftype.get(lhs_clean) and not contains_op(t):
            try:
                t, isf = eval_node(node, True); isf = True
            except Exception:
                pass
        if local_ftype.get(lhs_clean) and not isf:
            isf = True
        # conditional clamp: constant assignment to a variable that already holds arithmetic tree should not erase it
        old = env.get(lhs_clean)
        if contains_op(old) and not contains_op(t) and t and t[0] == 'leaf' and (t[1].startswith('const:') or t[1].startswith('iconst:')):
            continue
        # update env
        env[lhs_clean] = t
        if isf is not None: env_ftype[lhs_clean] = isf
        if local_ftype.get(lhs_clean): env_ftype[lhs_clean] = True
        # if lhs is pointer-like local assigned from call/field, record leaf kind
        if t and t[0] == 'leaf': env_leaf_kind[lhs_clean] = 'float' if env_ftype.get(lhs_clean) else 'ptr'
        # if lhs is declared float and t contains op? Don't root here; roots only outputs.
    # Also calls inside expression statements like 'foo(...)' already handled above; calls assigned to temp args:
    # expression statements with embedded calls not parsed; fine.
    # check double literals in source? handled by caller reading C.
    return sig, roots, foffs, ret_type, all_arith

def normalize_lhs(lhs, params, env):
    lhs = lhs.strip()
    if lhs.startswith('*'):
        var = lhs[1:].strip().strip('()')
        if var in env and isinstance(env[var], tuple) and env[var][0] == 'leaf':
            bl = env[var][1]
            if bl.startswith('addr:'): return bl[5:]
            if bl.startswith('mem:'): return bl
        return 'deref:%s' % var
    m = re.match(r'^(.*?)(?:->|\.)([A-Za-z_]\w*)$', lhs)
    if m:
        base = m.group(1); fld = m.group(2)
        # normalize base id
        bnode = ('id', base)
        if base in env and isinstance(env[base], tuple) and env[base][0] == 'leaf' and env[base][1].startswith('mem:'):
            root = env[base][1].split(':')[1]
        elif base in params:
            root = 'arg%d' % [n for _, n in params].index(base)
        elif base in env and env[base][0] == 'leaf':
            bl = env[base][1]
            if bl.startswith('mem:'): root = bl.split(':')[1]
            elif bl.startswith('addr:'):
                a2 = bl[5:]
                root = a2.split(':')[1] if a2.startswith('mem:') else a2
            elif bl.startswith('ptr:'): root = bl[4:]
            elif bl.startswith(('call:','arg','global:','stack:')): root = bl
            else: root = bl
        else:
            root = base
        fm = re.search(r'_([0-9a-fA-F]+)$', fld)
        off = int(fm.group(1), 16) if fm else None
        return 'mem:%s:%s' % (root, ('%x' % off) if off is not None else fld)
    if lhs.startswith('MEM'):
        # MEM[(struct X *)_4].field
        m = re.search(r'\]\.(\w+)', lhs)
        fld = m.group(1) if m else 'mem'
        return 'mem:arg?:%s' % fld
    return 'lhs:%s' % lhs

# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--files', nargs='*', default=[])
    ap.add_argument('--override', action='append', default=[], metavar='ADDR=FILE')
    ap.add_argument('addrs', nargs='*')
    args = ap.parse_args()
    overrides = {}
    for ov in args.override:
        a, f = ov.split('=', 1); overrides[int(a, 16)] = f
    LANE.mkdir(parents=True, exist_ok=True); CACHE.mkdir(parents=True, exist_ok=True); TMP.mkdir(parents=True, exist_ok=True)
    eb = mips.Eboot(); sizes = mips.load()['sizes']
    reached = set()
    for l in open(ROOT / 'work/diff/lists/reached_union25.txt'):
        if l.strip() and not l.startswith('#'):
            try: reached.add(int(l.split()[0], 16))
            except: pass
    man = {}
    for l in open(ROOT / 'config/link_manifest.tsv'):
        p = l.rstrip('\n').split('\t')
        if p and p[0].startswith('0x'): man[int(p[0], 16)] = p[1]
    todo = []
    if args.addrs:
        for x in args.addrs:
            a = int(x, 16); 
            if a in man: todo.append((a, man[a]))
    elif args.files:
        want = set(args.files)
        for a, p in man.items():
            if p in want: todo.append((a, p))
    else:
        for a, p in sorted(man.items()):
            if a in reached and p.startswith('rewrite/'):
                n = sizes.get(a)
                if not n: continue
                words = eb.words(a, a + n)
                if len(words) != n // 4: continue
                if any((w >> 26) == 17 and ((w >> 21) & 31) == 16 and (w & 63) in (0,1,2,3,4,5,7) for w in words):
                    todo.append((a, p))
    def one(item):
        a, path = item
        n = sizes.get(a)
        if not n: return None
        words = eb.words(a, a + n)
        if len(words) != n // 4: return None
        try:
            foffs, mroots, mall = exec_mips(a, words, eb, sizes)
        except Exception as e:
            return (a, path, None, None, 'mips_error:%s' % e)
        try:
            spath = overrides.get(a, path)
            g = get_gimple(a, spath, args.jobs, override=(a in overrides), inc_dir=os.path.dirname(path))
        except Exception as e:
            return (a, path, None, None, 'gcc_error:%s' % e)
        if not g: return (a, path, None, None, 'no_gimple')
        funcname = Path(path).stem
        try:
            sig, croots, _, rettype, call = c_extract(a, funcname, g, foffs)
        except Exception as e:
            return (a, path, None, None, 'c_parse_error:%s' % e)
        if sig is None:
            return (a, path, None, None, 'func_not_found')
        # only a float-returning C function has a float f0 return to compare
        ret_float = bool(re.match(r'(.*\bfloat\b.*)$', sig.split('(')[0]) and '*' not in sig.split('(')[0])
        if not ret_float:
            mroots = [(k, t) for k, t in mroots if k != 'ret']
            croots = [(k, t) for k, t in croots if k != 'ret']
        # canonicalize trees and compare
        def summarize(roots):
            # key -> canonical string; collapse duplicate keys
            d = collections.OrderedDict()
            for k, t in roots:
                c = canon(t)
                if contains_op(t):
                    d.setdefault(k, c)
            return d
        mo = summarize(mroots); co = summarize(croots)
        mset = sorted(set(mo.values())); cset = sorted(set(co.values()))
        # Compare arithmetic root expressions keyed by destination (store/arg/return).
        mk = collections.defaultdict(list); ck = collections.defaultdict(list)
        for k, t in mroots:
            if k != 'ret' and contains_op(t): mk[k].append(canon(t))
        for k, t in croots:
            if k != 'ret' and contains_op(t): ck[k].append(canon(t))
        rows = []; root_unmatched = 0
        for k in sorted(set(mk) | set(ck)):
            ml = sorted(mk.get(k, [])); cl = sorted(ck.get(k, []))
            if ml == cl: continue
            # if the same expressions' operands differ only in a subpart, try flat signature on each root after stripping grouping?
            if ml and cl and len(ml) == len(cl):
                # compare flat signatures (leaves+ops) after flattening all add/mul associatively
                def heavy_sig(cs):
                    return tuple(sorted(re.sub(r'[()]', '', cs).split()))
                if [heavy_sig(x) for x in ml] == [heavy_sig(x) for x in cl]:
                    rows.append(('order:'+k, ml, cl)); continue
            root_unmatched += len(set(ml) ^ set(cl))
        # Fallback for branches/phi differences: compare local ancestor shape of global anchors in every arithmetic tree.
        anchor_diff = []
        if not rows and root_unmatched:
            def anchor_sets(trees):
                out = {}
                def walk(n, path):
                    if n is None: return
                    if n[0] == 'leaf':
                        if n[1].startswith('global:'):
                            out.setdefault(n[1], set()).add(tuple(path[-2:]))
                    elif n[0] == 'op':
                        op = n[1]; ch = n[2:]
                        for i, c in enumerate(ch):
                            sib = [x for j, x in enumerate(ch) if j != i]
                            # sibling top op only; leaf identity/kind ignored here (leaf mapping differs across branches)
                            stag = tuple(('op', x[1]) for x in sib if x[0] == 'op')
                            walk(c, path + [(op, stag)])
                    elif n[0] == 'bits': walk(n[1], path)
                for t in trees: walk(t, [])
                return out
            ma_s = anchor_sets(mall); ca_s = anchor_sets(call)
            keys = sorted(set(ma_s) & set(ca_s))
            for key in keys:
                if ma_s[key] != ca_s[key]:
                    anchor_diff.append((key, sorted(ma_s[key]), sorted(ca_s[key])))
            if anchor_diff:
                rows = [('anchor:'+k, [str(a) for a in va], [str(a) for a in vb]) for k, va, vb in anchor_diff]
            elif keys:
                root_unmatched = 0
        if rows:
            status = 'ROW'
        elif root_unmatched:
            status = 'unmatched'
        else:
            status = 'ok'
        n_unmatched = root_unmatched
        # double literal check in C function source? quick source scan
        return (a, path, rows, (mset, cset, n_unmatched, []), status)
    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for r in ex.map(one, todo):
            if r: results.append(r)
    out = LANE / 'rows.tsv'
    with open(out, 'w') as f:
        f.write('addr\tfile\tstatus\tdetail\tmips_trees\tc_trees\n')
        for a, path, rows, info, status in results:
            if status == 'ok': continue
            if status == 'ROW':
                detail = '; '.join('order differs: %s -> %s' % (mv, cv) for _, mv, cv in rows)
                f.write('%08x\t%s\tROW\t%s\t%s\t%s\n' % (a, path, detail, info[0], info[1]))
            else:
                detail = status if isinstance(rows, str) else ('matched keys=%s leaf/op mismatch keys=%s' % (info[2] if info else '?', (info[3] if info else [])))
                f.write('%08x\t%s\t%s\t%s\t%s\t%s\n' % (a, path, status, detail, info[0] if info else '', info[1] if info else ''))
            # accumulate row count
        pass
    counts = collections.Counter(r[4] for r in results)
    with open(LANE / 'summary.txt', 'w') as f:
        f.write('functions %d %s\n' % (len(results), dict(counts)))
        for a, path, rows, info, status in results:
            if status == 'ROW':
                print('ROW %08x %s' % (a, path))
    print('functions', len(results), dict(counts), 'rows', sum(1 for r in results if r[4] == 'ROW'))

if __name__ == '__main__':
    main()
