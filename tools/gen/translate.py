#!/usr/bin/env python3
"""Generate readable leaves from Ghidra C (decomp/c) for Range 4u.

First pass: self-contained functions (no calls, data, strings) with simple
pointer-field access.  Emits one file per function plus a folder header with
typed view structs and address-suffixed extern declarations.
"""
import os, re, sys, json, glob, collections, copy, hashlib
try:
    from . import inputs as inp
except ImportError:  # run as a script from tools/gen
    import inputs as inp
try:
    from pycparser import c_parser, c_ast, c_generator
except ImportError:
    sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 'work', 'r6', 'py'))
    from pycparser import c_parser, c_ast, c_generator

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PRELUDE = """
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned int undefined3;
typedef unsigned int uint3;
typedef unsigned long long undefined5;
typedef unsigned long long uint5;
typedef unsigned long long undefined6;
typedef unsigned long long uint6;
typedef unsigned long long undefined7;
typedef unsigned long long uint7;
typedef unsigned int uint;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef unsigned char byte;
typedef unsigned char bool;
typedef void (*code)();
"""

TYPE_MAP = {
    'undefined': 'u8', 'undefined1': 'u8', 'undefined2': 'u16', 'undefined3': 'u32',
    'undefined4': 'u32', 'undefined5': 'u64', 'undefined6': 'u64', 'undefined7': 'u64',
    'undefined8': 'u64', 'uint3': 'u32', 'uint5': 'u64', 'uint6': 'u64', 'uint7': 'u64',
    'uint': 'u32', 'uchar': 'u8', 'ushort': 'u16',
    'ulonglong': 'u64', 'longlong': 's64', 'byte': 'u8', 'bool': 'u8',
    'int': 's32', 'char': 's8', 'short': 's16', 'unsigned int': 'u32',
    'unsigned char': 'u8', 'unsigned short': 'u16', 'signed int': 's32',
    'unsigned long': 'u32', 'long': 's32',
}

def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    s = re.sub(r'//[^\n]*', ' ', s)
    return s

def walk(n):
    if n is None:
        return
    yield n
    for _, c in n.children():
        if isinstance(c, list):
            for x in c:
                if x is not None:
                    yield from walk(x)
        elif c is not None:
            yield from walk(c)

def base_type_name(t):
    while isinstance(t, (c_ast.Typename, c_ast.TypeDecl, c_ast.PtrDecl, c_ast.ArrayDecl, c_ast.FuncDecl)):
        t = t.type
    if isinstance(t, c_ast.IdentifierType):
        return ' '.join(t.names)
    return '?'

def map_typename(name):
    if name in TYPE_MAP:
        return TYPE_MAP[name]
    if name == 'float': return 'float'
    if name == 'double': return 'double'
    if name == 'void': return 'void'
    if name == 'code': return 'code'
    # unsigned long long etc
    n = ' '.join(name.split())
    if n in TYPE_MAP:
        return TYPE_MAP[n]
    return name

def rename_types(node):
    if node is None or not isinstance(node, c_ast.Node):
        return
    if isinstance(node, c_ast.IdentifierType):
        names = node.names
        joined = ' '.join(names)
        if joined in TYPE_MAP:
            node.names = [TYPE_MAP[joined]]
        elif len(names) == 1 and names[0] in TYPE_MAP:
            node.names = [TYPE_MAP[names[0]]]
        elif len(names) == 2 and names[0] == 'unsigned' and names[1] in ('int',):
            node.names = ['u32']
        elif len(names) == 2 and names[0] == 'unsigned' and names[1] in ('char',):
            node.names = ['u8']
        elif len(names) == 2 and names[0] == 'unsigned' and names[1] in ('short',):
            node.names = ['u16']
    for _, c in node.children():
        if isinstance(c, list):
            for x in c: rename_types(x)
        elif c is not None:
            rename_types(c)

def is_pointer_type(t):
    while isinstance(t, (c_ast.Typename, c_ast.TypeDecl, c_ast.ArrayDecl)):
        t = t.type
    return isinstance(t, c_ast.PtrDecl)

def ptr_pointee(t):
    # t is PtrDecl or Typename wrapping it
    if isinstance(t, c_ast.Typename):
        t = t.type
    while isinstance(t, (c_ast.TypeDecl, c_ast.ArrayDecl)):
        t = t.type
    if isinstance(t, c_ast.PtrDecl):
        return t.type
    return None

def type_size(t):
    # 32-bit guest sizes; pointer 4
    if t is None: return 4
    if isinstance(t, c_ast.Typename): t = t.type
    if isinstance(t, (c_ast.PtrDecl, c_ast.FuncDecl, c_ast.ArrayDecl)): return 4
    if isinstance(t, c_ast.TypeDecl):
        t = t.type
    if isinstance(t, c_ast.IdentifierType):
        n = ' '.join(t.names)
        if n in ('u8','s8','char'): return 1
        if n in ('u16','s16'): return 2
        if n in ('u32','s32','float','int'): return 4
        if n in ('u64','s64','double'): return 8
        return 4
    return 4

def ctype_text(t):
    # simple type text from AST (after rename_types)
    if isinstance(t, c_ast.Typename): t = t.type
    if isinstance(t, c_ast.ArrayDecl):
        return ctype_text(t.type) + '*'
    if isinstance(t, c_ast.PtrDecl):
        inner = ctype_text(t.type)
        return inner + ('*' if not inner.endswith('*') else '*')
    if isinstance(t, c_ast.TypeDecl):
        if isinstance(t.type, c_ast.IdentifierType):
            return ' '.join(t.type.names)
        if isinstance(t.type, c_ast.Struct) and t.type.name:
            return 'struct ' + t.type.name
    if isinstance(t, c_ast.IdentifierType):
        return ' '.join(t.names)
    return '?'

def ctype_node(text):
    text = text.strip()
    stars = 0
    while text.endswith('*'):
        stars += 1
        text = text[:-1].strip()
    base = text.strip()
    names = base.split()
    node = c_ast.TypeDecl(declname=None, quals=[], align=None,
            type=c_ast.IdentifierType(names))
    for _ in range(stars):
        node = c_ast.PtrDecl(quals=[], type=node)
    return node

def type_text_to_ptr(text, array):
    text = text.strip()
    if array:
        # T x[] -> pointer to base T
        return text + ' *'
    return text + (' *' if not text.endswith('*') else '*')

def scalar_field_type(pointee):
    txt = ctype_text(pointee)
    if '*' in txt:
        return 'void *'
    return txt

def is_func_ptr_type(t):
    # code * or pointer to FuncDecl
    if isinstance(t, c_ast.Typename): t = t.type
    p = t
    while isinstance(p, (c_ast.PtrDecl, c_ast.ArrayDecl, c_ast.TypeDecl)):
        if isinstance(p, c_ast.FuncDecl):
            return True
        p = p.type
    if isinstance(p, c_ast.IdentifierType) and 'code' in p.names:
        return True
    return False

GHIDRA_BYTE_DECLS = set()
CALLEE_CACHE = {}
IMPORT_CACHE = {}
RETMASK = {}
CALL_FIX_MAP = {}
INPUTS = None
U64_TAIL_CACHE = {}
HIDDEN_U64_CACHE = {}

def _call_fix_name(self, name, types):
    key = (name, tuple(types))
    m = re.match(r'^(.*)_([0-9a-fA-F]{8})$', name)
    base, addr = (m.group(1), m.group(2)) if m else (name, None)
    if key in CALL_FIX_MAP:
        return CALL_FIX_MAP[key]
    sig = base + '|' + ','.join(types)
    h = hashlib.md5(sig.encode()).hexdigest()[:6]
    cand = ('%s_fix%s_%s' % (base, h, addr)) if addr else ('%s_fix%s' % (base, h))
    CALL_FIX_MAP[key] = cand
    return cand

def parse_any_func(path):
    # Callee signature lookup only needs the function header; parsing the
    # body can fail on Ghidra-only tokens that the main generator handles.
    raw = strip_comments(open(path).read())
    header = raw.split('{', 1)[0].strip()
    ast = c_parser.CParser().parse(PRELUDE + '\n' + header + ';\n')
    decls = [e for e in ast.ext if isinstance(e, c_ast.Decl) and isinstance(e.type, c_ast.FuncDecl)]
    if not decls:
        raise RuntimeError('no func in ' + path)
    fd = c_ast.FuncDef(decl=decls[0], param_decls=None, body=None)
    rename_types(fd)
    return fd

def param_type_text(d):
    return ctype_text(d.type)

def func_sig_from_fd(fd):
    ft = fd.decl.type
    ret = ctype_text(ft.type) if isinstance(ft, c_ast.FuncDecl) else 'void'
    params = []
    if isinstance(ft, c_ast.FuncDecl) and ft.args:
        ps = ft.args.params
        if len(ps) == 1 and ctype_text(ps[0].type) == 'void':
            ps = []
        for p in ps:
            params.append(param_type_text(p))
    return ret, params

def _peek_decomp_sig(addr):
    fs = glob.glob(ROOT + '/decomp/c/%08x_*.c' % addr)
    if not fs:
        return None
    return func_sig_from_fd(parse_any_func(fs[0]))

def _tail_u64_return(addr):
    """Detect a void/32-bit function whose tail calls a 64-bit-returning callee."""
    if addr in U64_TAIL_CACHE:
        return U64_TAIL_CACHE[addr]
    U64_TAIL_CACHE[addr] = None
    if INPUTS is None:
        return None
    meta = INPUTS.funcs.get(addr) or {}
    size = meta.get('size') or 0
    code = INPUTS.code_bytes(addr, size) if size else b''
    if not code:
        return None
    try:
        from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
        from capstone.mips import MIPS_OP_REG
    except Exception:
        return None
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    insns = list(md.disasm(code, addr))
    def wret(ins):
        if ins.mnemonic in ('sw','sb','sh','swc1','swl','swr','nop','sync','cache','pref') or ins.mnemonic.startswith(('b','j')):
            return None
        ops = ins.operands
        if ins.mnemonic in ('mtc1','dmtc1'):
            dst = ops[1] if len(ops)>=2 else None
        else:
            dst = ops[0] if ops else None
        if dst is None or dst.type != MIPS_OP_REG:
            return None
        nm = md.reg_name(dst.reg)
        return nm if nm in ('v0','v1') else None
    for i, ins in enumerate(insns):
        if ins.mnemonic != 'jal' or not ins.operands:
            continue
        op = ins.operands[0]
        if getattr(op, 'type', None) != 2:  # MIPS_OP_IMM == 2
            continue
        tgt = op.imm
        tsig = _peek_decomp_sig(tgt)
        if not tsig:
            continue
        tret, _ = tsig
        if tret not in ('s64', 'u64', 'longlong', 'ulonglong'):
            continue
        ok = False
        for j in range(i + 1, min(len(insns), i + 16)):
            m = insns[j].mnemonic
            if m in ('jr', 'jalr'):
                ok = True
                break
            if m == 'jal':
                break
            if wret(insns[j]) is not None:
                break
        if ok:
            U64_TAIL_CACHE[addr] = tret if tret in ('s64', 'u64') else 's64'
            return U64_TAIL_CACHE[addr]
    return None

def _function_hidden_u64(addr):
    """Void/u32 helper whose ABI returns a 64-bit pair in v0/v1 (softfloat)."""
    if addr in HIDDEN_U64_CACHE:
        return HIDDEN_U64_CACHE[addr]
    HIDDEN_U64_CACHE[addr] = False
    if INPUTS is None:
        return False
    rm = INPUTS.retmask_for(addr)
    if not (rm and (rm & 2)):
        return False
    sig = _peek_decomp_sig(addr)
    if not sig:
        return False
    rty = sig[0]
    # Only promote a truncated scalar return; void functions are handled by
    # _tail_u64_return, and pointer/float/64-bit returns already carry their type.
    if rty in ('void', 's64', 'u64', 'longlong', 'ulonglong', 'float', 'double') or '*' in rty:
        return False
    meta = INPUTS.funcs.get(addr) or {}
    size = meta.get('size') or 0
    code = INPUTS.code_bytes(addr, size) if size else b''
    if not code:
        return False
    try:
        from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
        from capstone.mips import MIPS_OP_REG, MIPS_OP_IMM
    except Exception:
        return False
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    insns = list(md.disasm(code, addr))
    for ins in insns:
        if ins.mnemonic != 'jal' or not ins.operands:
            continue
        op = ins.operands[0]
        if getattr(op, 'type', None) != MIPS_OP_IMM:
            continue
        tgt = op.imm
        tsig = _peek_decomp_sig(tgt)
        tret = (tsig or ('void', []))[0]
        if tret in ('s64', 'u64', 'longlong', 'ulonglong') or _tail_u64_return(tgt):
            HIDDEN_U64_CACHE[addr] = True
            return True
    return False

def get_callee_sig(addr):
    key = '%08x' % addr
    if key in CALLEE_CACHE:
        return CALLEE_CACHE[key]
    # find decomp c file
    fs = glob.glob(ROOT + '/decomp/c/%08x_*.c' % addr)
    if not fs:
        raise RuntimeError('no decomp for callee %s' % key)
    fd = parse_any_func(fs[0])
    ret, params = func_sig_from_fd(fd)
    if ret not in ('s64', 'u64'):
        ov = _tail_u64_return(addr)
        if ov:
            ret = ov
        elif _function_hidden_u64(addr):
            ret = 's64'
    if INPUTS is not None and ret not in ('s64', 'u64', 'float', 'double', 'void') and '*' not in ret:
        try:
            from . import fieldtypes
            if fieldtypes.function_returns_float(INPUTS, addr):
                ret = 'float'
        except Exception:
            pass
    sig = (ret, params)
    CALLEE_CACHE[key] = sig
    return sig

def fmeta_for_addr(addr):
    return FNS_BY_ADDR.get('0x%08x' % addr)

def arg_hint_type(expr, decls, data_ptr_names):
    """Coarse syntactic type for a call argument: 'void *', 'float', or 'u32'."""
    if expr is None:
        return 'u32'
    if isinstance(expr, c_ast.UnaryOp) and expr.op == '&':
        return 'void *'
    if isinstance(expr, c_ast.ID):
        n = expr.name
        if n in data_ptr_names:
            return 'void *'
        d = decls.get(n)
        if d is not None:
            if isinstance(d.type, c_ast.ArrayDecl): return 'void *'
            txt = ctype_text(d.type)
            if '*' in txt:
                return 'void *'
            if txt.startswith('float'):
                return 'float'
            return 'u32'
        return 'u32'
    if isinstance(expr, c_ast.Cast):
        t = expr.to_type.type if isinstance(expr.to_type, c_ast.Typename) else expr.to_type
        txt = ctype_text(t)
        if '*' in txt:
            return 'void *'
        if txt.startswith('float'):
            return 'float'
        return 'u32'
    if isinstance(expr, c_ast.StructRef):
        return 'void *'
    if isinstance(expr, c_ast.Constant):
        if expr.type == 'float':
            return 'float'
        return 'u32'
    if isinstance(expr, c_ast.BinaryOp):
        if expr.op in ('==', '!=', '<', '<=', '>', '>=', '&&', '||'):
            return 'u32'
        hl = arg_hint_type(expr.left, decls, data_ptr_names)
        hr = arg_hint_type(expr.right, decls, data_ptr_names)
        if hl == 'void *' or hr == 'void *':
            return 'void *'
        if hl == 'float' or hr == 'float':
            return 'float'
        return 'u32'
    if isinstance(expr, c_ast.FuncCall):
        return 'void *'  # best guess; caller may adjust on compile
    return 'u32'

def is_pointer_expr(expr, decls, data_ptr_names):
    return arg_hint_type(expr, decls, data_ptr_names) == 'void *'

class FuncGen:
    def __init__(self, row, fmeta, topic, prefix='gen', header_name=None, name_override=None):
        self.row = row
        self.addr = int(row['addr'], 16)
        self.a8 = '%08x' % self.addr
        self.fmeta = fmeta
        self.topic = topic
        self.prefix = prefix
        self.header_name = header_name or (prefix + '_' + topic)
        self.name_override = name_override
        self.name = self.pick_name()
        self.view_types = {}   # varname -> (struct_name, fields dict)
        self.externs = []
        self.stack_locals = {}
        self.pre_types = []
        self.frame_def = None
        self.forced_views = {}  # var -> dict off -> field type string
        self.vt_typedefs = []
        self.vt_structs = []
        self.vt_types = {}
        self.vt_slot_typedefs = []
        self.pre_structs = []
        self.orig_types = {}

    def pick_name(self):
        if self.name_override:
            return self.name_override
        n = self.row.get('name') or ''
        if n and not n.startswith(('FUN_', 'thunk_')):
            safe = re.sub(r'(?<!^)(?=[A-Z])', '_', n).lower()
            safe = re.sub(r'[^a-z0-9_]', '_', safe)
            safe = re.sub(r'_+', '_', safe).strip('_')
            if safe and not safe.endswith('_' + self.a8):
                safe = safe + '_' + self.a8
            if safe:
                return safe
        return '%s_%s_%s' % (self.prefix, self.topic, self.a8)

    def parse(self):
        raw = strip_comments(open(ROOT + '/' + self.fmeta['c_file']).read())
        raw = re.sub(r'\bswitchD_[0-9a-fA-F]+::', '', raw)
        # Ghidra data labels can contain C++-ish characters (<, >, parens, spaces):
        # sanitize to C identifiers while keeping the trailing EBOOT address.
        def _san_sym(m):
            pre = re.sub(r'[^A-Za-z0-9_]', '_', m.group(1))
            pre = re.sub(r'_+', '_', pre).strip('_') or 'sym'
            return pre + '_' + m.group(2)
        raw = re.sub(r'\b(S_[A-Za-z0-9_<>().\-]*?)_([0-9a-fA-F]{8})\b', _san_sym, raw)
        raw = re.sub(r'\b((?:s_|DAT_|PTR_)[A-Za-z0-9_<>().\-]*?)_([0-9a-fA-F]{8})\b', _san_sym, raw)
        raw = re.sub(r'\(\s*BADSPACEBASE\s*\*\s*\)', '(void *)', raw)
        # Ghidra occasionally spells declared stack locals with a leading underscore.
        for m in re.finditer(r'^[ \t]*[^\n;]*\b(local_[0-9a-fA-F]+)\s*(?:\[[^\]]*\])?[ \t]*;', raw, re.M):
            lname = m.group(1)
            raw = re.sub(r'\b_' + lname + r'\b', lname, raw)
        # in_zero is $zero: always 0.
        raw = re.sub(r'^[ \t]*[^\n;{}]*\bin_zero\s*;[ \t]*\n', '', raw, flags=re.M)
        raw = re.sub(r'\bin_zero\b', '0', raw)
        # Synthetic ABI arguments for inputs in a3 / t0-t3 (EABI: a0-a3 then t0-t3).
        sig = re.search(r'\b([A-Za-z_]\w*)\s*\(([^)]*)\)\s*\{', raw, re.S)
        if sig:
            params = [p.strip() for p in sig.group(2).split(',') if p.strip()]
            if params == ['void']:
                params = []
            repl_name = {}
            changed = False
            for reg, idx in (('in_a3', 3), ('in_t0', 4), ('in_t1', 5), ('in_t2', 6), ('in_t3', 7)):
                if not re.search(r'\b' + reg + r'\b', raw):
                    continue
                decl = re.search(r'^[ \t]*([^\n;]*?)\b\s*' + reg + r'\s*;[ \t]*$', raw, re.M)
                if not decl:
                    continue
                ptype = decl.group(1).strip()
                raw = raw[:decl.start()] + raw[decl.end():]
                if len(params) > idx:
                    # Existing parameter already occupies this ABI slot.
                    name = params[idx].split()[-1].lstrip('*') if params[idx] else 'arg_' + reg[3:]
                    if not re.match(r'^[A-Za-z_]\w*$', name):
                        name = 'arg_' + reg[3:]
                else:
                    name = 'arg_' + reg[3:]
                    while len(params) < idx:
                        params.append('undefined4 padding%d' % len(params))
                    params.append(ptype + ' ' + name)
                raw = re.sub(r'\b' + reg + r'\b', name, raw)
                changed = True
            if changed:
                start, end = sig.span(2)
                newparams = ', '.join(params) if params else 'void'
                raw = raw[:start] + newparams + raw[end:]
        raw = re.sub(r'\btrue\b', '1', raw)
        raw = re.sub(r'\bfalse\b', '0', raw)
        ast = c_parser.CParser().parse(PRELUDE + '\n' + raw)
        fds = [e for e in ast.ext if isinstance(e, c_ast.FuncDef)]
        if len(fds) != 1:
            raise RuntimeError('funcdefs %d' % len(fds))
        self.fd = fds[0]
        self.old_fn = self.fd.decl.name
        rename_types(self.fd)

    def collect_unsupported(self):
        """Return reason string if this pass cannot handle the function."""
        for n in walk(self.fd):
            if isinstance(n, c_ast.ID) and re.match(r'^_[0-9]+_[0-9]+_$', n.name):
                return 'ghidra bitfield member'
            if isinstance(n, c_ast.FuncCall):
                if isinstance(n.name, c_ast.ID) and n.name.name in (
                        'CONCAT','SUB41','SUB42','SUB84'):
                    return 'pseudo-intrinsic ' + n.name.name
            if isinstance(n, c_ast.Struct) or isinstance(n, c_ast.Union):
                # struct definitions in decomp from source? skip
                return 'struct decl'
        return None

    def transform_concat(self):
        """Lower Ghidra CONCATxx(x, y) pseudo-intrinsics to shifts/masks."""
        concat = {'CONCAT11', 'CONCAT12', 'CONCAT13', 'CONCAT21', 'CONCAT22', 'CONCAT24', 'CONCAT31', 'CONCAT44'}
        def cast(name, expr):
            return c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType([name]))), expr=expr)
        def shift(expr, n):
            return c_ast.BinaryOp('<<', expr, c_ast.Constant('int', str(n)))
        def or_(a, b):
            return c_ast.BinaryOp('|', a, b)
        def and_(expr, v):
            return c_ast.BinaryOp('&', expr, c_ast.Constant('int', str(v)))
        builtins = {'SQRT': 'GenSqrtF', 'ABS': 'GenAbsF', 'LZCOUNT': 'GenClz',
                    'cacheOp': 'GenCacheOp', 'SYNC': 'GenSync',
                    'ROUND': 'gt_fpu_round_w', 'CEIL': 'gt_fpu_ceil_w', 'FLOOR': 'gt_fpu_floor_w',
                    'builtin_strncpy': '__builtin_strncpy'}
        def bitfield(node):
            if isinstance(node, c_ast.StructRef) and isinstance(node.field, c_ast.ID):
                m = re.match(r'^_(\d+)_(\d+)_$', node.field.name)
                if m:
                    off, ln = int(m.group(1)), int(m.group(2))
                    if 0 <= off and 1 <= ln <= 8:
                        call = c_ast.FuncCall(c_ast.ID('GenLoadLE'), c_ast.ExprList([
                            c_ast.UnaryOp('&', node.name),
                            c_ast.Constant('int', str(off)),
                            c_ast.Constant('int', str(ln))]))
                        return cast('u32' if ln <= 4 else 'u64', call)
            return None
        def repl(node):
            if (isinstance(node, c_ast.Cast) and isinstance(node.expr, c_ast.FuncCall)
                    and isinstance(node.expr.name, c_ast.ID) and node.expr.name.name == 'ABS'
                    and isinstance(node.to_type, c_ast.Typename) and isinstance(node.to_type.type, c_ast.TypeDecl)
                    and isinstance(node.to_type.type.type, c_ast.IdentifierType)
                    and ' '.join(node.to_type.type.type.names) in ('uint', 'int', 'undefined4', 'ulong', 'long', 'dword',
                                                                  'u32', 's32', 'unsigned int')
                    and node.expr.args is not None and len(node.expr.args.exprs) == 1):
                # Ghidra prints `mfc1; ins x,zero,31,1` as (uint)ABS(f): the word's bits without the sign,
                # never |f| converted to an integer.
                node.expr = c_ast.BinaryOp('&', c_ast.FuncCall(c_ast.ID('gt_fpu_bits'), node.expr.args),
                                           c_ast.Constant('int', '0x7fffffffu'))
                return None
            if isinstance(node, c_ast.Assignment) and isinstance(node.lvalue, c_ast.StructRef) and isinstance(node.lvalue.field, c_ast.ID):
                m = re.match(r'^_(\d+)_(\d+)_$', node.lvalue.field.name)
                if m:
                    off, ln = int(m.group(1)), int(m.group(2))
                    if 0 <= off and 1 <= ln <= 8:
                        return c_ast.FuncCall(c_ast.ID('GenStoreLE'), c_ast.ExprList([
                            c_ast.UnaryOp('&', node.lvalue.name),
                            c_ast.Constant('int', str(off)),
                            c_ast.Constant('int', str(ln)),
                            cast('u64', node.rvalue)]))
            if isinstance(node, c_ast.ID) and node.name == 'NAN':
                return c_ast.FuncCall(c_ast.ID('GenBitsF32'), c_ast.ExprList([c_ast.Constant('int', '0x7fc00000u')]))
            if isinstance(node, c_ast.ID) and node.name == 'INFINITY':
                return c_ast.FuncCall(c_ast.ID('GenBitsF32'), c_ast.ExprList([c_ast.Constant('int', '0x7f800000u')]))
            if isinstance(node, c_ast.FuncCall) and isinstance(node.name, c_ast.ID) and node.name.name == 'SUB41':
                args = node.args.exprs if node.args is not None else []
                if len(args) == 2:
                    k = const_int(args[1]) or 0
                    e = cast('u32', args[0])
                    if k:
                        e = and_(shift(e, k * 8), 0xff)
                    return cast('u8', e)
            if isinstance(node, c_ast.FuncCall) and isinstance(node.name, c_ast.ID) and node.name.name == 'trap':
                return c_ast.FuncCall(c_ast.ID('GenTrap'), None)
            if isinstance(node, c_ast.FuncCall) and isinstance(node.name, c_ast.ID) and node.name.name == 'LZCOUNT':
                args = node.args.exprs if node.args is not None else []
                if len(args) == 1:
                    return c_ast.FuncCall(c_ast.ID('GenClz'), c_ast.ExprList([
                        cast('u32', cast('__UINTPTR_TYPE__', args[0]))]))
            if isinstance(node, c_ast.FuncCall) and isinstance(node.name, c_ast.ID) and node.name.name in builtins:
                node.name = c_ast.ID(builtins[node.name.name])
                return None
            if isinstance(node, c_ast.FuncCall) and isinstance(node.name, c_ast.ID) and node.name.name in concat:
                name = node.name.name
                args = node.args.exprs if node.args is not None else []
                if len(args) != 2:
                    raise RuntimeError('CONCAT arity')
                hi, lo = args
                if name == 'CONCAT44':
                    return or_(shift(cast('u64', hi), 32), cast('u32', lo))
                if name == 'CONCAT22':
                    return or_(shift(cast('u32', cast('u16', hi)), 16), cast('u16', lo))
                if name == 'CONCAT24':
                    return or_(shift(cast('u64', and_(cast('u32', cast('u16', hi)), 0xffff)), 32),
                               cast('u64', cast('u32', lo)))
                if name == 'CONCAT31':
                    return or_(shift(cast('u32', and_(cast('u32', hi), 0xffffff)), 8), and_(cast('u32', lo), 0xff))
                if name == 'CONCAT21':
                    return or_(shift(cast('u32', cast('u16', hi)), 8), and_(cast('u32', lo), 0xff))
                if name in ('CONCAT13', 'CONCAT12'):
                    return or_(shift(cast('u32', and_(cast('u32', hi), 0xff)), 16), cast('u16', lo))
                if name == 'CONCAT11':
                    return or_(shift(cast('u32', and_(cast('u32', hi), 0xff)), 8), and_(cast('u32', lo), 0xff))
            if isinstance(node, c_ast.StructRef) and isinstance(node.field, c_ast.ID):
                bf = bitfield(node)
                if bf is not None:
                    return bf
            return None
        changed = True
        guard = 0
        while changed and guard < 100:
            guard += 1
            changed = False
            for n in list(walk(self.fd)):
                for cname, ch in n.children():
                    if isinstance(ch, list):
                        for i, x in enumerate(ch):
                            if isinstance(x, c_ast.Node):
                                r = repl(x)
                                if r is not None:
                                    r.coord = getattr(x, 'coord', None)
                                    ch[i] = r
                                    changed = True
                    elif isinstance(ch, c_ast.Node):
                        r = repl(ch)
                        if r is not None:
                            r.coord = getattr(ch, 'coord', None)
                            child_set(n, cname, r)
                            changed = True
        if changed:
            raise RuntimeError('CONCAT transform incomplete')

    def setup_names(self):
        self.stack_locals = {}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Decl) and not isinstance(n, c_ast.Typename) and n.name:
                m = re.match(r'^(?:local|auStack|uStack|sStack|iStack|fStack|dStack|lStack)_([0-9a-fA-F]+)$', n.name)
                if not m:
                    continue
                off = int(m.group(1), 16)
                t = n.type
                if isinstance(t, c_ast.ArrayDecl):
                    cnt = const_int(t.dim)
                    if cnt is None or cnt < 0:
                        cnt = 0
                    etext = ctype_text(t.type)
                    size = type_size(t.type) * cnt
                    arlen = cnt
                else:
                    etext = ctype_text(t)
                    size = type_size(t)
                    arlen = 0
                self.stack_locals[n.name] = {'off': off, 'size': size, 'type': etext, 'arr': arlen}

        # rename function decl
        old = self.old_fn
        self.fd.decl.name = self.name
        def fix_declname(t):
            if isinstance(t, c_ast.TypeDecl):
                if t.declname == old: t.declname = self.name
            elif hasattr(t, 'type'):
                fix_declname(t.type)
        fix_declname(self.fd.decl.type)
        # collect params
        params = []
        if isinstance(self.fd.decl.type, c_ast.FuncDecl) and self.fd.decl.type.args:
            params = self.fd.decl.type.args.params
            if len(params) == 1 and isinstance(params[0].type, c_ast.TypeDecl) and \
               isinstance(params[0].type.type, c_ast.IdentifierType) and params[0].type.type.names == ['void']:
                params = []
                self.fd.decl.type.args.params = []
        self.param_decls = params
        self.param_names = {}
        self.local_names = {}
        self.used_names = set([self.name])
        def newname(base):
            n = base; k = 1
            while n in self.used_names:
                k += 1; n = base + str(k)
            self.used_names.add(n); return n
        for i, d in enumerate(params):
            oldn = d.name
            self.orig_types[oldn] = ctype_text(d.type)
            isptr = isinstance(d.type, c_ast.PtrDecl)
            isfloat = ctype_text(d.type).startswith('float')
            if isptr: base = 'object' if i == 0 else 'object%d' % (i+1)
            elif isfloat: base = 'fvalue' if i == 0 else 'fvalue%d' % (i+1)
            else: base = 'value' if i == 0 else 'value%d' % (i+1)
            new = newname(base)
            self.param_names[oldn] = new
            d.name = new
            set_typename_declname(d.type, new)
        # local declarations in body (and any declarations in For init etc)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Decl) and not isinstance(n, c_ast.Typename):
                oldn = n.name
                if oldn in self.param_names: continue
                if oldn in self.stack_locals: continue
                txt = ctype_text(n.type)
                if isinstance(n.type, c_ast.ArrayDecl): base = 'buf'
                elif txt.startswith('float'): base = 'fval'
                elif txt.startswith('double'): base = 'dval'
                elif '*' in txt: base = 'ptr'
                elif txt in ('u8','s8'): base = 'byte'
                elif txt in ('u16','s16'): base = 'half'
                else: base = 'tmp'
                new = newname(base)
                self.local_names[oldn] = new
                if not hasattr(self, 'orig_local_types'):
                    self.orig_local_types = {}
                if isinstance(n.type, c_ast.ArrayDecl):
                    self.orig_local_types[new] = ctype_text(n.type.type)
                else:
                    self.orig_local_types[new] = ctype_text(n.type)
                    self.orig_types[new] = ctype_text(n.type)
                n.name = new
                set_typename_declname(n.type, new)
        for oldn, newn in self.param_names.items():
            if oldn in self.orig_types:
                self.orig_types[newn] = self.orig_types[oldn]
        # map all identifiers (excluding function/callee names) and labels
        allmap = {}
        allmap.update(self.param_names); allmap.update(self.local_names)
        self.label_map = {}
        lk = 0
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Label):
                oldn = n.name
                if oldn not in self.label_map:
                    lk += 1; self.label_map[oldn] = 'label_%d' % lk
            elif isinstance(n, c_ast.Goto):
                oldn = n.name
                if oldn not in self.label_map:
                    lk += 1; self.label_map[oldn] = 'label_%d' % lk
        allmap.update(self.label_map)
        for n in walk(self.fd):
            if isinstance(n, c_ast.ID) and n.name in allmap:
                n.name = allmap[n.name]
            if isinstance(n, c_ast.Label) and n.name in allmap:
                n.name = allmap[n.name]
            if isinstance(n, c_ast.Goto) and n.name in allmap:
                n.name = allmap[n.name]
        if self.stack_locals:
            self.build_frame()

    def build_frame(self):
        items = sorted(self.stack_locals.items(), key=lambda kv: -kv[1]['off'])
        base = items[0][1]['off']
        fields = []
        cur = 0
        for oldn, info in items:
            off = info['off']
            rel = base - off
            if rel < cur:
                raise RuntimeError('frame overlap %s' % oldn)
            fields.append((rel, oldn, info))
            cur = rel + info['size']
        self.frame_name = 'Frame_%s' % self.a8
        self.frame_field_order = fields
        self.frame_fields = {}
        for rel, oldn, info in fields:
            f = 'slot_%x' % info['off']
            info['ptype'] = info['type']
            self.frame_fields[f] = info
        for b in [n for n in walk(self.fd.body) if isinstance(n, c_ast.Compound)]:
            if b.block_items:
                b.block_items = [x for x in b.block_items
                                 if not (isinstance(x, c_ast.Decl) and x.name in self.stack_locals)]
        self.frame_var = 'frame'
        while self.frame_var in self.used_names:
            self.frame_var += '1'
        fv = self.frame_var
        def repl(node):
            if isinstance(node, c_ast.ID) and node.name in self.stack_locals:
                off = self.stack_locals[node.name]['off']
                return c_ast.StructRef(c_ast.ID(fv), '.', c_ast.ID('slot_%x' % off))
            return node
        self.replace_recursive(self.fd.body, repl)
        tdecl = c_ast.TypeDecl(declname=self.frame_var, quals=[], align=None,
                               type=c_ast.IdentifierType([self.frame_name]))
        fdecl = c_ast.Decl(name=self.frame_var, quals=[], align=None, storage=[], funcspec=[],
                           type=tdecl, init=None, bitsize=None)
        self.fd.body.block_items.insert(0, fdecl)

    def render_frame_def(self):
        if not getattr(self, 'frame_field_order', None):
            return None
        fname = self.frame_name
        packed = False
        for rel, _oldn, info in self.frame_field_order:
            t = info['ptype'].strip()
            if not info['arr'] and '*' not in t and type_size_str(t) != info['size']:
                t = {1: 'u8', 2: 'u16', 4: 'u32', 8: 'u64'}.get(info['size'], t)
            al = 8 if t in ('u64', 's64', 'double') else (4 if t in ('u32', 's32', 'float', 'u16', 's16') or '*' in t else 1)
            if rel % al:
                packed = True
                break
        lines = ['struct __attribute__((may_alias)) %s {' % fname]
        used_pad = set()
        def add_pad(off, size):
            base = 'unused_%x' % off
            nm = base
            k = 2
            while nm in used_pad:
                nm = '%s_%d' % (base, k)
                k += 1
            used_pad.add(nm)
            lines.append('    u8 %s[%d];' % (nm, size))
        cur = 0
        for rel, oldn, info in self.frame_field_order:
            if rel > cur:
                add_pad(cur, rel - cur)
            ptype0 = info['ptype']
            if not info['arr'] and '*' not in ptype0 and type_size_str(ptype0) != info['size']:
                sz = info['size']
                ptype0 = {1: 'u8', 2: 'u16', 4: 'u32', 8: 'u64'}.get(sz, ptype0)
            if info['arr']:
                if type_size_str(ptype0) * info['arr'] > info['size']:
                    ptype0 = info['type']
                    info['ptype'] = ptype0
                lines.append('    %s slot_%x[%d];' % (ptype0, info['off'], info['arr']))
                act = type_size_str(ptype0) * info['arr']
            else:
                lines.append('    %s slot_%x;' % (ptype0, info['off']))
                act = type_size_str(ptype0)
            if act < info['size']:
                add_pad(info['off'] + act, info['size'] - act)
            cur = rel + info['size']
        vfp_align = any(info.get('arr') and info['arr'] * type_size_str(info['ptype']) >= 16
                        for _rel, _oldn, info in self.frame_field_order)
        self.frame_need_align = vfp_align
        if packed and vfp_align:
            lines.append('} __attribute__((packed, aligned(16)));')
        elif packed:
            lines.append('} __attribute__((packed));')
        elif vfp_align:
            lines.append('} __attribute__((aligned(16)));')
        else:
            lines.append('};')
        has_ptr = any('*' in info['ptype'] for _, _, info in self.frame_field_order)
        if has_ptr:
            lines.append('#if __SIZEOF_POINTER__ == 4')
        for rel, oldn, info in self.frame_field_order:
            lines.append('_Static_assert(offsetof(%s, slot_%x) == 0x%x, "%s.slot_%x");' %
                         (fname, info['off'], rel, fname, info['off']))
        if has_ptr:
            lines.append('#endif')
        return '\n'.join(lines)

    def promote_frame_fields(self):
        if not hasattr(self, 'frame_fields'):
            return
        parent = self.build_parent_map()
        def is_frame_ref(e):
            return (isinstance(e, c_ast.StructRef) and
                    isinstance(e.name, c_ast.ID) and e.name.name == self.frame_var)
        def field_info(e):
            if is_frame_ref(e) and isinstance(e.field, c_ast.ID):
                return self.frame_fields.get(e.field.name)
            return None
        def can_promote(info, allow_arr=False):
            if info is None:
                return False
            if info.get('arr') and not allow_arr:
                return False
            pt = info.get('ptype', '')
            if '*' in pt:
                return False
            return pt not in ('u8', 's8', 'u16', 's16', 'float', 'double', 'u64', 's64')
        bad_slots = set()
        for n in walk(self.fd.body):
            if is_frame_ref(n) and isinstance(n.field, c_ast.ID):
                snm = n.field.name
                par = parent.get(id(n))
                if isinstance(par, c_ast.BinaryOp) and par.op in ('*', '/', '%', '<<', '>>', '&', '|', '^'):
                    bad_slots.add(snm)
                elif isinstance(par, c_ast.UnaryOp) and par.op in ('~', '-'):
                    bad_slots.add(snm)
                elif (isinstance(par, c_ast.Assignment) and par.lvalue is n
                      and isinstance(par.rvalue, c_ast.Constant) and const_int(par.rvalue) not in (None, 0)):
                    bad_slots.add(snm)
        def _unwrap_int_cast(e):
            while isinstance(e, c_ast.Cast) and not is_pointer_type(e.to_type):
                tt = ctype_text(e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type)
                if tt in ('s32', 'u32', 'int', 'unsigned int'):
                    e = e.expr
                else:
                    break
            return e
        for _ in range(4):
            changed = False
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.Assignment):
                    l, r = n.lvalue, n.rvalue
                    l_base = l.name if isinstance(l, c_ast.ArrayRef) else l
                    r_base = r.name if isinstance(r, c_ast.ArrayRef) else r
                    if is_frame_ref(l_base):
                        info = field_info(l_base)
                        if can_promote(info, allow_arr=True) and l_base.field.name not in bad_slots and self.hint_expr(r) == 'void *':
                            info['ptype'] = 'void *'
                            changed = True
                    if is_frame_ref(r_base) and is_frame_ref(l_base):
                        li = field_info(l_base); ri = field_info(r_base)
                        if can_promote(li, allow_arr=True) and l_base.field.name not in bad_slots and ri is not None and '*' in ri['ptype']:
                            li['ptype'] = 'void *'
                            changed = True
                        elif can_promote(ri, allow_arr=True) and r_base.field.name not in bad_slots and li is not None and '*' in li['ptype']:
                            ri['ptype'] = 'void *'
                            changed = True
                    elif is_frame_ref(r_base):
                        ri = field_info(r_base)
                        if can_promote(ri, allow_arr=True) and r_base.field.name not in bad_slots and self.hint_expr(l) == 'void *':
                            ri['ptype'] = 'void *'
                            changed = True
                elif isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type):
                    ex = n.expr
                    ex_base = ex.name if isinstance(ex, c_ast.ArrayRef) else ex
                    if is_frame_ref(ex_base):
                        info = field_info(ex_base)
                        if can_promote(info, allow_arr=True) and ex_base.field.name not in bad_slots:
                            info['ptype'] = 'void *'
                            changed = True
                    elif isinstance(ex, c_ast.BinaryOp) and ex.op in ('+', '-'):
                        if is_frame_ref(ex.left) and self.hint_expr(ex.right) != 'void *':
                            info = field_info(ex.left)
                            if can_promote(info) and ex.left.field.name not in bad_slots:
                                info['ptype'] = 'void *'
                                changed = True
                        elif ex.op == '+' and is_frame_ref(ex.right) and self.hint_expr(ex.left) != 'void *':
                            info = field_info(ex.right)
                            if can_promote(info) and ex.right.field.name not in bad_slots:
                                info['ptype'] = 'void *'
                                changed = True
                elif isinstance(n, c_ast.BinaryOp) and n.op in ('-', '==', '!='):
                    ul = _unwrap_int_cast(n.left)
                    ur = _unwrap_int_cast(n.right)
                    if is_frame_ref(ul) and self.hint_expr(ur) == 'void *':
                        info = field_info(ul)
                        if can_promote(info) and ul.field.name not in bad_slots:
                            info['ptype'] = 'void *'
                            changed = True
                    elif is_frame_ref(ur) and self.hint_expr(ul) == 'void *':
                        info = field_info(ur)
                        if can_promote(info) and ur.field.name not in bad_slots:
                            info['ptype'] = 'void *'
                            changed = True
            if not changed:
                break

    def frame_type(self, e):
        if isinstance(e, c_ast.StructRef):
            if id(e) in getattr(self, 'expr_ptrs', set()):
                return 'void *'
            ft = getattr(self, 'expr_types', {}).get(id(e))
            if ft is not None:
                if ft.startswith('float') or ft.startswith('double'): return 'float'
                if '*' in ft: return 'void *'
                return 'u32'
            if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None) and
                    isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(e.field.name)
                if info is not None:
                    if info.get('arr'):
                        return 'void *'
                    if '*' in info['ptype']:
                        return 'void *'
                    if info['ptype'].startswith('float') or info['ptype'].startswith('double'):
                        return 'float'
                    return 'u32'
        return None

    def collect_decls(self):
        decls = {}
        for n in walk(self.fd):
            if isinstance(n, c_ast.Decl) and n.name and n is not self.fd.decl:
                decls[n.name] = n
        return decls

    def build_parent_map(self):
        parent = {}
        for n in walk(self.fd):
            for _, ch in n.children():
                if isinstance(ch, list):
                    for x in ch:
                        if x is not None: parent[id(x)] = n
                elif ch is not None:
                    parent[id(ch)] = n
        self.parent_map = parent
        return parent

    def transform_globals(self):
        self.externs = []
        data_refs = {}
        for k, v in (self.fmeta.get('data_refs') or {}).items():
            try: data_refs[int(k, 16)] = v
            except ValueError: pass
        parent = self.build_parent_map()
        decls = self.collect_decls()
        # find global identifiers in the body
        gnames = {}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.ID):
                nm = n.name
                if nm.startswith(('FUN_', 'thunk_FUN_')):
                    continue
                m = re.search(r'_([0-9a-fA-F]{8})$', nm)
                if not m: continue
                addr = int(m.group(1), 16)
                if addr in data_refs or nm.startswith(('DAT_', 'PTR_', 's_')):
                    gnames.setdefault(nm, addr)
        self.data_syms = {}       # oldname -> (symbol, kind)
        self.data_ptr_names = set()
        # first classify obvious string and pointer symbols
        def is_str(nm, addr):
            d = data_refs.get(addr, {})
            return nm.startswith('s_') or d.get('dt') == 'string'
        def is_ptr_prefix(nm, addr):
            d = data_refs.get(addr, {})
            return nm.startswith('PTR_') or d.get('dt') in ('pointer', 'undefined *')
        # tentative declarations
        for nm, addr in gnames.items():
            if is_str(nm, addr):
                self.data_syms[nm] = ('gen_str_%08x' % addr, 'array', 'u8')
                self.data_ptr_names.add(nm)
        # classify remaining, iterating so pointer symbols known for expressions
        remaining = [nm for nm in gnames if nm not in self.data_syms]
        # pre-mark PTR_ as pointer
        for nm in remaining:
            addr = gnames[nm]
            if is_ptr_prefix(nm, addr):
                self.data_syms[nm] = ('gen_ptr_%08x' % addr, 'ptrvar', 'void *')
                self.data_ptr_names.add(nm)
        remaining = [nm for nm in gnames if nm not in self.data_syms]
        # pointer context detection for DAT_ symbols
        for nm in list(remaining):
            addr = gnames[nm]
            d = data_refs.get(addr, {})
            dt = d.get('dt')
            ptr_like = False
            array_like = False
            # check parents of every occurrence
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.ID) and n.name == nm:
                    par = parent.get(id(n))
                    if isinstance(par, c_ast.UnaryOp) and par.op == '&':
                        continue
                    if isinstance(par, c_ast.ArrayRef) and par.name is n:
                        array_like = True
                    if isinstance(par, c_ast.Cast) and is_pointer_type(par.to_type):
                        ptr_like = True
                    if isinstance(par, c_ast.Assignment) and par.lvalue is n:
                        if is_pointer_expr(par.rvalue, decls, self.data_ptr_names):
                            ptr_like = True
                    if isinstance(par, c_ast.BinaryOp) and par.op in ('==','!='):
                        other = par.right if par.left is n else par.left
                        if is_pointer_expr(other, decls, self.data_ptr_names):
                            ptr_like = True
                    if isinstance(par, c_ast.FuncCall) and par.name is not n:
                        # argument: check callee signature if available
                        pass
            if ptr_like or dt in ('pointer','undefined *'):
                self.data_syms[nm] = ('gen_ptr_%08x' % addr, 'ptrvar', 'void *')
                self.data_ptr_names.add(nm)
            else:
                scalar = 'u32'
                if dt in ('undefined1', 'undefined', 'char', 'byte'): scalar = 'u8'
                elif dt == 'undefined2': scalar = 'u16'
                elif array_like: scalar = 'u32' if dt not in ('undefined1','undefined') else 'u8'
                kind = 'array' if array_like else 'scalar'
                self.data_syms[nm] = ('gen_data_%08x' % addr, kind, scalar)
        # map original symbol address -> declaration (dedup by symbol name)
        seen = {}
        for nm, (sym, kind, ty) in self.data_syms.items():
            addr = int(re.search(r'_([0-9a-fA-F]{8})$', sym).group(1), 16)
            if kind == 'array':
                decl = 'extern %s %s[];' % (ty, sym)
            elif kind == 'ptrvar':
                decl = 'extern %s %s;' % (ty, sym)
            else:
                decl = 'extern %s %s;' % (ty, sym)
            if sym not in seen:
                seen[sym] = decl
                self.externs.append(decl)
        # replace IDs and & on arrays
        arr_syms = set(nm for nm, v in self.data_syms.items() if v[1] == 'array')
        # walk statements; need replace UnaryOp & ID array first, then IDs
        def repl(node):
            # returns node or None to continue
            if isinstance(node, c_ast.UnaryOp) and node.op == '&' and isinstance(node.expr, c_ast.ID) and node.expr.name in arr_syms:
                sym = self.data_syms[node.expr.name][0]
                return c_ast.ID(sym)
            return node
        self.replace_recursive(self.fd.body, repl)
        symmap = {nm: v[0] for nm, v in self.data_syms.items()}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.ID) and n.name in symmap:
                n.name = symmap[n.name]
        self.data_ptr_names = set(v[0] for v in self.data_syms.values() if v[1] in ('ptrvar', 'array'))

    def _sym_decl(self, sym, decl):
        if sym in self._sym_decls:
            if self._sym_decls[sym] != decl:
                raise RuntimeError('symbol conflict %s: %s vs %s' % (sym, self._sym_decls[sym], decl))
            return
        self._sym_decls[sym] = decl
        self.externs.append(decl)

    @staticmethod
    def _tag_for_type(ct):
        ct = ct.replace(' ', '')
        return ct.replace('*', 'ptr').replace('__', '_')

    def _absolute_store_ref(self, name):
        """`((uN *) ((__INTPTR_TYPE__) addr))[0]` for a Ghidra artifact store target; N is the width
        of the function's store at that offset (the base register holds the NULL object)."""
        a = int(name[-8:], 16)
        ctype = 'u32'
        size = self.fmeta.get('size') or 0
        code = INPUTS.code_bytes(self.addr, size) if (INPUTS is not None and size) else b''
        for i in range(0, len(code) - 3, 4):
            w = int.from_bytes(code[i:i + 4], 'little')
            op = w >> 26
            if op in (0x28, 0x29, 0x2b, 0x39) and ((w & 0xffff) - ((w & 0x8000) << 1)) & 0xffffffff == a:
                ctype = {0x28: 'u8', 0x29: 'u16'}.get(op, 'u32')  # sb, sh; sw and swc1 store a word
                break
        addr = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
            type=c_ast.TypeDecl(declname=None, quals=[], align=None, type=c_ast.IdentifierType(['__INTPTR_TYPE__']))),
            expr=c_ast.Constant('int', hex(a)))
        ptr = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
            type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                type=c_ast.IdentifierType([ctype])))), expr=addr)
        return c_ast.ArrayRef(ptr, c_ast.Constant('int', '0'))

    def transform_globals2(self):
        self.externs = []
        self._sym_decls = {}
        self.data_ptr_names = set()
        data_refs = {}
        for k, v in (self.fmeta.get('data_refs') or {}).items():
            try:
                data_refs[int(k, 16)] = v
            except ValueError:
                pass
        parent = self.build_parent_map()
        code_refs = self.fmeta.get('code_addr_refs')
        code_refs = set(code_refs) if code_refs is not None else None
        code_alias = self.fmeta.get('code_addr_alias') or {}

        def code_value(a):
            # EBOOT code the original computes as a relocated address (lui+addiu); without the
            # relocation the same Ghidra name is a plain number that stays put.
            return 0x28 <= a < 0x4767dc and (code_refs is None or a in code_refs)

        def code_addr_node(a, par):
            # The address of the code, never the word stored there: a function designator under a
            # pointer cast, gt_u32_from_ptr(...) where the value was an integer.
            fn = 'gen_func_%08x' % a
            self._sym_decl(fn, 'extern void %s(void);' % fn)
            if isinstance(par, c_ast.Cast) and (is_pointer_type(par.to_type) or is_func_ptr_type(par.to_type)):
                return c_ast.ID(fn)
            cv = c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=['const'], align=None,
                    type=c_ast.IdentifierType(['void']))))
            return c_ast.FuncCall(c_ast.ID('gt_u32_from_ptr'), c_ast.ExprList([c_ast.Cast(cv, c_ast.ID(fn))]))
        decls = self.collect_decls()
        known = set(decls.keys())
        known.add(self.name)
        known.update(self.param_names.values())
        known.update(self.local_names.values())
        if hasattr(self, 'frame_var'):
            known.add(self.frame_var)
        # Ghidra names an address it could not label <type>Ram<addr>. Past .text, inside the
        # loaded image (rodata, data, bss), that is an ordinary global: name it like one.
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.ID):
                m = re.match(r'^[A-Za-z]*Ram([0-9a-fA-F]{8})$', n.name)
                if m and 0x4767dc <= int(m.group(1), 16) < 0x5734ac:
                    n.name = 'DAT_' + m.group(1)
        # The rest are fields of the NULL object the code reaches after the (returning) assert
        # helper: reads become zero, stores keep the original's store to that absolute address.
        pat_art = re.compile(r'^(?:_DAT_00000000|[A-Za-z]*Ram[0-9a-fA-F]+)$')
        art_nodes = []
        lit_low = {}
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.ID):
                continue
            mf = re.match(r'^(?:thunk_)?FUN_([0-9a-fA-F]{8})$', n.name)
            if not mf:
                continue
            af = int(mf.group(1), 16)
            if af >= 0x4767dc:
                continue
            par = parent.get(id(n))
            if isinstance(par, c_ast.FuncCall) and par.name is n:
                continue
            if isinstance(par, c_ast.UnaryOp) and par.op == '&':
                continue
            lit_low[id(n)] = code_addr_node(af, par) if code_value(af) else c_ast.Constant('int', hex(af))
        occs = []
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.ID):
                continue
            nm = n.name
            if pat_art.match(nm):
                art_nodes.append(n)
                continue
            if nm in known or nm.startswith(('FUN_', 'thunk_FUN_')):
                continue
            par = parent.get(id(n))
            if isinstance(par, c_ast.StructRef) and par.field is n:
                continue
            m = re.match(r'^(.*)_([0-9a-fA-F]{8})$', nm)
            if not m:
                continue
            addr = int(m.group(2), 16)
            amp = None
            is_amp = False
            if isinstance(par, c_ast.UnaryOp) and par.op == '&' and par.expr is n:
                amp = par
                is_amp = True
            occs.append({'node': n, 'name': nm, 'addr': addr, 'amp': amp, 'is_amp': is_amp,
                         'parent': par})
        if art_nodes or lit_low:
            art_ids = set(id(x) for x in art_nodes)
            art_stores = {id(x): self._absolute_store_ref(x.name) for x in art_nodes
                          if isinstance(parent.get(id(x)), c_ast.Assignment) and parent[id(x)].lvalue is x}
            def repl_art(node):
                if id(node) in art_stores:
                    return art_stores[id(node)]
                if id(node) in art_ids:
                    return c_ast.Constant('int', '0')
                if id(node) in lit_low:
                    return lit_low[id(node)]
                return node
            self.replace_recursive(self.fd.body, repl_art)

        low_amp = {}
        kept_occs = []
        code_occ = {}
        for o in occs:
            if (o['is_amp'] and o['addr'] < 0x4767dc and
                    o['name'].startswith(('DAT_', '_DAT_'))):
                if code_value(o['addr']):
                    code_occ[id(o['amp'])] = (o['addr'], parent.get(id(o['amp'])))
                else:
                    low_amp[id(o['amp'])] = o['addr']
            elif ((code_value(o['addr']) or o['name'] in code_alias) and not o['name'].startswith(
                    ('DAT_', '_DAT_', 'PTR_', '_PTR_', 's_', 'LAB_', '_LAB_'))):
                # a named function used as a value (callback/data argument), or its address
                k = o['amp'] if o['is_amp'] else o['node']
                a = o['addr'] if code_value(o['addr']) else code_alias[o['name']]
                code_occ[id(k)] = (a, parent.get(id(k)))
            else:
                kept_occs.append(o)
        occs = kept_occs
        addr_by_node = {id(o['node']): o['addr'] for o in occs}
        ptr_addrs = set()

        def pointee_text(t):
            if isinstance(t, c_ast.Typename):
                t = t.type
            base = ptr_pointee(t)
            if base is None:
                return None
            txt = ctype_text(base)
            if txt in ('void', '?'):
                return 'u8'
            return txt

        def is_ptr_expr(e):
            if e is None:
                return False
            if isinstance(e, c_ast.UnaryOp) and e.op == '&':
                return True
            if isinstance(e, c_ast.Cast):
                return is_pointer_type(e.to_type)
            if isinstance(e, c_ast.ID):
                if e.name in self.data_ptr_names:
                    return True
                if id(e) in addr_by_node and addr_by_node[id(e)] in ptr_addrs:
                    return True
                d = decls.get(e.name)
                if d is not None and isinstance(d.type, c_ast.PtrDecl):
                    return True
                if isinstance(e.name, str) and re.match(r'^(local|auStack|uStack)_', e.name):
                    return False
                return False
            if isinstance(e, c_ast.FuncCall):
                if isinstance(e.name, c_ast.ID):
                    mm = re.search(r'_([0-9a-fA-F]{8})$', e.name.name)
                    if mm:
                        try:
                            ret, _ = get_callee_sig(int(mm.group(1), 16))
                            if '*' in ret:
                                return True
                        except Exception:
                            pass
                return False
            if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-'):
                return is_ptr_expr(e.left) or is_ptr_expr(e.right)
            return False

        def callee_arg_is_ptr(call, arg_node):
            if not isinstance(call, c_ast.FuncCall) or not isinstance(call.name, c_ast.ID):
                return False
            if call.args is None or call.args.exprs is None:
                return False
            try:
                idx = call.args.exprs.index(arg_node)
            except ValueError:
                return False
            mm = re.search(r'_([0-9a-fA-F]{8})$', call.name.name)
            if not mm:
                return False
            try:
                _, params = get_callee_sig(int(mm.group(1), 16))
            except Exception:
                return False
            if params is not None and idx < len(params):
                return '*' in params[idx]
            return False

        def find_enclosing_call(node):
            cur = node
            for _ in range(4):
                p = parent.get(id(cur))
                if isinstance(p, c_ast.FuncCall):
                    return p, cur
                if p is None:
                    return None, None
                cur = p
            return None, None

        changed = True
        while changed:
            changed = False
            for o in occs:
                if o['is_amp']:
                    continue
                if o['addr'] in ptr_addrs:
                    continue
                n = o['node']
                par = o['parent']
                pl = False
                if isinstance(par, c_ast.Cast):
                    pl = is_pointer_type(par.to_type) or is_func_ptr_type(par.to_type)
                elif isinstance(par, c_ast.Assignment) and par.rvalue is n:
                    pl = is_ptr_expr(par.lvalue)
                elif isinstance(par, c_ast.Assignment) and par.lvalue is n:
                    pl = is_ptr_expr(par.rvalue)
                elif isinstance(par, c_ast.BinaryOp) and par.op in ('==', '!=', '<', '>', '<=', '>='):
                    other = par.right if par.left is n else par.left
                    pl = is_ptr_expr(other)
                elif isinstance(par, c_ast.BinaryOp) and par.op in ('+', '-'):
                    other = par.right if par.left is n else par.left
                    if is_ptr_expr(other):
                        pl = True
                    else:
                        gp = parent.get(id(par))
                        if isinstance(gp, c_ast.Cast) and is_pointer_type(gp.to_type):
                            pl = True
                        elif isinstance(gp, c_ast.Assignment) and is_ptr_expr(gp.lvalue):
                            pl = True
                        elif isinstance(gp, c_ast.ExprList):
                            call, _ = find_enclosing_call(par)
                            if call is not None and callee_arg_is_ptr(call, par):
                                pl = True
                elif isinstance(par, c_ast.ArrayRef) and par.name is n:
                    pl = True
                elif isinstance(par, c_ast.UnaryOp) and par.op == '*':
                    pl = True
                elif isinstance(par, c_ast.Return):
                    rt = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
                    pl = rt is not None and isinstance(rt, c_ast.PtrDecl)
                elif isinstance(par, c_ast.ExprList):
                    call = parent.get(id(par))
                    if isinstance(call, c_ast.FuncCall) and callee_arg_is_ptr(call, n):
                        pl = True
                elif isinstance(par, c_ast.FuncCall):
                    if callee_arg_is_ptr(par, n):
                        pl = True
                if pl:
                    ptr_addrs.add(o['addr'])
                    changed = True

        def string_like(nm, addr):
            d = data_refs.get(addr, {})
            return nm.startswith('s_') or d.get('dt') == 'string'

        def infer_array_elem(o):
            amp = o['amp']
            par = o['parent']
            # parent is parent of ID; amp's parent is grandparent
            p2 = parent.get(id(amp))
            if isinstance(p2, c_ast.Cast):
                po = pointee_text(p2.to_type)
                if po:
                    return po
            if isinstance(p2, c_ast.Assignment):
                other = p2.rvalue if p2.lvalue is amp else p2.lvalue
                if isinstance(other, c_ast.ID):
                    d = decls.get(other.name)
                    if d is not None and isinstance(d.type, c_ast.PtrDecl):
                        po = pointee_text(d.type)
                        if po:
                            return po
                if isinstance(other, c_ast.Cast):
                    po = pointee_text(other.to_type)
                    if po:
                        return po
            if isinstance(p2, c_ast.BinaryOp):
                if p2.op in ('==', '!=', '<', '>', '<=', '>='):
                    other = p2.right if p2.left is amp else p2.left
                    if isinstance(other, c_ast.ID):
                        d = decls.get(other.name)
                        if d is not None and isinstance(d.type, c_ast.PtrDecl):
                            po = pointee_text(d.type)
                            if po:
                                return po
                if p2.op in ('+', '-'):
                    p3 = parent.get(id(p2))
                    if isinstance(p3, c_ast.Cast):
                        po = pointee_text(p3.to_type)
                        if po:
                            return po
                    if isinstance(p3, c_ast.Assignment):
                        l = p3.lvalue
                        if isinstance(l, c_ast.ID):
                            d = decls.get(l.name)
                            if d is not None and isinstance(d.type, c_ast.PtrDecl):
                                po = pointee_text(d.type)
                                if po:
                                    return po
            if isinstance(p2, c_ast.ExprList):
                call = parent.get(id(p2))
                if isinstance(call, c_ast.FuncCall) and isinstance(call.name, c_ast.ID):
                    ex = p2.exprs
                    try:
                        idx = ex.index(amp)
                    except ValueError:
                        idx = -1
                    mm = re.search(r'_([0-9a-fA-F]{8})$', call.name.name)
                    if idx >= 0 and mm:
                        try:
                            _, params = get_callee_sig(int(mm.group(1), 16))
                            if params and idx < len(params) and '*' in params[idx]:
                                txt = params[idx].replace('*', '', 1).strip()
                                if txt and txt != 'void':
                                    return txt
                        except Exception:
                            pass
            return 'u8'

        def scalar_type(o):
            nm = o['name']
            addr = o['addr']
            d = data_refs.get(addr, {})
            par = o['parent']
            if isinstance(par, c_ast.Cast) and not is_pointer_type(par.to_type):
                txt = ctype_text(par.to_type.type if isinstance(par.to_type, c_ast.Typename) else par.to_type)
                if txt in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'float'):
                    return txt
            dt = d.get('dt')
            if dt == 'undefined1' or dt == 'undefined' or dt == 'byte' or dt == 'char':
                return 'u8'
            if dt == 'undefined2':
                return 'u16'
            if dt == 'undefined8':
                return 'u64'
            if dt == 'float':
                return 'float'
            return 'u32'

        scalar_sym_names = {
            'u8': ('gen_u8_', 'u8'), 's8': ('gen_s8_', 's8'),
            'u16': ('gen_u16_', 'u16'), 's16': ('gen_s16_', 's16'),
            'u32': ('gen_data_', 'u32'), 's32': ('gen_s32_', 's32'),
            'u64': ('gen_u64_', 'u64'), 's64': ('gen_s64_', 's64'),
            'float': ('gen_f32_', 'float'),
        }

        repl = {k: code_addr_node(a, par) for k, (a, par) in code_occ.items()}
        self._low_lit_ids = set()
        for k, a in low_amp.items():
            tn = c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['u8']))))
            inner = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['__INTPTR_TYPE__']))),
                expr=c_ast.Constant('int', hex(a)))
            cn = c_ast.Cast(to_type=tn, expr=inner)
            self._low_lit_ids.add(id(cn))
            repl[k] = cn
        for o in occs:
            nm = o['name']
            addr = o['addr']
            n = o['node']
            if o['is_amp']:
                if string_like(nm, addr):
                    sym = 'gen_str_%08x' % addr
                    self._sym_decl(sym, 'extern u8 %s[];' % sym)
                    repl[id(o['amp'])] = c_ast.ID(sym)
                    self.data_ptr_names.add(sym)
                    continue
                if nm.startswith(('LAB_', '_LAB_')):
                    sym = 'gen_code_%08x' % addr
                    self._sym_decl(sym, 'extern u8 %s[];' % sym)
                    repl[id(o['amp'])] = c_ast.ID(sym)
                    self.data_ptr_names.add(sym)
                    continue
                if nm.startswith(('PTR_', '_PTR_')):
                    sym = 'gen_tbl_%08x' % addr
                    self._sym_decl(sym, 'extern u8 *%s[];' % sym)
                    repl[id(o['amp'])] = c_ast.ID(sym)
                    self.data_ptr_names.add(sym)
                    continue
                elem = infer_array_elem(o)
                tag = self._tag_for_type(elem)
                sym = 'gen_arr%s_%08x' % (tag, addr)
                self._sym_decl(sym, 'extern %s %s[];' % (elem, sym))
                repl[id(o['amp'])] = c_ast.ID(sym)
                self.data_ptr_names.add(sym)
                continue
            # bare value use
            if string_like(nm, addr):
                sym = 'gen_str_%08x' % addr
                self._sym_decl(sym, 'extern u8 %s[];' % sym)
                repl[id(n)] = c_ast.ID(sym)
                self.data_ptr_names.add(sym)
                continue
            if nm.startswith(('LAB_', '_LAB_')):
                sym = 'gen_code_%08x' % addr
                self._sym_decl(sym, 'extern u8 %s[];' % sym)
                repl[id(n)] = c_ast.ID(sym)
                self.data_ptr_names.add(sym)
                continue
            if nm.startswith(('PTR_', '_PTR_')):
                sym = 'gen_ptr_%08x' % addr
                self._sym_decl(sym, 'extern void *%s;' % sym)
                repl[id(n)] = c_ast.ID(sym)
                self.data_ptr_names.add(sym)
                continue
            if addr in ptr_addrs:
                sym = 'gen_ptr_%08x' % addr
                self._sym_decl(sym, 'extern void *%s;' % sym)
                repl[id(n)] = c_ast.ID(sym)
                self.data_ptr_names.add(sym)
                continue
            st = scalar_type(o)
            prefix, ctype = scalar_sym_names[st]
            sym = '%s%08x' % (prefix, addr)
            self._sym_decl(sym, 'extern %s %s;' % (ctype, sym))
            repl[id(n)] = c_ast.ID(sym)

        def apply(node):
            if id(node) in repl:
                return repl[id(node)]
            return node
        self.replace_recursive(self.fd.body, apply)
        # Function/label addresses used as values (callbacks, data args) are
        # referenced by address-suffixed extern symbols, never literals.
        fval = {}
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.ID):
                continue
            nm = n.name
            if nm.startswith('FUN_') or nm.startswith('thunk_FUN_') or nm.startswith('LAB_'):
                par = parent.get(id(n))
                if isinstance(par, c_ast.FuncCall) and par.name is n:
                    continue
                mm = re.search(r'_([0-9a-fA-F]{8})$', nm)
                if not mm:
                    continue
                addr = int(mm.group(1), 16)
                prefix = 'gen_label_' if nm.startswith('LAB_') else 'gen_func_'
                sym = '%s%08x' % (prefix, addr)
                fval[id(n)] = sym
                if prefix == 'gen_func_':
                    self._sym_decl(sym, 'extern void %s(void);' % sym)
                else:
                    self._sym_decl(sym, 'extern u8 %s[];' % sym)
        if fval:
            def repl_fval(node):
                if id(node) in fval:
                    return c_ast.ID(fval[id(node)])
                return node
            self.replace_recursive(self.fd.body, repl_fval)

    def replace_recursive(self, node, fn):
        for name, child in list(node.children()):
            if isinstance(child, list):
                for i, x in enumerate(child):
                    nx = fn(x)
                    if nx is not None and nx is not x:
                        child[i] = nx
                        x = nx
                    if isinstance(x, c_ast.Node):
                        self.replace_recursive(x, fn)
            elif child is not None:
                nx = fn(child)
                if nx is not None and nx is not child:
                    child_set(node, name, nx)
                    child = nx
                if isinstance(child, c_ast.Node):
                    self.replace_recursive(child, fn)

    def set_decl_pointer(self, decl, struct_typedef):
        # change type of decl to struct_typedef *
        decl.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                     type=c_ast.IdentifierType([struct_typedef])))
        set_typename_declname(decl.type, decl.name)

    def collect_fields(self):
        """Find pointer base variables and their field accesses.
        Returns dict var -> {'fields': {(off, type): node list}, 'bad':reason}."""
        parent = {}
        for n in walk(self.fd):
            for _, ch in n.children():
                if isinstance(ch, list):
                    for x in ch:
                        if x is not None: parent[id(x)] = n
                elif ch is not None:
                    parent[id(ch)] = n
        info = {}
        def get_var_map(name):
            if name not in info:
                info[name] = {'fields': {}, 'bad': set(), 'pointer_decl': None}
            return info[name]
        # find variable decls and whether pointer
        decls = {}
        for n in walk(self.fd):
            if isinstance(n, c_ast.Decl) and n.name:
                decls[n.name] = n
        # First pass: collect direct derefs and array refs
        for n in walk(self.fd.body):
            # deref pattern
            if isinstance(n, c_ast.UnaryOp) and n.op == '*':
                par0 = parent.get(id(n))
                if isinstance(par0, c_ast.FuncCall) and par0.name is n:
                    continue
                inner = n.expr
                typ = None
                base = inner
                # strip pointer casts
                while isinstance(base, c_ast.Cast) and is_pointer_type(base.to_type):
                    typ = ptr_pointee(base.to_type)
                    base = base.expr
                # strip outer casts around id/arithmetic? 
                if isinstance(base, c_ast.ID):
                    vn = base.name
                    off = 0
                else:
                    vn, off = decompose_addr(base, decls)
                    if vn is None:
                        continue  # dynamic deref not handled here; check later
                if vn not in decls:
                    continue
                d = decls[vn]
                if typ is None:
                    # type comes from decl
                    if isinstance(d.type, c_ast.PtrDecl):
                        typ = d.type.type
                    else:
                        typ = None
                if typ is None:
                    info.setdefault(vn, {'fields': {}, 'bad': set(), 'pointer_decl': d})['bad'].add('no type')
                    continue
                par = parent.get(id(n))
                if is_pointer_type(typ) or is_func_ptr_type(typ) or (isinstance(par, c_ast.Cast) and is_pointer_type(par.to_type)):
                    # pointer-valued field: treat void*
                    ft = 'void *'
                else:
                    ft = scalar_field_type(typ)
                    if ft.startswith('Vtable_'):
                        ft = 'u32'
                    # if unresolved typedef? skip
                rec = get_var_map(vn)
                rec['pointer_decl'] = d
                # record node to replace
                rec['fields'].setdefault((off, ft), []).append(('deref', n, typ, d, vn))
            elif isinstance(n, c_ast.ArrayRef):
                if isinstance(n.name, c_ast.ID) and isinstance(n.subscript, c_ast.Constant):
                    try: idx = int(n.subscript.value, 0)
                    except ValueError: continue
                    vn = n.name.name
                    if vn not in decls: continue
                    d = decls[vn]
                    if not isinstance(d.type, c_ast.PtrDecl):
                        continue
                    pointee = d.type.type
                    par = parent.get(id(n))
                    if is_pointer_type(pointee) or is_func_ptr_type(pointee) or (isinstance(par, c_ast.Cast) and is_pointer_type(par.to_type)):
                        ft = 'void *'
                    else:
                        ft = scalar_field_type(pointee)
                        if ft.startswith('Vtable_'):
                            ft = 'u32'
                    off = idx * type_size(pointee)
                    rec = get_var_map(vn)
                    rec['pointer_decl'] = d
                    rec['fields'].setdefault((off, ft), []).append(('index', n, pointee, d, vn))
        # delete internal keys for clarity
        return info, decls

    def simplify_null_casts(self):
        def repl(node):
            if isinstance(node, c_ast.Cast) and is_pointer_type(node.to_type):
                c = const_int(node.expr) if isinstance(node.expr, c_ast.Constant) else None
                if c == 0:
                    return c_ast.Constant('int', '0')
            return node
        self.replace_recursive(self.fd.body, repl)

    def _is_local_or_param(self, name):
        if name in self.param_names.values(): return True
        if name in self.local_names.values(): return True
        return name in self.decls

    def mark_pointer_fields(self):
        parent = {}
        for n in walk(self.fd):
            for name, ch in n.children():
                if isinstance(ch, list):
                    for x in ch:
                        if x is not None: parent[id(x)] = n
                elif ch is not None:
                    parent[id(ch)] = n
        node_to_field = {}
        for vn, rec in self.info.items():
            for (off, ft), nodes in rec['fields'].items():
                for kind, node, typ, d, vn2 in nodes:
                    node_to_field[id(node)] = (vn, off, ft)
        pending_views = set(vn for vn, rec in self.info.items() if rec['fields'])
        ptr_locals = set(pending_views)
        arrays = set(vn for vn, d in self.decls.items() if isinstance(d.type, c_ast.ArrayDecl))
        for vn, d in self.decls.items():
            if isinstance(d.type, c_ast.PtrDecl):
                ptr_locals.add(vn)
        def id_ptr(n):
            return isinstance(n, c_ast.ID) and n.name in ptr_locals
        def is_ptr_expr(n):
            if n is None: return False
            if isinstance(n, c_ast.UnaryOp) and n.op == '&': return True
            if isinstance(n, c_ast.ID):
                if n.name in ptr_locals or n.name in self.data_ptr_names or n.name in arrays:
                    return True
                return False
            if isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type):
                return True
            if isinstance(n, c_ast.StructRef):
                # field pointer status via node_to_field not tracking StructRef yet; return false here
                return False
            return False
        # fixpoint: locals that carry pointers
        for _ in range(5):
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.Assignment):
                    continue
                l, r = n.lvalue, n.rvalue
                # if assigning pointer-ish to ID local/param
                if isinstance(l, c_ast.ID) and l.name not in ptr_locals and l.name not in arrays and self._is_local_or_param(l.name):
                    if is_ptr_expr(r):
                        ptr_locals.add(l.name); changed = True
                # if RHS ID local and LHS pointer-ish view/local
                if isinstance(r, c_ast.ID) and r.name not in ptr_locals and r.name not in arrays and self._is_local_or_param(r.name):
                    if isinstance(l, c_ast.ID) and l.name in ptr_locals:
                        ptr_locals.add(r.name); changed = True
                    if id(l) in node_to_field and node_to_field[id(l)][2] == 'void *':
                        ptr_locals.add(r.name); changed = True
            # calls: mark args locals if callee expects pointer
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID):
                    args = n.args.exprs if (n.args is not None and n.args.exprs is not None) else []
                    nm = n.name.name
                    cps = None
                    if nm == self.old_fn or nm == self.name:
                        cps = []
                        for p in self.param_decls:
                            if p.name in pending_views or isinstance(p.type, c_ast.PtrDecl):
                                cps.append('void *')
                            else:
                                cps.append(ctype_text(p.type))
                    else:
                        m = re.search(r'_([0-9a-fA-F]{8})$', nm)
                        if m:
                            try: _, cps = get_callee_sig(int(m.group(1),16))
                            except Exception: cps = None
                    if cps is not None and len(cps) == len(args):
                        for a, p in zip(args, cps):
                            if '*' in p and isinstance(a, c_ast.ID) and a.name not in ptr_locals and a.name not in arrays and self._is_local_or_param(a.name):
                                ptr_locals.add(a.name); changed = True
                if isinstance(n, c_ast.Return) and n.expr is not None and isinstance(n.expr, c_ast.ID) and n.expr.name not in ptr_locals and self._is_local_or_param(n.expr.name):
                    ret_t = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
                    if ret_t is not None and isinstance(ret_t, c_ast.PtrDecl):
                        ptr_locals.add(n.expr.name); changed = True
            if not changed:
                break
        # change non-view ptr locals/params to void *
        for vn in ptr_locals:
            if vn in pending_views:
                continue
            d = self.decls.get(vn)
            if d is not None and not isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['void'])))
                set_typename_declname(d.type, vn)
        # compute field accesses to become pointer
        changes = set()
        def mark(vn, off, ft, node):
            if ft != 'void *':
                changes.add((vn, off, ft, id(node)))
        def par_call_arg(node):
            par = parent.get(id(node))
            if isinstance(par, c_ast.ExprList):
                par2 = parent.get(id(par))
                if isinstance(par2, c_ast.FuncCall):
                    return par2, par
            return None, None
        def wanted_ptr_arg(callnode, arglist, node):
            ex = arglist.exprs if arglist is not None and arglist.exprs is not None else []
            if node not in ex: return False
            idx = ex.index(node)
            nm = callnode.name.name if isinstance(callnode.name, c_ast.ID) else ''
            cps = None
            if nm == self.old_fn or nm == self.name:
                cps = []
                for p in self.param_decls:
                    if p.name in pending_views or isinstance(p.type, c_ast.PtrDecl):
                        cps.append('void *')
                    else:
                        cps.append(ctype_text(p.type))
            else:
                m = re.search(r'_([0-9a-fA-F]{8})$', nm)
                if m:
                    try: _, cps = get_callee_sig(int(m.group(1),16))
                    except Exception: cps = None
            return cps is not None and idx < len(cps) and '*' in cps[idx]
        def context_requires_ptr(node):
            p = parent.get(id(node))
            if p is None: return False
            if isinstance(p, c_ast.Cast):
                return is_pointer_type(p.to_type)
            if isinstance(p, c_ast.BinaryOp) and p.op in ('+','-'):
                # pointer arithmetic (only if other side const or pointer)
                return context_requires_ptr(p)
            if isinstance(p, c_ast.Assignment) and p.rvalue is node:
                l = p.lvalue
                if isinstance(l, c_ast.ID) and l.name in ptr_locals:
                    return True
                if id(l) in node_to_field:
                    lo, loff, lft = node_to_field[id(l)]
                    if lft == 'void *':
                        return True
                return False
            if isinstance(p, c_ast.Return):
                ret_t = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
                return ret_t is not None and isinstance(ret_t, c_ast.PtrDecl)
            if isinstance(p, c_ast.ExprList):
                p2 = parent.get(id(p))
                if isinstance(p2, c_ast.FuncCall):
                    return wanted_ptr_arg(p2, p, node)
            if isinstance(p, c_ast.BinaryOp) and p.op in ('==','!='):
                other = p.right if p.left is node else p.left
                if isinstance(other, c_ast.UnaryOp) and other.op == '&': return True
                if isinstance(other, c_ast.ID) and other.name in ptr_locals: return True
            return False
        for vn, rec in self.info.items():
            for (off, ft), nodes in rec['fields'].items():
                for kind, node, typ, d, vn2 in nodes:
                    par = parent.get(id(node))
                    if par is None: continue
                    if isinstance(par, c_ast.Assignment):
                        if par.lvalue is node and is_ptr_expr(par.rvalue):
                            mark(vn, off, ft, node)
                        elif (par.lvalue is node and ft in ('s32', 'u32')
                              and isinstance(par.rvalue, c_ast.Cast) and not is_pointer_type(par.rvalue.to_type)
                              and ctype_text(par.rvalue.to_type) in ('s32', 'u32')
                              and is_ptr_expr(par.rvalue.expr)):
                            mark(vn, off, ft, node)
                            par.rvalue = par.rvalue.expr
                    if context_requires_ptr(node):
                        mark(vn, off, ft, node)
                    if isinstance(par, c_ast.Cast) and is_pointer_type(par.to_type):
                        mark(vn, off, ft, node)
                    if isinstance(par, c_ast.Return):
                        ret_t = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
                        if ret_t is not None and isinstance(ret_t, c_ast.PtrDecl):
                            mark(vn, off, ft, node)
                    if isinstance(par, c_ast.BinaryOp) and par.op in ('==','!='):
                        other = par.right if par.left is node else par.left
                        if isinstance(other, c_ast.UnaryOp) and other.op == '&':
                            mark(vn, off, ft, node)
                        elif isinstance(other, c_ast.ID) and other.name in ptr_locals:
                            mark(vn, off, ft, node)
                    # call arg (direct or via ExprList)
                    callnode, arglist = par_call_arg(node)
                    if callnode is not None:
                        if wanted_ptr_arg(callnode, arglist, node):
                            mark(vn, off, ft, node)
        if changes:
            moved_ids = {cid for _vn, _off, _ft, cid in changes}
            for vn, rec in self.info.items():
                out_fields = {}
                for key in list(rec['fields'].keys()):
                    off, ft = key
                    keep = []
                    for item in rec['fields'][key]:
                        node = item[1]
                        if ft != 'void *' and id(node) in moved_ids and any(
                                v == vn and o == off and f == ft for v, o, f, _cid in changes):
                            out_fields.setdefault((off, 'void *'), []).append(item)
                            node_to_field[id(node)] = (vn, off, 'void *')
                        else:
                            keep.append(item)
                    if keep:
                        out_fields.setdefault(key, []).extend(keep)
                rec['fields'] = out_fields

    def _strip_ptr_casts(self, e):
        while isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
            e = e.expr
        return e

    def _slot_base(self, e):
        e = self._strip_ptr_casts(e)
        off = 0
        if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-'):
            c = const_int(e.right)
            if c is not None:
                off = c
                base = e.left
            else:
                c = const_int(e.left)
                if c is None:
                    return None
                off = c
                base = e.right
            e = base
        base = self._strip_ptr_casts(e)
        if isinstance(base, c_ast.UnaryOp) and base.op == '*':
            if isinstance(base.expr, c_ast.ID):
                return ('obj', base.expr.name, off)
            return ('objexpr', base.expr, off)
        if isinstance(base, c_ast.ID):
            return ('vt', base.name, off)
        return None

    def _parse_slot_load(self, e):
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            inner = self._strip_ptr_casts(e.expr)
            if isinstance(inner, c_ast.Cast):
                tt = inner.to_type
                t = tt.type if isinstance(tt, c_ast.Typename) else tt
                b = base_type_name(t)
                if 'code' in b and isinstance(tt, c_ast.Typename) and isinstance(tt.type, c_ast.PtrDecl):
                    return self._slot_base(inner.expr)
            # handle *(code **)(...) where Cast may be wrapped by PtrDecl? fallback
            if isinstance(e.expr, c_ast.Cast):
                tt = e.expr.to_type
                t = tt.type if isinstance(tt, c_ast.Typename) else tt
                if 'code' in base_type_name(t):
                    return self._slot_base(e.expr.expr)
        if isinstance(e, c_ast.Cast):
            tt = e.to_type
            t = tt.type if isinstance(tt, c_ast.Typename) else tt
            if 'code' in base_type_name(t):
                if isinstance(e.expr, c_ast.UnaryOp) and e.expr.op == '*':
                    return self._slot_base(e.expr.expr)
                if isinstance(e.expr, c_ast.ArrayRef) and isinstance(e.expr.name, c_ast.ID):
                    idx = const_int(e.expr.subscript)
                    if idx is not None and idx >= 0:
                        return ('vt', e.expr.name.name, idx * 4)
        return None

    def _vt_arg_hint(self, e, decls):
        if e is None:
            return 'u32'
        if isinstance(e, c_ast.UnaryOp) and e.op == '&':
            return 'void *'
        if isinstance(e, c_ast.Cast):
            t = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            txt = ctype_text(t)
            if '*' in txt or is_func_ptr_type(e.to_type):
                return 'void *'
            if txt.startswith('float') or txt.startswith('double'):
                return 'float'
            return self._vt_arg_hint(e.expr, decls)
        if isinstance(e, c_ast.ID):
            n = e.name
            if n in self.data_ptr_names:
                return 'void *'
            d = decls.get(n)
            if d is not None:
                if isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                    return 'void *'
                txt = ctype_text(d.type)
                if txt.startswith('float') or txt.startswith('double'):
                    return 'float'
                if txt in ('u64', 's64'):
                    return 'u64'
            return 'u32'
        if isinstance(e, c_ast.Constant):
            if e.type == 'float':
                return 'float'
            s = e.value.rstrip('uUlL')
            try:
                if int(s, 0) > 0xffffffff:
                    return 'u64'
            except Exception:
                pass
            return 'u32'
        if isinstance(e, c_ast.BinaryOp):
            hl = self._vt_arg_hint(e.left, decls)
            hr = self._vt_arg_hint(e.right, decls)
            if 'void *' in (hl, hr):
                return 'void *'
            if 'float' in (hl, hr):
                return 'float'
            if 'u64' in (hl, hr):
                return 'u64'
            return 'u32'
        if isinstance(e, c_ast.FuncCall):
            if isinstance(e.name, c_ast.ID):
                mm = re.search(r'_([0-9a-fA-F]{8})$', e.name.name)
                if mm:
                    try:
                        ret, _ = get_callee_sig(int(mm.group(1), 16))
                        if '*' in ret:
                            return 'void *'
                        if ret.startswith('float') or ret.startswith('double'):
                            return 'float'
                        if ret in ('undefined8', 'u64', 's64'):
                            return 'u64'
                    except Exception:
                        pass
            return 'u32'
        if isinstance(e, c_ast.StructRef):
            return 'u32'
        return 'u32'

    def _vt_ret_type(self, callnode, parent, decls):
        par = parent.get(id(callnode))

        def map_decl_type(d):
            if d is None:
                return None
            t = d.type
            if isinstance(t, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                return 'void *'
            txt = ctype_text(t)
            if txt in ('float', 'double', 'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64'):
                return txt
            return None

        if par is None:
            return 'void'
        if isinstance(par, (c_ast.Compound, c_ast.If, c_ast.For, c_ast.While, c_ast.DoWhile, c_ast.Label)):
            return 'void'
        if isinstance(par, c_ast.Assignment):
            if par.rvalue is callnode:
                if isinstance(par.lvalue, c_ast.ID):
                    r = map_decl_type(decls.get(par.lvalue.name))
                    if r:
                        return r
                if isinstance(par.lvalue, c_ast.Cast):
                    tt = par.lvalue.to_type.type if isinstance(par.lvalue.to_type, c_ast.Typename) else par.lvalue.to_type
                    txt = ctype_text(tt)
                    if '*' in txt:
                        return 'void *'
                    if txt.startswith('float'):
                        return 'float'
                    if txt in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64'):
                        return txt
            return 'u32'
        if isinstance(par, c_ast.Return):
            rt = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
            if rt is None:
                return 'u32'
            if isinstance(rt, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                return 'void *'
            txt = ctype_text(rt)
            if txt.startswith('float'):
                return 'float'
            if txt.startswith('double'):
                return 'double'
            if txt in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64'):
                return txt
            return 'u32'
        if isinstance(par, c_ast.Cast):
            tt = par.to_type.type if isinstance(par.to_type, c_ast.Typename) else par.to_type
            txt = ctype_text(tt)
            if '*' in txt or is_func_ptr_type(par.to_type):
                return 'void *'
            if txt.startswith('float'):
                return 'float'
            if txt in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64'):
                return txt
            return 'u32'
        if isinstance(par, c_ast.BinaryOp):
            hl = self._vt_arg_hint(par.left, decls)
            hr = self._vt_arg_hint(par.right, decls)
            if 'float' in (hl, hr):
                return 'float'
            if 'void *' in (hl, hr) and par.op in ('==', '!=', '+', '-'):
                return 'void *'
            if par.op in ('==', '!=', '<', '>', '<=', '>='):
                return 'u32'
            if 'u64' in (hl, hr):
                return 'u64'
            return 's32'
        if isinstance(par, c_ast.UnaryOp):
            if par.op == '*':
                return 'void *'
            if par.op in ('!', '~'):
                return 'u32'
            return 'u32'
        if isinstance(par, c_ast.ExprList):
            call = parent.get(id(par))
            if isinstance(call, c_ast.FuncCall) and isinstance(call.name, c_ast.ID):
                mm = re.search(r'_([0-9a-fA-F]{8})$', call.name.name)
                if mm:
                    try:
                        _, params = get_callee_sig(int(mm.group(1), 16))
                        if params and par.exprs is not None and callnode in par.exprs:
                            idx = par.exprs.index(callnode)
                            if idx < len(params):
                                p = params[idx]
                                if '*' in p:
                                    return 'void *'
                                if p.startswith('float'):
                                    return 'float'
                                p2 = re.sub(r'\b(undefined[0-9]*|uint)\b', 'u32', p).strip()
                                if p2 in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64'):
                                    return p2
                    except Exception:
                        pass
            return 'u32'
        return 'u32'

    def transform_vtables(self):
        decls = self.collect_decls()
        parent = self.build_parent_map()
        self.forced_view_fields = getattr(self, 'forced_view_fields', {})
        # Collect indirect call sites
        direct_sites = []
        pcvar_sites = {}
        unhandled = []
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.FuncCall) or isinstance(n.name, c_ast.ID):
                continue
            if isinstance(n.name, c_ast.UnaryOp) and n.name.op == '*':
                sl = self._parse_slot_load(n.name.expr)
                if sl is not None:
                    direct_sites.append((n, sl))
                    continue
                inner = self._strip_ptr_casts(n.name.expr)
                if isinstance(inner, c_ast.ID):
                    pcvar_sites.setdefault(inner.name, []).append(n)
                    continue
            unhandled.append('indirect call')
        # collect function pointer locals (assigned from slot loads or dynamic PMF expressions)
        pc_assigns = {}
        dyn_pcvars = set()
        dyn_pc_assigns = {}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID):
                d = decls.get(n.lvalue.name)
                is_fp = d is not None and is_func_ptr_type(d.type)
                sl = self._parse_slot_load(n.rvalue)
                if is_fp or sl is not None or n.lvalue.name in pcvar_sites:
                    if n.lvalue.name in pcvar_sites:
                        dyn_pc_assigns.setdefault(n.lvalue.name, []).append(n)
                    if sl is None:
                        if n.lvalue.name in pcvar_sites:
                            dyn_pcvars.add(n.lvalue.name)
                        continue
                    pc_assigns.setdefault(n.lvalue.name, []).append((n, sl))
        # Also mark pcvar as dynamic if used in pointer arithmetic (e.g. pcVar + vtable) or multi-site different arity
        for pname, sites in pcvar_sites.items():
            if len({len(s.args.exprs) if (s.args and s.args.exprs) else 0 for s in sites}) > 1:
                dyn_pcvars.add(pname)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.BinaryOp) and n.op in ('+', '-'):
                if isinstance(n.left, c_ast.ID) and n.left.name in pcvar_sites:
                    dyn_pcvars.add(n.left.name)
                if isinstance(n.right, c_ast.ID) and n.right.name in pcvar_sites:
                    dyn_pcvars.add(n.right.name)
        for pname in dyn_pcvars:
            pc_assigns.pop(pname, None)
        if unhandled:
            pass  # residual conversion casts these indirect call expressions
        # find vt locals mapped from obj deref
        vtvar_obj = {}
        vtvar_objexpr = {}
        vtvar_assign_nodes = {}
        vt_bases = set()
        for _, sl in direct_sites:
            if sl[0] == 'vt':
                vt_bases.add(sl[1])
        for name, assigns in pc_assigns.items():
            for an, sl in assigns:
                if sl[0] == 'vt':
                    vt_bases.add(sl[1])
        for name in vt_bases:
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID) and n.lvalue.name == name:
                    rhs = self._strip_ptr_casts(n.rvalue)
                    if isinstance(rhs, c_ast.UnaryOp) and rhs.op == '*':
                        if isinstance(rhs.expr, c_ast.ID):
                            objn = rhs.expr.name
                            vtvar_obj.setdefault(name, objn)
                            vtvar_assign_nodes.setdefault(name, []).append((n, objn))
                        else:
                            o = self._strip_ptr_casts(rhs.expr)
                            is_frame_obj = (isinstance(o, c_ast.StructRef) and
                                isinstance(o.name, c_ast.ID) and
                                o.name.name == getattr(self, 'frame_var', None) and
                                isinstance(o.field, c_ast.ID) and
                                hasattr(self, 'frame_fields') and
                                (self.frame_fields.get(o.field.name) or {}).get('arr') != 1)
                            is_framearr = (isinstance(o, c_ast.ArrayRef) and
                                isinstance(o.name, c_ast.StructRef) and
                                isinstance(o.name.name, c_ast.ID) and
                                o.name.name == getattr(self, 'frame_var', None) and
                                isinstance(o.name.field, c_ast.ID) and
                                hasattr(self, 'frame_fields') and
                                (self.frame_fields.get(o.name.field.name) or {}).get('arr'))
                            if is_frame_obj or is_framearr:
                                vtvar_objexpr.setdefault(name, o)
                                vtvar_assign_nodes.setdefault(name, []).append((n, o))
        # vtable struct registries (signatures resolved at emission time)
        self._vt_struct_fields = {}
        self._vt_struct_order = []
        self._vt_struct_map = {}
        self._vt_pcvar_meta = {}
        self._vt_typedef_names = {}

        def vt_type_for(kind, name):
            if kind == 'vt' and name in vtvar_obj:
                kind = 'obj'
                name = vtvar_obj[name]
            existing = self._vt_struct_map.get((kind, name))
            if existing:
                return existing
            vtname = 'Vtable_%s_%s' % (self.a8, name)
            self._vt_struct_map[(kind, name)] = vtname
            self._vt_struct_order.append(vtname)
            self._vt_struct_fields[vtname] = {}
            if kind == 'obj':
                self.forced_view_fields.setdefault(name, {})
                self.forced_view_fields[name][0] = vtname + ' *'
            return vtname

        def register_slot(sl, site):
            kind, name, off = sl
            vtname = vt_type_for(kind, name)
            flds = self._vt_struct_fields[vtname]
            flds.setdefault(off, []).append(site)
            return vtname

        self._obj_views = {}

        def obj_expr_storage(obj):
            o = self._strip_ptr_casts(obj)
            if isinstance(o, c_ast.ArrayRef):
                idx = const_int(o.subscript)
                if idx is None:
                    return None
                nm = o.name
                if (isinstance(nm, c_ast.StructRef) and
                        isinstance(nm.name, c_ast.ID) and
                        nm.name.name == getattr(self, 'frame_var', None) and
                        isinstance(nm.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(nm.field.name)
                    if info is not None and info.get('arr'):
                        return ('framearr', nm.field.name, idx)
                if isinstance(nm, c_ast.ID) and nm.name in decls:
                    d = decls[nm.name]
                    if isinstance(d.type, c_ast.ArrayDecl):
                        return ('arr', nm.name, idx)
            if (isinstance(o, c_ast.StructRef) and
                    isinstance(o.name, c_ast.ID) and
                    o.name.name == getattr(self, 'frame_var', None) and
                    isinstance(o.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                return ('frame', o.field.name)
            try:
                txt = c_generator.CGenerator().visit(o)
            except Exception:
                return None
            if txt:
                return ('expr', txt)
            return None

        def ensure_obj_expr_obj(obj, vt_override=None):
            key = obj_expr_storage(obj)
            if key is None:
                return None
            if key in self._obj_views:
                return self._obj_views[key]
            synth = 'obj%d' % (len(self._obj_views) + 1)
            if key[0] in ('framearr', 'frame'):
                info = self.frame_fields.get(key[1])
                if info is None:
                    return None
            elif key[0] == 'arr':
                d = decls.get(key[1])
                if d is None or not isinstance(d.type, c_ast.ArrayDecl):
                    return None
            vtname = vt_override or vt_type_for('vt', synth)
            obj_sname = 'LocalView_%s_%s' % (self.a8, synth)
            self.pre_structs.append((obj_sname, [(0, vtname + ' *')], 4))
            if key[0] in ('framearr', 'frame'):
                self.frame_fields[key[1]]['ptype'] = obj_sname + ' *'
            elif key[0] == 'arr':
                d.type.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                    declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType([obj_sname])))
                set_typename_declname(d.type.type, d.name)
            self._obj_views[key] = (obj_sname, synth, obj)
            return self._obj_views[key]

        def obj_ptr_cast(obj_sname, objn):
            tn = c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType([obj_sname]))))
            cast = c_ast.Cast(to_type=tn, expr=objn)
            if not hasattr(self, '_protected_ptr_casts'):
                self._protected_ptr_casts = set()
            self._protected_ptr_casts.add(id(cast))
            return cast

        def ensure_obj_expr(sl):
            return ensure_obj_expr_obj(sl[1])

        def resolve_objexpr_sites(sites):
            out = []
            for item in sites:
                c, sl = item
                if sl[0] == 'objexpr':
                    info = ensure_obj_expr(sl)
                    if info is None:
                        raise RuntimeError('indirect call')
                    out.append((c, ('objexpr', info, sl[2])))
                else:
                    out.append((c, sl))
            return out

        rewrites = {}
        direct_sites = resolve_objexpr_sites(direct_sites)
        pc_assigns = {k: resolve_objexpr_sites(v) for k, v in pc_assigns.items()}
        vtvar_shadow = {}
        shadow_decl_extra = []
        for vname, assigns in vtvar_assign_nodes.items():
            if vname not in vtvar_objexpr:
                continue
            vtname = vt_type_for('vt', vname)
            sname = vname + '__vt'
            k = 2
            while sname in decls or sname in shadow_decl_extra:
                sname = '%s__vt%d' % (vname, k); k += 1
            shadow_decl_extra.append(sname)
            t = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                declname=None, quals=[], align=None,
                type=c_ast.IdentifierType([vtname])))
            set_typename_declname(t, sname)
            sdecl = c_ast.Decl(name=sname, quals=[], align=None, storage=[], funcspec=[],
                               type=t, init=None, bitsize=None)
            decls[sname] = sdecl
            placed = False
            if isinstance(self.fd.body, c_ast.Compound):
                items = self.fd.body.block_items or []
                pos = 0
                while pos < len(items) and isinstance(items[pos], c_ast.Decl):
                    pos += 1
                items.insert(pos, sdecl)
                self.fd.body.block_items = items
                placed = True
            if not placed:
                raise RuntimeError('shadow decl placement')
            for an, objn in assigns:
                if isinstance(objn, str):
                    continue
                info = ensure_obj_expr_obj(objn, vtname)
                if info is None:
                    raise RuntimeError('indirect call: '+type(objn).__name__+' '+str(objn))
                an.lvalue = c_ast.ID(sname)
                an.rvalue = c_ast.StructRef(objn, '->', c_ast.ID('ptr_0'))
            vtvar_shadow[vname] = sname
        vtvar_objexpr_res = {}
        # pcvar calls -> fixed typedef name, signature resolved after pointer typing
        self._dyn_pcvars = set(dyn_pcvars)
        voidp_ast = lambda: c_ast.Typename(name=None, quals=[], align=None,
            type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                type=c_ast.IdentifierType(['void']))))
        voidpp_ast = lambda: c_ast.Typename(name=None, quals=[], align=None,
            type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['void'])))))
        for pname, sites in pcvar_sites.items():
            if pname not in decls:
                # Synthesize missing local decl (e.g. UNRECOVERED_JUMPTABLE)
                pt = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=pname, quals=[], align=None,
                    type=c_ast.IdentifierType(['void'])))
                ndecl = c_ast.Decl(name=pname, quals=[], align=None, storage=[], funcspec=[],
                                   type=pt, init=None, bitsize=None)
                if isinstance(self.fd.body, c_ast.Compound):
                    items = self.fd.body.block_items or []
                    pos = 0
                    while pos < len(items) and isinstance(items[pos], c_ast.Decl):
                        pos += 1
                    items.insert(pos, ndecl)
                    self.fd.body.block_items = items
                    decls[pname] = ndecl
                else:
                    raise RuntimeError('missing fp decl')
            if pname in dyn_pcvars:
                d = decls[pname]
                d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=pname, quals=[], align=None,
                    type=c_ast.IdentifierType(['void'])))
                set_typename_declname(d.type, pname)
                for idx_s, site in enumerate(sites):
                    tname = 'FnPtr_%s_%s_%d' % (self.a8, pname, idx_s)
                    self._vt_pcvar_meta[tname] = {'sites': [site], 'params': None, 'ret': None}
                    tn = c_ast.Typename(name=None, quals=[], align=None,
                        type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType([tname])))
                    rewrites[id(site.name)] = c_ast.Cast(to_type=tn, expr=c_ast.ID(pname))
                for an in dyn_pc_assigns.get(pname, []):
                    rv = an.rvalue
                    # *(code **)(expr)
                    if (isinstance(rv, c_ast.UnaryOp) and rv.op == '*'
                            and isinstance(rv.expr, c_ast.Cast) and is_pointer_type(rv.expr.to_type)
                            and 'code' in base_type_name(rv.expr.to_type.type if isinstance(rv.expr.to_type, c_ast.Typename) else rv.expr.to_type)):
                        inner_e = rv.expr.expr
                        if (isinstance(inner_e, c_ast.BinaryOp) and inner_e.op == '+'
                                and ((isinstance(inner_e.left, c_ast.ID) and inner_e.left.name == pname)
                                     or (isinstance(inner_e.right, c_ast.ID) and inner_e.right.name == pname))):
                            vt_e = inner_e.right if (isinstance(inner_e.left, c_ast.ID) and inner_e.left.name == pname) else inner_e.left
                            rewrites[id(rv)] = c_ast.FuncCall(c_ast.ID('GenPmfLookupPtr'),
                                c_ast.ExprList([c_ast.Cast(to_type=voidp_ast(), expr=vt_e), c_ast.ID(pname)]))
                        elif (isinstance(inner_e, c_ast.BinaryOp) and inner_e.op == '+'
                              and isinstance(inner_e.left, c_ast.UnaryOp) and inner_e.left.op == '*'
                              and isinstance(inner_e.right, c_ast.UnaryOp) and inner_e.right.op == '*'):
                            # *(code **)(*(int *)(obj + delta) + *(int *)(pmf + const_off))
                            rewrites[id(rv)] = c_ast.FuncCall(c_ast.ID('GenPmfLookupPtr'),
                                c_ast.ExprList([c_ast.Cast(to_type=voidp_ast(), expr=inner_e.left),
                                                c_ast.Cast(to_type=voidp_ast(), expr=inner_e.right)]))
                        else:
                            rv.expr.to_type = voidpp_ast()
                    elif (isinstance(rv, c_ast.Cast) and is_func_ptr_type(rv.to_type)):
                        if isinstance(rv.expr, c_ast.Constant) and const_int(rv.expr) == 0:
                            rewrites[id(rv)] = c_ast.Constant('int', '0')
                        else:
                            rv.to_type = voidp_ast()
                continue
            tname = 'FnPtr_%s_%s' % (self.a8, pname)
            self._vt_pcvar_meta[tname] = {'sites': list(sites), 'params': None, 'ret': None}
            d = decls[pname]
            tdecl = c_ast.TypeDecl(declname=pname, quals=[], align=None,
                                   type=c_ast.IdentifierType([tname]))
            d.type = tdecl
        # register slots for pcvar assignments
        for pname, assigns in pc_assigns.items():
            if pname not in pcvar_sites:
                continue
            tname = 'FnPtr_%s_%s' % (self.a8, pname)
            for an, sl in assigns:
                if sl[0] == 'objexpr':
                    obj_sname, synth, objn = sl[1]
                    register_slot(('vt', synth, sl[2]), ('fp', tname))
                    new = c_ast.StructRef(
                        c_ast.StructRef(obj_ptr_cast(obj_sname, objn), '->', c_ast.ID('ptr_0')),
                        '->', c_ast.ID(('ptr_%x' % sl[2])))
                    rewrites[id(an.rvalue)] = new
                    continue
                register_slot(sl, ('fp', tname))
                kind, name, off = sl
                if kind == 'vt' and name in vtvar_shadow:
                    new = c_ast.StructRef(c_ast.ID(vtvar_shadow[name]), '->', c_ast.ID('ptr_%x' % off))
                    rewrites[id(an.rvalue)] = new
                    continue
                if kind == 'vt' and name in vtvar_obj:
                    kind2, name2 = 'obj', vtvar_obj[name]
                else:
                    kind2, name2 = kind, name
                if kind2 == 'obj':
                    new = c_ast.StructRef(
                        c_ast.StructRef(c_ast.ID(name2), '->', c_ast.ID('ptr_0')),
                        '->', c_ast.ID('ptr_%x' % off))
                else:
                    new = c_ast.StructRef(c_ast.ID(name2), '->', c_ast.ID('ptr_%x' % off))
                rewrites[id(an.rvalue)] = new
        # direct vtable calls
        if not hasattr(self, '_vt_var_fields'):
            self._vt_var_fields = {}
        for c, sl in direct_sites:
            if sl[0] == 'objexpr':
                obj_sname, synth, objn = sl[1]
                register_slot(('vt', synth, sl[2]), ('direct', c))
                new = c_ast.StructRef(
                    c_ast.StructRef(obj_ptr_cast(obj_sname, objn), '->', c_ast.ID('ptr_0')),
                    '->', c_ast.ID(('ptr_%x' % sl[2])))
                rewrites[id(c.name)] = new
                continue
            vtname_direct = register_slot(sl, ('direct', c))
            kind, name, off = sl
            if kind == 'vt' and name not in vtvar_shadow:
                self._vt_var_fields.setdefault(name, {})[off] = vtname_direct
            if kind == 'vt' and name in vtvar_shadow:
                new = c_ast.StructRef(c_ast.ID(vtvar_shadow[name]), '->', c_ast.ID('ptr_%x' % off))
                rewrites[id(c.name)] = new
                continue
            if kind == 'vt' and name in vtvar_obj:
                kind2, name2 = 'obj', vtvar_obj[name]
            else:
                kind2, name2 = kind, name
            if kind2 == 'obj':
                new = c_ast.StructRef(
                    c_ast.StructRef(c_ast.ID(name2), '->', c_ast.ID('ptr_0')),
                    '->', c_ast.ID('ptr_%x' % off))
            else:
                new = c_ast.StructRef(c_ast.ID(name2), '->', c_ast.ID('ptr_%x' % off))
            rewrites[id(c.name)] = new
        for name in vt_bases:
            if name in decls and name not in vtvar_obj and name not in vtvar_shadow and name not in self.forced_view_fields:
                vtname = vt_type_for('vt', name)
                d = decls[name]
                t = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                    declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType([vtname])))
                d.type = t
                GHIDRA_BYTE_DECLS.add(id(d))
                set_typename_declname(d.type, name)
        self._vt_stub = True
        # apply rewrites to AST
        def apply(node):
            if id(node) in rewrites:
                return rewrites[id(node)]
            return node
        self.replace_recursive(self.fd.body, apply)
        # vt locals mapped from obj deref become dead once every use reads the object's vtable:
        # drop their load assignments. A local that is still read after the rewrite (a field read
        # of the vtable, a use on another path) keeps its load; dropping it would leave it unset.
        void_t = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                    type=c_ast.IdentifierType(['void'])))
        for name in list(vtvar_obj.keys()):
            loads = vtvar_assign_nodes.get(name, [])
            load_lvalues = set(id(an.lvalue) for an, _ in loads)
            if any(isinstance(n, c_ast.ID) and n.name == name and id(n) not in load_lvalues
                   for n in walk(self.fd.body)):
                continue
            for an, ob in loads:
                p = parent.get(id(an))
                if isinstance(p, c_ast.Compound) and p.block_items:
                    for idx, x in enumerate(p.block_items):
                        if x is an:
                            p.block_items[idx] = c_ast.Cast(to_type=void_t, expr=c_ast.ID(an.lvalue.name))
                            break
        self._vt_rewrites_done = True

    def check_unresolved_derefs(self):
        return None

    def check_no_indirect(self):
        return None

    def analyze_all(self):
        """Check unsupported operations and decide view vars."""
        # We need detect pointer arithmetic / dynamic indexing on candidate pointer vars not handled.
        self.info, self.decls = self.collect_fields()
        self.mark_pointer_fields()
        for vn, fdict in getattr(self, 'forced_view_fields', {}).items():
            if vn not in self.info:
                self.info[vn] = {'fields': {}, 'bad': set(), 'pointer_decl': self.decls.get(vn)}
            rec = self.info[vn]
            if rec.get('pointer_decl') is None:
                rec['pointer_decl'] = self.decls.get(vn)
            for off, ft in fdict.items():
                rec['fields'].setdefault((off, ft), [])
        # Drop simple offset-0 derefs of typed pointers they need no view struct
        plain_deref_ids = set()
        for vn, rec in list(self.info.items()):
            if vn in getattr(self, 'forced_view_fields', {}):
                continue
            d = rec.get('pointer_decl')
            if d is None or not isinstance(d.type, c_ast.PtrDecl):
                continue
            if not rec['fields']:
                continue
            ok = True
            for (off, ft), nodes in rec['fields'].items():
                if off != 0:
                    ok = False; break
                for kind, node, typ, dv, vn2 in nodes:
                    if kind != 'deref' or not isinstance(node.expr, c_ast.ID):
                        ok = False; break
                    pointee = d.type.type
                    if ft == 'void *':
                        if not isinstance(pointee, c_ast.PtrDecl):
                            ok = False
                    else:
                        ptxt = ctype_text(pointee)
                        if ptxt != ft and not (ptxt in ('u32','s32') and ft in ('u32','s32')):
                            ok = False
                    if not ok:
                        break
                if not ok:
                    break
            if ok:
                for (off, ft), nodes in rec['fields'].items():
                    for kind, node, typ, dv, vn2 in nodes:
                        plain_deref_ids.add(id(node))
                del self.info[vn]
        self.plain_deref_ids = plain_deref_ids
        # Any deref that wasn't captured because dynamic -> skip func
        captured = set()
        for rec in self.info.values():
            for key, nodes in rec['fields'].items():
                for kind, node, typ, d, vn in nodes:
                    captured.add(id(node))
        # Walk to find pointer-cast derefs not captured
        outer_parent = self.parent_map if hasattr(self, 'parent_map') else {}
        if not outer_parent:
            outer_parent = {}
            for nn in walk(self.fd):
                for _, ch in nn.children():
                    if isinstance(ch, list):
                        for x in ch:
                            if x is not None: outer_parent[id(x)] = nn
                    elif ch is not None:
                        outer_parent[id(ch)] = nn
        # Uncaptured derefs with constant offsets are handled later by
        # build_nested_views(); remaining raw cast derefs are rejected after it.
        self.pre_deref_nodes = set()
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.UnaryOp) and n.op == '*' and id(n) not in captured:
                if id(n) in getattr(self, 'plain_deref_ids', set()):
                    continue
                par0 = outer_parent.get(id(n))
                if isinstance(par0, c_ast.FuncCall) and par0.name is n:
                    continue
                self.pre_deref_nodes.add(id(n))
        # Check pointer arithmetic on vars with fields or pointer params
        view_candidates = {}
        for vn, rec in self.info.items():
            d = rec['pointer_decl']
            if not rec['fields']:
                continue
            # conflicting types at the same offset become union members
            offs = sorted(rec['fields'].keys())
            # check overlaps
            placed = sorted((off, ft) for off, ft in offs)
            for i in range(len(placed)-1):
                o1, t1 = placed[i]; o2, t2 = placed[i+1]
                sz1 = 4 if '*' in t1 else type_size_str(t1)
                if o1 + sz1 > o2 and o1 != o2:
                    pass  # header places overlapping fields in anonymous packed unions
            view_candidates[vn] = rec
        # Check all uses of pointer vars for arithmetic / passing etc
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.BinaryOp) and n.op in ('+','-'):
                # if operand references candidate var not inside captured field? We already transformed? not yet.
                # any BinaryOp with candidate var as direct child is pointer math
                for side in (n.left, n.right):
                    if isinstance(side, c_ast.ID) and side.name in view_candidates:
                        # might be part of deref expr; find if node inside captured? We only captured UnaryOp * parent, so binary expr is inside; need check
                        pass
        # better: check candidate var ID uses outside recognized patterns
        # We'll mark node identities belonging to captured deref/cast expressions? Simpler:
        # Walk and for each ID(var) in view_candidates, determine if its parent chain is allowed.
        allowed_nodes = set()
        for rec in view_candidates.values():
            for key, nodes in rec['fields'].items():
                for kind, node, typ, d, vn in nodes:
                    if kind == 'index':
                        # base ID is node.name
                        allowed_nodes.add(id(node.name))
                    elif kind == 'deref':
                        # mark inner expr? We'll replace whole UnaryOp; mark descendants? we can allow all inside
                        pass
        # We'll detect dynamic uses by validating each ID occurrence via recursive context
        bad_use = self.check_var_uses(view_candidates)
        if bad_use:
            return bad_use
        self.view_candidates = view_candidates

    def check_var_uses(self, view_candidates):
        # recursively walk expressions; track whether subtree is inside a captured deref pattern
        captured_expr_roots = set()
        for rec in view_candidates.values():
            for key, nodes in rec['fields'].items():
                for kind, node, typ, d, vn in nodes:
                    captured_expr_roots.add(id(node))
        def visit(node, in_captured=False, in_lvalue=False):
            if node is None: return None
            inc = in_captured or (id(node) in captured_expr_roots)
            if isinstance(node, c_ast.ID) and node.name in view_candidates:
                if not inc:
                    # allowed: assignment copy? but for now any non-field use of struct pointer var is okay if not arithmetic?
                    # cannot know control; allow ID as standalone? If used as return/call pointer, pointer type works.
                    # Only disallow arithmetic / cast to scalar / array dynamic.
                    pass
            if isinstance(node, c_ast.BinaryOp) and node.op in ('+','-') and not inc:
                pass
            if isinstance(node, c_ast.Cast) and not inc and not is_pointer_type(node.to_type) and not is_func_ptr_type(node.to_type):
                tt0 = node.to_type.type if isinstance(node.to_type, c_ast.Typename) else node.to_type
                if ctype_text(tt0) == 'void':
                    for _, child in node.children():
                        if isinstance(child, list):
                            for x in child:
                                res = visit(x, inc, in_lvalue)
                                if res: return res
                        elif child is not None:
                            res = visit(child, inc, in_lvalue)
                            if res: return res
                    return None
                # cast to scalar: only a direct pointer expression (not a dereference/field) is a conversion
                def direct_var(x):
                    if isinstance(x, c_ast.ID) and x.name in view_candidates:
                        return x.name
                    if isinstance(x, c_ast.UnaryOp) and x.op == '*':
                        return None
                    if isinstance(x, c_ast.StructRef) or isinstance(x, c_ast.ArrayRef):
                        return None
                    if isinstance(x, c_ast.BinaryOp) and x.op in ('+', '-'):
                        return direct_var(x.left) or direct_var(x.right)
                    return None
                if direct_var(node.expr):
                    return None
            if isinstance(node, c_ast.ArrayRef) and not inc:
                # allow pointer indexing; fix_pointer_subscripts retargets view pointers to u32*
                pass
            # recurse
            for _, child in node.children():
                if isinstance(child, list):
                    for x in child:
                        res = visit(x, inc, in_lvalue)
                        if res: return res
                elif child is not None:
                    res = visit(child, inc, in_lvalue)
                    if res: return res
            return None
        return visit(self.fd.body)

    def build_views(self):
        self.new_structs = list(self.pre_structs)  # (name, fields list of (off, ft), size)
        self.expr_ptrs = set()
        self.expr_types = {}
        self.member_meta = {}
        self._ghidra_member_type = {}
        for vn, rec in self.view_candidates.items():
            fields = {}
            for (off, ft), nodes in rec['fields'].items():
                fields.setdefault(off, set()).add(ft)
            placed = sorted((off, ft) for off, fts in fields.items() for ft in sorted(fts))
            # compute 32-bit layout size
            end = max(off + (4 if '*' in ft else type_size_str(ft)) for off, ft in placed) if placed else 0
            sname = 'LocalView_%s_%s' % (self.a8, vn)
            self.new_structs.append((sname, placed, end))
            self.view_types[vn] = (sname, {off: sorted(fts)[0] for off, fts in fields.items()})
        self.view_elem_size = {}
        for vn, rec in self.view_candidates.items():
            d = rec.get('pointer_decl')
            elem = 1
            if d is not None and isinstance(d.type, c_ast.PtrDecl):
                elem = type_size(d.type.type)
                if elem <= 0:
                    elem = 1
            self.view_elem_size[vn] = elem
        # assign view type to decls
        for vn, (sname, fields) in self.view_types.items():
            d = self.decls.get(vn)
            if d is not None:
                self.set_decl_pointer(d, sname)
        # now replace access nodes
        for vn, rec in self.view_candidates.items():
            sname, fields = self.view_types[vn]
            extern_view = self.extern_type_for(vn)[0] is not None
            for (off, ft), nodes in rec['fields'].items():
                ftypes = [f for (o, f) in rec['fields'] if o == off]
                fname = field_member_name(off, ft, ftypes)
                for kind, node, typ, d, vn in nodes:
                    def do_member(base_expr, fld):
                        if extern_view and isinstance(base_expr, c_ast.ID) and base_expr.name == vn:
                            tn = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType([sname]))))
                            base_expr = c_ast.Cast(to_type=tn, expr=base_expr)
                        member = c_ast.StructRef(base_expr, '->', c_ast.ID(fld))
                        self.expr_types[id(member)] = ft
                        self.member_meta[id(member)] = (vn, off)
                        # Ghidra's own type for the load; later passes retype the member in place
                        self._ghidra_member_type[id(member)] = ft
                        if ft == 'void *':
                            self.expr_ptrs.add(id(member))
                        return member
                    if kind == 'index':
                        base = node.name  # ID
                        member = do_member(base, fname)
                        replace_parent_of(self.fd.body, node, member)
                    elif kind == 'deref':
                        member = do_member(c_ast.ID(vn), fname)
                        replace_parent_of(self.fd.body, node, member)
        # External pointer globals (gen_ptr_*): cast the base at each view access.
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.StructRef) and isinstance(n.name, c_ast.ID):
                base_vn = n.name.name
                if base_vn in self.view_types and self.extern_type_for(base_vn)[0] is not None:
                    sname = self.view_types[base_vn][0]
                    tn = c_ast.Typename(name=None, quals=[], align=None,
                        type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType([sname]))))
                    n.name = c_ast.Cast(to_type=tn, expr=n.name)

    def extern_type_for(self, sym):
        for ex in self.externs:
            m = re.match(r'extern\s+(.+?)\s*' + re.escape(sym) + r'(\[\])?\s*;', ex)
            if m:
                return m.group(1).strip(), bool(m.group(2))
        return None, False

    def adapt_return_types(self):
        ret_t = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
        if ret_t is None:
            return
        rets = [n.expr for n in walk(self.fd.body) if isinstance(n, c_ast.Return) and n.expr is not None]
        if not rets:
            return
        newtext = None
        def ret_ptrish(e):
            if isinstance(e, c_ast.UnaryOp) and e.op == '&': return True
            if isinstance(e, c_ast.ID):
                if e.name in self.view_types or e.name in self.data_ptr_names: return True
                d = self.decls.get(e.name)
                if d is not None and isinstance(d.type, c_ast.PtrDecl): return True
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type): return True
            if isinstance(e, c_ast.StructRef) and id(e) in getattr(self, 'expr_ptrs', set()): return True
            return False
        all_amp = all(isinstance(e, c_ast.UnaryOp) and e.op == '&' and isinstance(e.expr, c_ast.ID) for e in rets)
        if isinstance(ret_t, c_ast.PtrDecl) or all_amp or all(ret_ptrish(e) for e in rets):
            # pick type of first return expression
            for e in rets:
                if isinstance(e, c_ast.ID) and e.name in self.view_types:
                    sname = self.view_types[e.name][0]
                    newtext = sname + ' *'
                    break
                if isinstance(e, c_ast.ID):
                    ty, arr = self.extern_type_for(e.name)
                    if ty:
                        if arr:
                            newtext = ty if ty.endswith('*') else (ty + ' *')
                        elif '*' in ty:
                            newtext = ty
                        else:
                            newtext = ty + ' *'
                        break
                    d = self.decls.get(e.name)
                    if d is not None and isinstance(d.type, c_ast.PtrDecl):
                        newtext = ctype_text(d.type)
                        break
                if isinstance(e, c_ast.UnaryOp) and e.op == '&' and isinstance(e.expr, c_ast.ID):
                    sym = e.expr.name
                    ty, arr = self.extern_type_for(sym)
                    if ty:
                        newtext = type_text_to_ptr(ty, arr)
                        break
            if newtext:
                try:
                    t = ctype_node(newtext)
                    set_typename_declname(t, self.fd.decl.name)
                    self.fd.decl.type.type = t
                    self.ret_text = newtext
                except Exception:
                    pass

    def call_usage(self, node, parent):
        par = parent.get(id(node))
        if par is None:
            return 'ignored'
        ret_t = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
        if isinstance(par, c_ast.Cast):
            t = par.to_type.type if isinstance(par.to_type, c_ast.Typename) else par.to_type
            if is_pointer_type(t): return 'pointer'
            if ctype_text(t).startswith('float'): return 'float'
            return 'scalar'
        if isinstance(par, c_ast.Assignment) and par.rvalue is node:
            l = par.lvalue
            if isinstance(l, c_ast.ID):
                if l.name in self.view_types: return 'pointer'
                d = self.decls.get(l.name)
                if d is not None:
                    txt = ctype_text(d.type)
                    if '*' in txt: return 'pointer'
                    if txt.startswith('float'): return 'float'
                return 'scalar'
            if isinstance(l, c_ast.UnaryOp) and l.op == '*':
                # field pointer? if field type void* then pointer; otherwise scalar
                return 'used'
            return 'used'
        if isinstance(par, c_ast.Return):
            if ret_t is not None:
                txt = ctype_text(ret_t)
                if '*' in txt: return 'pointer'
                if txt.startswith('float'): return 'float'
            return 'scalar'
        if isinstance(par, c_ast.UnaryOp) and par.op == '*':
            return 'pointer'
        if isinstance(par, c_ast.Decl) and par.init is node:
            txt = ctype_text(par.type)
            if '*' in txt: return 'pointer'
            if txt.startswith('float'): return 'float'
            return 'scalar'
        if isinstance(par, c_ast.BinaryOp):
            hl = arg_hint_type(par.left, self.decls, getattr(self, 'data_ptr_names', set()))
            hr = arg_hint_type(par.right, self.decls, getattr(self, 'data_ptr_names', set()))
            if par.op in ('==','!=') and (hl == 'void *' or hr == 'void *') and node in (par.left, par.right):
                # comparison with pointer; return pointer if other side pointer
                return 'used'
            if hl == 'float' or hr == 'float':
                return 'float'
            return 'scalar'
        if isinstance(par, c_ast.Compound) or isinstance(par, c_ast.For) or isinstance(par, c_ast.If) or isinstance(par, c_ast.While) or isinstance(par, c_ast.DoWhile):
            return 'ignored'
        return 'used'

    def hint_expr(self, e):
        if e is None: return 'u32'
        if isinstance(e, c_ast.StructRef):
            ft = self.frame_type(e)
            if ft is not None:
                return ft
            return 'u32'
        if isinstance(e, c_ast.ArrayRef):
            if isinstance(e.name, c_ast.StructRef):
                if (isinstance(e.name.name, c_ast.ID) and
                        e.name.name.name == getattr(self, 'frame_var', None) and
                        isinstance(e.name.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(e.name.field.name)
                    if info is not None:
                        pt = info['ptype']
                        if '*' in pt:
                            return 'void *'
                        if pt.startswith('float'):
                            return 'float'
                        return 'u32'
            if isinstance(e.name, c_ast.ID):
                d = self.decls.get(e.name.name)
                if d is not None and isinstance(d.type, c_ast.ArrayDecl):
                    et = ctype_text(d.type.type)
                    if '*' in et:
                        return 'void *'
                    if et.startswith('float'):
                        return 'float'
                    return 'u32'
            return 'u32'
        if isinstance(e, c_ast.UnaryOp) and e.op == '&':
            return 'void *'
        if isinstance(e, c_ast.ID):
            n = e.name
            if n in self.data_ptr_names: return 'void *'
            d = self.decls.get(n)
            if d is not None:
                if isinstance(d.type, c_ast.ArrayDecl): return 'void *'
                txt = ctype_text(d.type)
                if '*' in txt: return 'void *'
                if txt.startswith('float') or txt.startswith('double'): return 'float'
            ty, arr = self.extern_type_for(n)
            if ty:
                if arr or '*' in ty: return 'void *'
                if ty.startswith('float') or ty.startswith('double'): return 'float'
            return 'u32'
        if isinstance(e, c_ast.Cast):
            t = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            txt = ctype_text(t)
            if '*' in txt or is_func_ptr_type(e.to_type): return 'void *'
            if txt.startswith('float') or txt.startswith('double'): return 'float'
            return 'u32'
        if isinstance(e, c_ast.Constant):
            return 'float' if e.type == 'float' else 'u32'
        if isinstance(e, c_ast.BinaryOp):
            if e.op in ('==', '!=', '<', '<=', '>', '>=', '&&', '||'):
                return 'u32'
            hl = self.hint_expr(e.left); hr = self.hint_expr(e.right)
            if hl == 'void *' or hr == 'void *': return 'void *'
            if hl == 'float' or hr == 'float': return 'float'
            return 'u32'
        if isinstance(e, c_ast.FuncCall):
            if isinstance(e.name, c_ast.ID):
                sym = e.name.name
                if sym in ('GenSqrtF', 'GenAbsF', 'GenNegF', 'GenAddF', 'GenSubF', 'GenMulF', 'GenDivF', 'gt_fpu_cvt_s_w'):
                    return 'float'
                if sym in ('gt_fpu_bits', 'gt_fpu_trunc_w', 'gt_fpu_round_w', 'gt_fpu_ceil_w', 'gt_fpu_floor_w', 'gt_fpu_cvt_w'):
                    return 'u32'
                for ex in self.externs:
                    mm = re.match(r'extern\s+(.+?)\s+' + re.escape(sym) + r'\s*\(', ex)
                    if mm:
                        rt = mm.group(1).strip()
                        if '*' in rt: return 'void *'
                        if rt.startswith('float') or rt.startswith('double'): return 'float'
                        return 'u32'
                m = re.search(r'_([0-9a-fA-F]{8})$', sym)
                if m:
                    try:
                        ret, _ = get_callee_sig(int(m.group(1),16))
                        if '*' in ret: return 'void *'
                        if ret.startswith('float') or ret.startswith('double'): return 'float'
                    except Exception: pass
            return 'u32'
        if isinstance(e, c_ast.UnaryOp):
            if e.op == '&':
                return 'void *'
            if e.op == '*':
                inner = e.expr
                while isinstance(inner, c_ast.Cast) and is_pointer_type(inner.to_type):
                    t = inner.to_type
                    base = ptr_pointee(t)
                    if base is None:
                        inner = inner.expr
                        continue
                    txt = ctype_text(base)
                    if isinstance(base, c_ast.PtrDecl):
                        return 'void *'
                    if txt.startswith('float') or txt.startswith('double'):
                        return 'float'
                    return 'u32'
                if isinstance(inner, c_ast.ID):
                    d = self.decls.get(inner.name)
                    if d is not None and isinstance(d.type, c_ast.PtrDecl):
                        base = ptr_pointee(d.type)
                        if base is not None:
                            if isinstance(base, c_ast.PtrDecl):
                                return 'void *'
                            txt = ctype_text(base)
                            if txt.startswith('float') or txt.startswith('double'):
                                return 'float'
                            return 'u32'
                return 'u32'
            return 'u32'
        return 'u32'

    def _decl_nodes(self):
        out = {}
        for n in walk(self.fd):
            if isinstance(n, c_ast.Decl) and n.name and not isinstance(n, c_ast.Typename):
                out.setdefault(n.name, []).append(n)
        return out

    def _set_scalar_float(self, name):
        for d in self._decl_nodes().get(name, []):
            if isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl, c_ast.FuncDecl)):
                continue
            if ctype_text(d.type).startswith('float'):
                continue
            d.type = c_ast.TypeDecl(declname=d.name, quals=[], align=None,
                                    type=c_ast.IdentifierType(['float']))

    def _set_pointer_pointee_float(self, name):
        scalar = ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'int', 'char')
        for d in self._decl_nodes().get(name, []):
            if not isinstance(d.type, c_ast.PtrDecl):
                continue
            inner = d.type.type
            if isinstance(inner, (c_ast.PtrDecl, c_ast.FuncDecl)):
                continue
            if isinstance(inner, c_ast.TypeDecl):
                txt = ctype_text(inner)
                if txt.startswith('float') or txt not in scalar:
                    continue
                d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['float'])))
                set_typename_declname(d.type, d.name)

    def _promote_global_float(self, sym):
        if not sym or sym.startswith('gen_fdata_'):
            return False
        m = re.search(r'_([0-9a-fA-F]{8})$', sym)
        if not m:
            return
        new = 'gen_fdata_%s' % m.group(1)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.ID) and n.name == sym:
                n.name = new
        self.externs = [ex for ex in self.externs if not re.search(r'\b%s\b' % re.escape(sym), ex)]
        decl = 'extern float %s;' % new
        if decl not in self.externs:
            self.externs.append(decl)
        return True

    def _floatify_expr(self, e):
        if e is None:
            return
        if isinstance(e, c_ast.Cast):
            t = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            if ctype_text(t).startswith('float'):
                self._floatify_expr(e.expr)
            return
        if isinstance(e, c_ast.StructRef):
            if id(e) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(e)]
                old = self.view_types.get(vn, (None, {}))[1].get(off, '')
                if '*' not in old:
                    self._set_view_field_type(vn, off, 'float')
                return
            if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None)
                    and isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(e.field.name)
                if info is not None and '*' not in info.get('ptype', ''):
                    info['ptype'] = 'float'
                return
            return
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            inner = e.expr
            while isinstance(inner, c_ast.Cast) and is_pointer_type(inner.to_type):
                inner = inner.expr
            if isinstance(inner, c_ast.ID):
                self._set_pointer_pointee_float(inner.name)
            elif isinstance(inner, c_ast.StructRef) and id(inner) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(inner)]
                old = self.view_types.get(vn, (None, {}))[1].get(off, '')
                if old == 'u32 *' or old == 's32 *':
                    self._set_view_field_type(vn, off, 'float *')
            return
        if isinstance(e, c_ast.ID):
            n = e.name
            if n.startswith(('gen_data_', 'gen_u32_', 'gen_s32_', 'gen_u16_', 'gen_s16_', 'gen_u8_', 'gen_s8_')):
                self._promote_global_float(n)
            else:
                self._set_scalar_float(n)
            return
        if isinstance(e, c_ast.ArrayRef):
            return
        if isinstance(e, c_ast.UnaryOp) and e.op in ('+', '-'):
            self._floatify_expr(e.expr)

    def propagate_float_types(self):
        """Propagate float stores/args/returns into views, pointer targets and globals."""
        parent = self.build_parent_map()
        # Casts to float around a memory access mean the stored word is a float.
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Cast) and ctype_text(
                    n.to_type.type if isinstance(n.to_type, c_ast.Typename) else n.to_type).startswith('float'):
                inner = n.expr
                if isinstance(inner, (c_ast.StructRef, c_ast.UnaryOp, c_ast.ArrayRef)):
                    self._floatify_expr(inner)
                elif isinstance(inner, c_ast.ID) and inner.name.startswith((
                        'gen_data_', 'gen_u32_', 'gen_s32_', 'gen_u16_', 'gen_s16_', 'gen_u8_', 'gen_s8_')):
                    self._promote_global_float(inner.name)
        # Binary float arithmetic/comparisons with EBOOT scalar data symbols.
        for _ in range(4):
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.BinaryOp):
                    continue
                for a, b in ((n.left, n.right), (n.right, n.left)):
                    if self.hint_expr(a) == 'float':
                        for x in walk(b):
                            if isinstance(x, c_ast.ID) and x.name.startswith((
                                    'gen_data_', 'gen_u32_', 'gen_s32_', 'gen_u16_',
                                    'gen_s16_', 'gen_u8_', 'gen_s8_')):
                                if self._promote_global_float(x.name):
                                    changed = True
            if not changed:
                break
        self.decls = self.collect_decls()
        # Assignments of float values to memory or scalar locals.
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.Assignment):
                continue
            l, r = n.lvalue, n.rvalue
            quirk_inner = None
            if isinstance(r, c_ast.Cast):
                tt = ctype_text(r.to_type.type if isinstance(r.to_type, c_ast.Typename) else r.to_type)
                if not tt.startswith('float') and isinstance(r.expr, c_ast.Cast):
                    it = ctype_text(r.expr.to_type.type if isinstance(r.expr.to_type, c_ast.Typename) else r.expr.to_type)
                    if it.startswith('float'):
                        quirk_inner = r.expr
            rfloat = quirk_inner is not None or self.hint_expr(r) == 'float'
            if not rfloat:
                continue
            mem_l = isinstance(l, (c_ast.StructRef, c_ast.UnaryOp))
            if quirk_inner is not None:
                if mem_l:
                    self._floatify_expr(l)
                    n.rvalue = quirk_inner
                continue
            if mem_l:
                self._floatify_expr(l)
            elif isinstance(l, c_ast.ID):
                self._floatify_expr(l)
        self.decls = self.collect_decls()

    def promote_hidden_u64_returns(self):
        """Promote softfloat wrappers whose decomp return is truncated to u64."""
        if not _function_hidden_u64(self.addr):
            return
        self.decls = self.collect_decls()
        ft = self.fd.decl.type
        if not isinstance(ft, c_ast.FuncDecl):
            return
        rt = ft.type
        if '*' in ctype_text(rt) or ctype_text(rt).startswith('float'):
            return
        declname = getattr(rt, 'declname', None)
        ft.type = c_ast.TypeDecl(declname=declname, quals=[], align=None,
                                 type=c_ast.IdentifierType(['s64']))
        # locals assigned from 64-bit helper calls and returned directly
        u64syms = set()
        for ex in self.externs:
            m = re.match(r'^extern\s+(s64|u64|longlong|ulonglong)\s+(\w+)\s*\(', ex)
            if m:
                u64syms.add(m.group(2))
        assigned64 = set()
        for n in walk(self.fd.body):
            if (isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID)
                    and isinstance(n.rvalue, c_ast.FuncCall)
                    and isinstance(n.rvalue.name, c_ast.ID)
                    and n.rvalue.name.name in u64syms):
                assigned64.add(n.lvalue.name)
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.Return) or n.expr is None:
                continue
            e = n.expr
            if isinstance(e, c_ast.ID):
                if e.name in assigned64:
                    for d in self._decl_nodes().get(e.name, []):
                        if isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                            continue
                        if ctype_text(d.type).startswith(('u64', 's64')):
                            continue
                        dn = getattr(d.type, 'declname', d.name)
                        d.type = c_ast.TypeDecl(declname=dn, quals=[], align=None,
                                                type=c_ast.IdentifierType(['s64']))
                elif e.name.startswith(('gen_data_', 'gen_u32_', 'gen_s32_')):
                    m = re.search(r'_([0-9a-fA-F]{8})$', e.name)
                    if m:
                        addr = int(m.group(1), 16)
                        prefix = e.name[:m.start()] + '_%08x' % (addr + 4)
                        if not any(re.search(r'\b%s\b' % re.escape(prefix), ex) for ex in self.externs):
                            self._sym_decl(prefix, 'extern u32 %s;' % prefix)
                        hi = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                            type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                type=c_ast.IdentifierType(['u64']))),
                            expr=c_ast.ID(prefix))
                        lo = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                            type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                type=c_ast.IdentifierType(['u32']))),
                            expr=c_ast.ID(e.name))
                        sh = c_ast.BinaryOp('<<', hi, c_ast.Constant('int', '32'))
                        n.expr = c_ast.BinaryOp('|', sh, lo)
        self.decls = self.collect_decls()

    def tail_u64_calls(self):
        """Turn `call_64bit(); return;` tails into `return call_64bit();`."""
        u64syms = set()
        for ex in self.externs:
            m = re.match(r'^extern\s+(s64|u64|longlong|ulonglong)\s+(\w+)\s*\(', ex)
            if m:
                u64syms.add(m.group(2))
        if not u64syms:
            return
        found = False
        ret_text = 's64'
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.Compound) or not n.block_items:
                continue
            items = n.block_items
            i = 0
            while i + 1 < len(items):
                a, b = items[i], items[i + 1]
                call = None
                label_node = None
                if isinstance(a, c_ast.FuncCall):
                    call = a
                elif hasattr(a, 'expr') and isinstance(a.expr, c_ast.FuncCall):
                    call = a.expr
                elif hasattr(a, 'stmt') and isinstance(a.stmt, c_ast.FuncCall):
                    call = a.stmt
                    label_node = a
                if (call is not None and isinstance(call.name, c_ast.ID)
                        and call.name.name in u64syms
                        and isinstance(b, c_ast.Return) and b.expr is None):
                    if label_node is not None:
                        label_node.stmt = c_ast.Return(expr=call)
                        del items[i + 1]
                    else:
                        items[i] = c_ast.Return(expr=call)
                        del items[i + 1]
                    found = True
                    for ex in self.externs:
                        mm = re.match(r'^extern\s+(s64|u64)\s+' + re.escape(call.name.name) + r'\s*\(', ex)
                        if mm:
                            ret_text = mm.group(1)
                            break
                    continue
                i += 1
        if not found:
            return
        ft = self.fd.decl.type
        if isinstance(ft, c_ast.FuncDecl):
            rt = ft.type
            rtxt = ctype_text(rt)
            if '*' not in rtxt and not rtxt.startswith('float'):
                declname = getattr(rt, 'declname', None)
                ft.type = c_ast.TypeDecl(declname=declname, quals=[], align=None,
                                         type=c_ast.IdentifierType([ret_text]))
                self.ret_text = ret_text

    def apply_argmask(self, mask):
        """Promote parameters to float when argmask proves all args arrive in $f12..$f19."""
        if mask is None or mask == 0xFFFF:
            return
        int_bits = mask & 0xFF
        flt_bits = (mask >> 8) & 0xFF
        if int_bits != 0 or flt_bits == 0:
            return
        ft = self.fd.decl.type
        if not isinstance(ft, c_ast.FuncDecl) or not ft.args or not ft.args.params:
            return
        params = [p for p in ft.args.params if isinstance(p, c_ast.Decl) and p.name]
        n = len(params)
        if n == 0 or flt_bits != ((1 << n) - 1):
            return
        for p in params:
            pt = ctype_text(p.type)
            if '*' in pt or '64' in pt or 'double' in pt:
                return
        promoted = set()
        for p in params:
            if not ctype_text(p.type).startswith('float'):
                p.type = c_ast.TypeDecl(declname=p.name, quals=[], align=None,
                                        type=c_ast.IdentifierType(['float']))
                promoted.add(p.name)
        if not promoted:
            return
        for n_ast in walk(self.fd.body):
            if isinstance(n_ast, c_ast.Assignment) and n_ast.op == '=':
                if isinstance(n_ast.rvalue, c_ast.ID) and n_ast.rvalue.name in promoted:
                    self._floatify_expr(n_ast.lvalue)

    def apply_retmask(self, mask, force_float=False):
        if not force_float:
            return
        has_val_return = any(isinstance(n, c_ast.Return) and n.expr is not None
                             for n in walk(self.fd.body))
        if not has_val_return:
            return
        ft = self.fd.decl.type
        if isinstance(ft, c_ast.FuncDecl):
            rt = ft.type
            if not ctype_text(rt).startswith('float'):
                declname = getattr(rt, 'declname', None)
                ft.type = c_ast.TypeDecl(declname=declname, quals=[], align=None,
                                         type=c_ast.IdentifierType(['float']))
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.Return) or n.expr is None:
                continue
            e = n.expr
            if isinstance(e, c_ast.Cast):
                tt = ctype_text(e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type)
                if not tt.startswith('float'):
                    self._floatify_expr(e.expr)
                    n.expr = e.expr
                    continue
            if isinstance(e, (c_ast.StructRef, c_ast.UnaryOp, c_ast.ArrayRef, c_ast.ID)):
                self._floatify_expr(e)
            elif isinstance(e, c_ast.Constant):
                c = const_int(e)
                if c not in (0, None):
                    n.expr = c_ast.FuncCall(c_ast.ID('GenBitsF32'), c_ast.ExprList([e]))

    def _pointerify_expr(self, e, ptype='void *'):
        if e is None:
            return
        if isinstance(e, c_ast.Cast):
            return
        if isinstance(e, c_ast.StructRef):
            if id(e) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(e)]
                old = self.view_types.get(vn, (None, {}))[1].get(off, '')
                if (old and (old.startswith(('GenObj', 'LocalView', 'Arg', 'Vtable')) or old.startswith('GenVt'))
                        and not ptype.startswith(('GenObj', 'LocalView', 'Arg', 'Vtable', 'GenVt'))):
                    return
                if old and ptype == 'GenCode':
                    self._set_view_field_type(vn, off, ptype)
                elif old and '*' in ptype and ptype.replace(' ', '') != 'void*' and (old != ptype or '*' not in old):
                    self._set_view_field_type(vn, off, ptype)
            return

    def _pointerify_load(self, e):
        """A scalar-cast memory load used as a pointer reads a pointer word."""
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            c = e.expr
            if isinstance(c, c_ast.Cast) and is_pointer_type(c.to_type):
                pointee = ptr_pointee(c.to_type)
                if pointee is not None and not is_pointer_type(pointee) and not is_func_ptr_type(pointee):
                    c.to_type = c_ast.Typename(name=None, quals=[], align=None,
                        type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                            type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                type=c_ast.IdentifierType(['void'])))))
                    return True
        return False

    def _ptr_struct_name(self, t):
        if t is None:
            return None
        while isinstance(t, c_ast.Typename):
            t = t.type
        if isinstance(t, c_ast.PtrDecl):
            t = t.type
        while isinstance(t, c_ast.Typename):
            t = t.type
        if isinstance(t, c_ast.Struct) and getattr(t, 'name', None):
            return t.name
        if isinstance(t, c_ast.TypeDecl):
            t = t.type
        if isinstance(t, c_ast.TypeDecl):
            t = t.type
        if isinstance(t, c_ast.IdentifierType):
            names = t.names
            if len(names) == 2 and names[0] in ('struct', 'union'):
                return names[1]
            if len(names) == 1 and names[0].startswith(('Gen', 'LocalView', 'NestedView', 'Arg', 'Vtable', 'Frame_', 'Vcall_', 'FnPtr_')):
                return names[0]
        if isinstance(t, c_ast.Struct) and getattr(t, 'name', None):
            return t.name
        return None

    def _decl_type_text(self, name):
        d = self.decls.get(name)
        if d is None:
            return None
        return ctype_text(d.type)

    def _field_type_text(self, e):
        """Declared C type text for a StructRef field, following frames and nested views."""
        if not isinstance(e, c_ast.StructRef) or not isinstance(e.field, c_ast.ID):
            return None
        if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None)
                and hasattr(self, 'frame_fields')):
            info = self.frame_fields.get(e.field.name)
            if info is not None:
                if info.get('arr'):
                    base = info['ptype']
                    return base if '*' in base else base + ' *'
                return info['ptype']
        if id(e) in getattr(self, 'member_meta', {}):
            vn, off = self.member_meta[id(e)]
            for sn, placed, _end in getattr(self, 'new_structs', []):
                if 'LocalView_%s_%s' % (self.a8, vn) == sn or sn == self.view_types.get(vn, (None,))[0]:
                    ts = [t for o, t in placed if o == off]
                    if ts:
                        ptrs = [t for t in ts if '*' in t]
                        et = self.expr_types.get(id(e))
                        if et in ts:
                            return et
                        return (ptrs or ts)[0]
            info = self.view_types.get(vn)
            if info and off in info[1]:
                return info[1][off]
        off = parse_field_member(e.field.name)
        if off is not None:
            sn = self._struct_of_expr(e.name)
            if sn:
                for sn2, placed, _end in getattr(self, 'new_structs', []):
                    if sn2 == sn:
                        ts = [t for o, t in placed if o == off]
                        if ts:
                            ptrs = [t for t in ts if '*' in t]
                            et = self.expr_types.get(id(e))
                            if et in ts:
                                return et
                            return (ptrs or ts)[0]
        ft = self.expr_types.get(id(e))
        if ft:
            if id(e) in getattr(self, 'expr_ptrs', set()) and '*' not in ft:
                return 'void *'
            return ft
        return None

    def _type_text_of(self, e):
        """Best-effort C type text for an arbitrary expression value."""
        if e is None:
            return None
        if isinstance(e, c_ast.StructRef):
            return self._field_type_text(e)
        if isinstance(e, c_ast.Cast):
            return ctype_text(e.to_type)
        if isinstance(e, c_ast.ID):
            d = self.decls.get(e.name)
            if d is not None:
                return ctype_text(d.type)
            ty, arr = self.extern_type_for(e.name)
            if ty:
                if arr:
                    return type_text_to_ptr(ty, True)
                return ty
            return None
        if isinstance(e, c_ast.ArrayRef):
            if (isinstance(e.name, c_ast.StructRef)
                    and isinstance(e.name.name, c_ast.ID)
                    and e.name.name.name == getattr(self, 'frame_var', None)
                    and isinstance(e.name.field, c_ast.ID)
                    and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(e.name.field.name)
                if info is not None:
                    return info['ptype']
            base = self._type_text_of(e.name)
            if base:
                return self._strip_one_ptr(base)
            return None
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            base = self._type_text_of(e.expr)
            if base:
                return self._strip_one_ptr(base)
            return None
        if isinstance(e, c_ast.BinaryOp):
            if e.op in ('+', '-'):
                lt = self._type_text_of(e.left)
                rt = self._type_text_of(e.right)
                if lt and '*' in lt:
                    return lt
                if rt and '*' in rt and e.op == '+':
                    return rt
            return None
        if isinstance(e, c_ast.FuncCall) and isinstance(e.name, c_ast.ID):
            for ex in self.externs:
                mm = re.match(r'extern\s+(.+?)\s+' + re.escape(e.name.name) + r'\s*\(', ex)
                if mm:
                    return mm.group(1).strip()
            m = re.search(r'_([0-9a-fA-F]{8})$', e.name.name)
            if m:
                try:
                    ret, _ = get_callee_sig(int(m.group(1), 16))
                    return ret
                except Exception:
                    pass
        return None

    def _strip_one_ptr(self, t):
        t = t.strip()
        if t.endswith('*'):
            return t[:-1].strip()
        return t

    def _struct_of_expr(self, e):
        # explicit cast to a scalar pointer means byte/word access, not field 0
        if isinstance(e, c_ast.Cast):
            tt = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            txt = ctype_text(tt)
            if '*' in txt and 'GenObj' not in txt and 'void' not in txt:
                return None
        ft = self._type_text_of(e)
        if ft and '*' in ft:
            return self._ptr_struct_name(ctype_node(ft))
        return None

    def promote_pointer_usage(self):
        """Fields/vars used as pointer values must be typed as pointers."""
        self.decls = self.collect_decls()
        for _ in range(4):
            changed = False
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.Assignment):
                    l, r = n.lvalue, n.rvalue
                    if self.expr_ptr(l) and isinstance(r, c_ast.BinaryOp) and r.op in ('+', '-'):
                        lt = self._decl_type_text(l.name) if isinstance(l, c_ast.ID) else self.expr_types.get(id(l))
                        if lt and '*' in lt:
                            for side in (r.left, r.right):
                                if isinstance(side, c_ast.StructRef) and not self.expr_ptr(side):
                                    self._pointerify_expr(side, lt)
                                    changed = True
                    if self.expr_ptr(l) and isinstance(r, c_ast.ID) and r.name.startswith('gen_func_'):
                        if isinstance(l, c_ast.StructRef):
                            self._pointerify_expr(l, 'GenCode')
                        changed = True
                    if self.expr_ptr(l) and not self.expr_ptr(r) and isinstance(r, c_ast.StructRef):
                        lt = None
                        if isinstance(l, c_ast.ID):
                            lt = self._decl_type_text(l.name)
                        elif isinstance(l, c_ast.StructRef):
                            lt = self.expr_types.get(id(l))
                        if lt and '*' in lt and lt.replace(' ', '') != 'void*':
                            self._pointerify_expr(r, lt)
                        elif lt and '*' in lt:
                            self._pointerify_expr(r, 'u8 *')
                        else:
                            self._pointerify_expr(r, 'u8 *')
                        changed = True
                    elif isinstance(l, c_ast.StructRef) and self.expr_ptr(r) and not self.expr_ptr(l):
                        lt = self.expr_types.get(id(r))
                        if not (lt and '*' in lt):
                            if isinstance(r, c_ast.ID):
                                lt = self._decl_type_text(r.name)
                        self._pointerify_expr(l, lt if lt and '*' in lt else 'u8 *')
                        changed = True
                elif isinstance(n, c_ast.BinaryOp) and n.op in ('+', '-', '==', '!='):
                    for side in (n.left, n.right):
                        if isinstance(side, c_ast.StructRef) and not self.expr_ptr(side):
                            other = n.right if side is n.left else n.left
                            if self.expr_ptr(other) or isinstance(other, c_ast.Constant):
                                self._pointerify_expr(side, 'void *')
                                changed = True
            if not changed:
                break
        self.decls = self.collect_decls()

    def sync_struct_fields(self):
        """Repair source/header field mismatches from late pointer/view changes."""
        self.decls = self.collect_decls()
        for _ in range(3):
            pchanged = False
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.Assignment):
                    if self.expr_ptr(n.lvalue) and not self.expr_ptr(n.rvalue):
                        if self._pointerify_load(n.rvalue):
                            pchanged = True
                elif isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type):
                    if not self.expr_ptr(n.expr) and not isinstance(n.expr, c_ast.Constant):
                        if self._pointerify_load(n.expr):
                            pchanged = True
                elif isinstance(n, c_ast.BinaryOp) and n.op in ('==', '!='):
                    pl, pr = self.expr_ptr(n.left), self.expr_ptr(n.right)
                    if pl != pr:
                        other = n.right if pl else n.left
                        if self._pointerify_load(other):
                            pchanged = True
            if not pchanged:
                break
        parent = self.build_parent_map()
        # A dereference of a struct-typed pointer is the word field at offset 0
        # (Ghidra kept `*param` for an int* whose pointed memory is the view).
        tb0 = {}
        for sn, placed, _end in self.new_structs:
            tb0[sn] = placed
        for _ in range(3):
            repl = []
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.UnaryOp) and n.op == '*':
                    sn = self._struct_of_expr(n.expr)
                    if sn and sn.startswith(('GenObj', 'LocalView', 'Arg', 'Vtable')):
                        if tb0.get(sn):
                            fts = sorted({t for o, t in tb0[sn] if o == 0})
                            if fts:
                                fm = field_member_name(0, fts[0], fts)
                                new = c_ast.StructRef(n.expr, '->', c_ast.ID(fm))
                                self.expr_types[id(new)] = fts[0]
                                if '*' in fts[0]:
                                    self.expr_ptrs.add(id(new))
                                repl.append((n, new))
                        elif sn.startswith('Vtable'):
                            u32p_v = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['u32']))))
                            repl.append((n, c_ast.UnaryOp('*', c_ast.Cast(to_type=u32p_v, expr=n.expr))))
            if not repl:
                break
            for old, new in repl:
                self.replace_recursive(self.fd.body, lambda x, o=old, nn=new: nn if x is o else x)
            self.decls = self.collect_decls()
        parent = self.build_parent_map()
        def types_by():
            out = {}
            for sn, placed, _end in self.new_structs:
                d = out.setdefault(sn, {})
                for o, t in placed:
                    d.setdefault(o, set()).add(t)
            return out
        def add_field(sn, off, ft):
            for i, (sn2, placed, end) in enumerate(self.new_structs):
                if sn2 != sn:
                    continue
                fts = sorted({t for o, t in placed if o == off})
                if ft not in fts:
                    fts.append(ft); fts = sorted(set(fts))
                newp = [(o, t) for o, t in placed if o != off] + [(off, t) for t in fts]
                newp.sort(key=lambda x: (x[0], x[1]))
                newend = max((o + (4 if '*' in t else type_size_str(t)) for o, t in newp), default=end)
                self.new_structs[i] = (sn, newp, newend)
                return
        def expr_is_pointer_ctx(node):
            cur = node
            for _ in range(8):
                par = parent.get(id(cur))
                if par is None:
                    return False
                if isinstance(par, c_ast.Cast):
                    if is_pointer_type(par.to_type) or is_func_ptr_type(par.to_type):
                        return True
                    if cur is par.expr:
                        return False
                elif isinstance(par, c_ast.UnaryOp) and par.op == '&':
                    return False
                elif isinstance(par, c_ast.BinaryOp):
                    if par.op in ('+', '-'):
                        other = par.right if cur is par.left else par.left
                        if cur is par.right:
                            if isinstance(other, c_ast.Constant):
                                cur = par
                                continue
                            if (par.op == '+' and isinstance(other, c_ast.BinaryOp)
                                    and other.op in ('*', '<<', '>>', '&', '%')):
                                cur = par
                                continue
                            return False
                        if isinstance(other, c_ast.Constant) or (isinstance(other, c_ast.ID) and const_int(other) is not None):
                            cur = par
                            continue
                        if self.expr_ptr(other):
                            return True
                        # additive variable offset on a base field: keep looking for a pointer context
                        cur = par
                        continue
                    if par.op in ('==', '!=', '<', '<=', '>', '>='):
                        other = par.right if cur is par.left else par.left
                        if isinstance(other, c_ast.Constant) and const_int(other) == 0 and cur is par.left:
                            cur = par
                            continue
                        if self.expr_ptr(other):
                            return True
                        return False
                    return False
                elif isinstance(par, c_ast.Assignment):
                    if par.rvalue is cur:
                        lt = None
                        if isinstance(par.lvalue, c_ast.ID):
                            lt = self._decl_type_text(par.lvalue.name)
                        elif isinstance(par.lvalue, c_ast.StructRef):
                            lt = self._field_type_text(par.lvalue)
                        return bool(lt and '*' in lt)
                    return False
                elif isinstance(par, c_ast.ExprList):
                    par2 = parent.get(id(par))
                    if isinstance(par2, c_ast.FuncCall) and par2.args is par:
                        params = None
                        if isinstance(par2.name, c_ast.ID):
                            m = re.search(r'_([0-9a-fA-F]{8})$', par2.name.name)
                            if m:
                                try:
                                    _, params = get_callee_sig(int(m.group(1), 16))
                                except Exception:
                                    params = None
                        elif isinstance(par2.name, c_ast.StructRef) and isinstance(par2.name.field, c_ast.ID):
                            vsn = self._struct_of_expr(par2.name.name)
                            if (not vsn or not vsn.startswith('Vtable_')) and isinstance(par2.name.name, c_ast.StructRef):
                                osn = self._struct_of_expr(par2.name.name.name)
                                if osn and osn in tb:
                                    for ft0 in tb[osn].get(0, ()):
                                        if ft0.startswith('Vtable_'):
                                            vsn = ft0.replace('*', '').strip()
                                            break
                            if vsn and vsn.startswith('Vtable_'):
                                hp_all = '\n'.join(getattr(self, 'header_parts', []))
                                mv = re.search(r'struct[^{]*\b' + re.escape(vsn) + r'\s*\{[^}]*\b(Vcall_\w+)\s+' + re.escape(par2.name.field.name) + r'\s*;', hp_all)
                                if mv:
                                    mt = re.search(r'typedef\s+[^\(]+\(\*' + re.escape(mv.group(1)) + r'\)\(([^)]*)\);', hp_all)
                                    if mt:
                                        ps = mt.group(1).strip()
                                        params = [] if ps in ('', 'void') else [p.strip() for p in ps.split(',')]
                        if params and cur in (par.exprs or []):
                            idx = par.exprs.index(cur)
                            if idx < len(params):
                                return '*' in params[idx]
                    return False
                elif isinstance(par, c_ast.FuncCall):
                    if par.name is cur:
                        return False
                    params = None
                    if isinstance(par.name, c_ast.ID):
                        m = re.search(r'_([0-9a-fA-F]{8})$', par.name.name)
                        if m:
                            try:
                                _, params = get_callee_sig(int(m.group(1), 16))
                            except Exception:
                                params = None
                    elif isinstance(par.name, c_ast.StructRef) and isinstance(par.name.field, c_ast.ID):
                        # Look up Vcall_* typedef param list for vtable calls (obj->ptr_0->ptr_X(...))
                        vsn = self._struct_of_expr(par.name.name)
                        if vsn and vsn.startswith('Vtable_'):
                            hp_all = '\n'.join(getattr(self, 'header_parts', []))
                            mv = re.search(r'struct[^{]*\b' + re.escape(vsn) + r'\s*\{[^}]*\b(Vcall_\w+)\s+' + re.escape(par.name.field.name) + r'\s*;', hp_all)
                            if mv:
                                mt = re.search(r'typedef\s+[^\(]+\(\*' + re.escape(mv.group(1)) + r'\)\(([^)]*)\);', hp_all)
                                if mt:
                                    ps = mt.group(1).strip()
                                    params = [] if ps in ('', 'void') else [p.strip() for p in ps.split(',')]
                    if params and par.args and cur in (par.args.exprs or []):
                        idx = par.args.exprs.index(cur)
                        if idx < len(params):
                            return '*' in params[idx]
                    return False
                elif isinstance(par, c_ast.Return):
                    ft = self.fd.decl.type
                    if isinstance(ft, c_ast.FuncDecl) and isinstance(ft.type, c_ast.PtrDecl):
                        return True
                    return False
                return False
            return False
        def infer_ft(n, off, nm):
            par = parent.get(id(n))
            if isinstance(par, c_ast.Assignment) and par.rvalue is n:
                if isinstance(par.lvalue, c_ast.ID):
                    lt = self._decl_type_text(par.lvalue.name)
                    if lt and '*' in lt:
                        return lt.strip()
                if isinstance(par.lvalue, c_ast.StructRef):
                    lt = self.expr_types.get(id(par.lvalue))
                    if lt and '*' in lt:
                        return lt.strip()
            if isinstance(par, c_ast.Assignment) and par.lvalue is n:
                if self.expr_ptr(par.rvalue):
                    if isinstance(par.rvalue, c_ast.ID):
                        lt = self._decl_type_text(par.rvalue.name)
                        if lt and '*' in lt:
                            return lt.strip()
                    lt = self.expr_types.get(id(par.rvalue))
                    if lt and '*' in lt:
                        return lt.strip()
                if isinstance(par.rvalue, c_ast.Constant):
                    txt = par.rvalue.value.lower()
                    if txt.endswith(('f', 'l')) or '.' in txt:
                        return 'float'
                if par.rvalue.__class__.__name__ == 'BinaryOp':
                    return 'u32'
            if isinstance(par, c_ast.BinaryOp) and par.op in ('+', '-', 'proj'):
                if self.expr_ptr(n):
                    return 'u8 *'
            if expr_is_pointer_ctx(n):
                return 'void *'
            return 'u32'
        for _pass in range(3):
            tb = types_by()
            changed = False
            for n in walk(self.fd.body):
                if not (isinstance(n, c_ast.StructRef) and isinstance(n.field, c_ast.ID)):
                    continue
                fname = n.field.name
                off = parse_field_member(fname)
                if off is None:
                    continue
                par = parent.get(id(n))
                if isinstance(par, c_ast.FuncCall) and par.name is n:
                    continue
                if (isinstance(n.name, c_ast.ID)
                        and n.name.name == getattr(self, 'frame_var', None)
                        and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(fname)
                    if info is None or info.get('arr'):
                        continue
                    et = self.expr_types.get(id(n))
                    want_ptr = False
                    rt = 'void *'
                    if (isinstance(par, c_ast.Assignment) and par.lvalue is n
                            and self.expr_ptr(par.rvalue)):
                        rt = self._type_text_of(par.rvalue)
                        if not (rt and '*' in rt):
                            rt = 'void *'
                        want_ptr = True
                    elif expr_is_pointer_ctx(n):
                        want_ptr = True
                    if want_ptr:
                        if '*' not in info.get('ptype', '') and info.get('ptype', '') not in ('u8', 's8', 'u16', 's16'):
                            info['ptype'] = rt if '*' in rt else 'void *'
                            changed = True
                        if et != info['ptype'] or '*' not in (et or ''):
                            self.expr_types[id(n)] = info['ptype']
                            self.expr_ptrs.add(id(n))
                    continue
                sn = self._struct_of_expr(n.name)
                if not sn or sn not in tb:
                    continue
                fts = tb[sn].get(off)
                et = self.expr_types.get(id(n))
                if (not et or '*' not in et) and expr_is_pointer_ctx(n):
                    et = 'void *'
                    self.expr_types[id(n)] = et
                    self.expr_ptrs.add(id(n))
                if (isinstance(par, c_ast.Assignment) and par.lvalue is n
                        and self.expr_ptr(par.rvalue)):
                    rt = None
                    if isinstance(par.rvalue, c_ast.ID):
                        ty, arr = self.extern_type_for(par.rvalue.name)
                        if ty:
                            rt = type_text_to_ptr(ty, arr) if arr else (ty if '*' in ty else ty + ' *')
                        else:
                            rt = self._decl_type_text(par.rvalue.name)
                    if not (rt and '*' in rt):
                        rt = self.ptr_key(par.rvalue) or 'void *'
                    if '*' not in rt:
                        rt = 'void *'
                    et = rt
                    self.expr_types[id(n)] = rt
                    self.expr_ptrs.add(id(n))
                if not fts:
                    ft = infer_ft(n, off, fname)
                    add_field(sn, off, ft)
                    tb[sn].setdefault(off, set()).add(ft)
                    changed = True
                    fts = tb[sn][off]
                if et and et != '?' and et not in fts:
                    add_field(sn, off, et)
                    tb[sn].setdefault(off, set()).add(et)
                    changed = True
                    fts = tb[sn][off]
                fts = sorted(fts)
                if et in fts:
                    want = field_member_name(off, et, fts)
                elif len(fts) == 1:
                    want = field_member_name(off, fts[0], fts)
                else:
                    valid = {field_member_name(off, ft, fts) for ft in fts}
                    want = fname if fname in valid else field_member_name(off, fts[0], fts)
                if n.field.name != want:
                    n.field.name = want
                    changed = True
                if et is None or (len(fts) == 1 and et != fts[0] and '*' in fts[0]):
                    self.expr_types[id(n)] = fts[0]
                    if '*' in fts[0]:
                        self.expr_ptrs.add(id(n))
            if not changed:
                break
        self.decls = self.collect_decls()

    def wrap_float_ops(self):
        """Preserve MIPS FPU operand order and NaN semantics for float arithmetic."""
        nodes = []
        casts = []
        def post(n):
            if isinstance(n, c_ast.Node):
                for _cn, ch in n.children():
                    if isinstance(ch, list):
                        for x in ch:
                            if isinstance(x, c_ast.Node):
                                post(x)
                    elif isinstance(ch, c_ast.Node):
                        post(ch)
            if isinstance(n, c_ast.BinaryOp) and n.op in ('+', '-', '*', '/'):
                if not self.expr_ptr(n.left) and not self.expr_ptr(n.right):
                    if self.hint_expr(n.left) == 'float' or self.hint_expr(n.right) == 'float':
                        nodes.append(n)
            elif isinstance(n, c_ast.UnaryOp) and n.op == '-':
                if not isinstance(n.expr, c_ast.Constant) and self.hint_expr(n.expr) == 'float':
                    nodes.append(n)
            elif isinstance(n, c_ast.Cast):
                tt0 = n.to_type.type if isinstance(n.to_type, c_ast.Typename) else n.to_type
                ttxt = ctype_text(tt0).replace(' ', '')
                if ttxt in ('s32', 'u32', 's16', 'u16', 's8', 'u8') and self.hint_expr(n.expr) == 'float':
                    inner = c_ast.FuncCall(c_ast.ID('gt_fpu_trunc_w'), c_ast.ExprList([n.expr]))
                    if ttxt == 's32':
                        casts.append((n, inner))
                    else:
                        casts.append((n, c_ast.Cast(to_type=n.to_type, expr=inner)))
                elif ttxt == 'float' and self._type_text_of(n.expr) in ('s32',):
                    casts.append((n, c_ast.FuncCall(c_ast.ID('gt_fpu_cvt_s_w'), c_ast.ExprList([n.expr]))))
        post(self.fd.body)
        for old_c, new_c in casts:
            replace_parent_of(self.fd.body, old_c, new_c)
        helpers = {'+': 'GenAddF', '-': 'GenSubF', '*': 'GenMulF', '/': 'GenDivF'}
        for n in nodes:
            if isinstance(n, c_ast.BinaryOp):
                new = c_ast.FuncCall(c_ast.ID(helpers[n.op]), c_ast.ExprList([n.left, n.right]))
            else:
                new = c_ast.FuncCall(c_ast.ID('GenNegF'), c_ast.ExprList([n.expr]))
            if not replace_parent_of(self.fd.body, n, new):
                # expression is the body root (void functions never return a float here)
                continue
        self.decls = self.collect_decls()

    def fix_call_arg_types(self):
        """Keep extern call prototypes consistent with pointer-ness of final args."""
        self.decls = self.collect_decls()
        rx = re.compile(r'^extern\s+(.+?)\s+(\w+)\s*\(([^)]*)\);$')
        exmap = {}
        for idx, ex in enumerate(self.externs):
            m = rx.match(ex.strip())
            if not m:
                continue
            ret, name, ps = m.group(1).strip(), m.group(2), m.group(3).strip()
            if ps == 'void':
                types = []
            else:
                types = []
                for part in ps.split(','):
                    pt = part.strip()
                    mm = re.match(r'^(.*?)([A-Za-z_]\w*)$', pt)
                    if mm and mm.group(1).strip():
                        types.append(mm.group(1).strip())
                    else:
                        types.append(pt)
            exmap[name] = (ret, types)
        added = set()
        self_params = []
        ft = self.fd.decl.type
        if isinstance(ft, c_ast.FuncDecl) and ft.args and ft.args.params:
            for p in ft.args.params:
                if isinstance(p, c_ast.Decl):
                    self_params.append(p.type)
        for node in list(walk(self.fd.body)):
            if not isinstance(node, c_ast.FuncCall) or not isinstance(node.name, c_ast.ID):
                continue
            name = node.name.name
            if name == self.name and self_params:
                args = node.args.exprs if (node.args is not None and node.args.exprs is not None) else []
                if len(args) == len(self_params):
                    for i, (a, pt) in enumerate(zip(args, self_params)):
                        if not isinstance(pt, c_ast.PtrDecl):
                            continue
                        cur = a
                        if isinstance(cur, c_ast.Cast) and not is_pointer_type(cur.to_type) and self.expr_ptr(cur.expr):
                            tt = ctype_text(cur.to_type.type if isinstance(cur.to_type, c_ast.Typename) else cur.to_type)
                            if tt in ('s32', 'u32', 'int', 'unsigned int'):
                                cur = cur.expr
                        if self.expr_ptr(cur):
                            ptxt = self._norm_type(ctype_text(pt))
                            ak = self.ptr_key(cur)
                            if ak is not None and self._ptr_compatible(ptxt, ak):
                                args[i] = cur
                            else:
                                pt_copy = copy.deepcopy(pt)
                                set_typename_declname(pt_copy, None)
                                args[i] = c_ast.Cast(
                                    to_type=c_ast.Typename(name=None, quals=[], align=None, type=pt_copy),
                                    expr=cur)
                continue
            if name not in exmap:
                continue
            ret, types = exmap[name]
            args = node.args.exprs if (node.args is not None and node.args.exprs is not None) else []
            if len(args) != len(types):
                continue
            newtypes = list(types)
            for i, a in enumerate(args):
                p = newtypes[i]
                pn = self._norm_type(p)
                is_p = '*' in p
                is_f = pn.startswith(('float', 'double'))
                ap = (self.expr_ptr(a) or self.ptr_key(a) is not None)
                if is_f and isinstance(a, c_ast.Constant) and a.type != 'float':
                    txt = str(a.value).lower()
                    if txt.startswith('0x'):
                        u32t = c_ast.Typename(name=None, quals=[], align=None,
                                              type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                                  type=c_ast.IdentifierType(['u32'])))
                        cast = c_ast.Cast(to_type=u32t, expr=a)
                        wrap = c_ast.FuncCall(c_ast.ID('GenBitsF32'), c_ast.ExprList([cast]))
                        node.args.exprs[i] = wrap
                        continue
                if ap and not is_p and not is_f:
                    newtypes[i] = 'void *'
                elif not ap and is_p:
                    newtypes[i] = 'u32'
                elif ap and is_p and not is_f:
                    ak = self.ptr_key(a)
                    if pn != 'void*' and ak is not None and not self._ptr_compatible(pn, ak):
                        newtypes[i] = 'void *'
            if newtypes == types:
                continue
            sym = _call_fix_name(self, name, newtypes)
            node.name = c_ast.ID(sym)
            decl = 'extern %s %s(%s);' % (ret, sym, ', '.join(newtypes) if newtypes else 'void')
            if decl not in self.externs and decl not in added:
                added.add(decl)
                self.externs.append(decl)

    def fix_pointer_lvalues(self):
        """Ensure lvalue fields receiving pointers use a pointer union member."""
        self.decls = self.collect_decls()
        def types_by():
            out = {}
            for sn, placed, _end in self.new_structs:
                d = out.setdefault(sn, {})
                for o, t in placed:
                    d.setdefault(o, set()).add(t)
            return out
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.Assignment):
                continue
            l, r = n.lvalue, n.rvalue
            if not (isinstance(l, c_ast.StructRef) and isinstance(l.field, c_ast.ID)):
                continue
            unwrapped_r = None
            if (isinstance(r, c_ast.Cast) and not is_pointer_type(r.to_type)
                    and self.expr_ptr(r.expr)):
                ctt = ctype_text(r.to_type.type if isinstance(r.to_type, c_ast.Typename) else r.to_type)
                if ctt in ('s32', 'u32', 'int', 'unsigned int'):
                    unwrapped_r = r.expr
            if unwrapped_r is None and not self.expr_ptr(r):
                continue
            off = parse_field_member(l.field.name)
            if off is None:
                continue
            sn = self._struct_of_expr(l.name)
            if not sn:
                continue
            tb = types_by()
            if sn not in tb:
                continue
            fts0 = sorted(tb[sn].get(off, set()))
            vt_ts = [t for t in fts0 if t.startswith('Vtable_') and '*' in t]
            if vt_ts:
                vt_t = vt_ts[0]
                if unwrapped_r is not None:
                    r = unwrapped_r
                l.field.name = field_member_name(off, vt_t, fts0)
                n.rvalue = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None, type=ctype_node(vt_t)), expr=r)
                self.expr_types[id(l)] = vt_t
                self.expr_ptrs.add(id(l))
                continue
            if any(t.startswith('Vtable_') for t in fts0):
                continue
            if any(t in ('u8', 's8', 'u16', 's16', 'float', 'double', 'u64', 's64') for t in fts0):
                continue
            if unwrapped_r is not None:
                r = unwrapped_r
                n.rvalue = r
            rt = None
            if isinstance(r, c_ast.ID):
                ty, arr = self.extern_type_for(r.name)
                if ty:
                    rt = type_text_to_ptr(ty, arr) if arr else (ty if '*' in ty else ty + ' *')
                else:
                    rt = self._decl_type_text(r.name)
            if not (rt and '*' in rt):
                rt = self.ptr_key(r) or 'void *'
            if '*' not in rt:
                rt = 'void *'
            fts = sorted(tb[sn].get(off, set()))
            if rt not in fts:
                for i, (sn2, placed, end) in enumerate(self.new_structs):
                    if sn2 != sn:
                        continue
                    newp = [(o, t) for o, t in placed if o != off] + \
                           [(off, t) for t in sorted(set(fts + [rt]))]
                    newp.sort(key=lambda x: (x[0], x[1]))
                    newend = max((o + (4 if '*' in t else type_size_str(t))
                                  for o, t in newp), default=end)
                    self.new_structs[i] = (sn, newp, newend)
                    fts = sorted(set(fts + [rt]))
                    break
            l.field.name = field_member_name(off, rt, fts)
            self.expr_types[id(l)] = rt
            self.expr_ptrs.add(id(l))

    def fixup_post_pointer_arith(self):
        self.decls = self.collect_decls()
        void_t = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['void']))))
        u8p_t = c_ast.Typename(name=None, quals=[], align=None,
                               type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                   type=c_ast.IdentifierType(['u8']))))
        s32_t = c_ast.Typename(name=None, quals=[], align=None,
                               type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                   type=c_ast.IdentifierType(['s32'])))
        u32_t = c_ast.Typename(name=None, quals=[], align=None,
                               type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                   type=c_ast.IdentifierType(['u32'])))
        def is_u8(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                tt = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
                return self._norm_type(ctype_text(tt)) == 'u8*'
            return False
        def is_ptr(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                return True
            if isinstance(e, c_ast.Constant):
                return False
            try:
                if self.expr_ptr(e):
                    return True
            except Exception:
                pass
            try:
                return self.ptr_key(e) is not None
            except Exception:
                return False
        def strong_ptr(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                return True
            if isinstance(e, c_ast.Constant) or e is None:
                return False
            if isinstance(e, c_ast.ID):
                if e.name in self.view_types:
                    return True
                d = self.decls.get(e.name)
                if d is not None and isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                    return True
                ty, arr = self.extern_type_for(e.name)
                return bool(ty and ('*' in ty or arr))
            if isinstance(e, c_ast.StructRef):
                if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None)
                        and isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(e.field.name)
                    if info is not None:
                        return '*' in info.get('ptype', '') or bool(info.get('arr'))
                if isinstance(e.field, c_ast.ID) and 'ptr' in e.field.name:
                    return True
                ft = getattr(self, 'expr_types', {}).get(id(e))
                if ft:
                    return '*' in ft
                return False
            if isinstance(e, c_ast.UnaryOp) and e.op == '&':
                return True
            if isinstance(e, c_ast.ArrayRef):
                return self.ptr_key(e) is not None
            return is_ptr(e)
        for _ in range(500):
            changed = False
            for n in list(walk(self.fd.body)):
                if isinstance(n, c_ast.BinaryOp) and n.op in ('==', '!=', '<', '>', '<=', '>='):
                    lk, rk = strong_ptr(n.left), strong_ptr(n.right)
                    if lk or rk:
                        nn = None
                        if lk and rk:
                            kl = self.ptr_key(n.left)
                            kr = self.ptr_key(n.right)
                            if n.op in ('<', '>', '<=', '>='):
                                compatible = bool(kl and kr and self._norm_type(kl) == self._norm_type(kr))
                            else:
                                compatible = bool(kl and kr and self._ptr_compatible(kl, kr))
                            if not compatible:
                                if not kl or not kr or (self._norm_type(kl) != 'void*' and self._norm_type(kr) != 'void*'):
                                    n.left = c_ast.Cast(to_type=void_t, expr=n.left)
                                    if not kr or self._norm_type(kr) != 'void*':
                                        n.right = c_ast.Cast(to_type=void_t, expr=n.right)
                                    changed = True
                                    break
                                if self._norm_type(kl) != 'void*':
                                    n.left = c_ast.Cast(to_type=void_t, expr=n.left)
                                else:
                                    n.right = c_ast.Cast(to_type=void_t, expr=n.right)
                                changed = True
                                break
                        elif lk:
                            n.left = c_ast.Cast(to_type=u32_t, expr=n.left)
                            changed = True
                            break
                        else:
                            n.right = c_ast.Cast(to_type=u32_t, expr=n.right)
                            changed = True
                            break
                    continue
                if isinstance(n, c_ast.Assignment):
                    lk, rk = is_ptr(n.lvalue), is_ptr(n.rvalue)
                    if lk and rk:
                        lt = (self._type_text_of(n.lvalue) or '').strip()
                        rt = (self._type_text_of(n.rvalue) or '').strip()
                        if '*' in lt and '*' in rt:
                            kl = self._norm_type(lt)
                            kr = self._norm_type(rt)
                            if kl != kr and kl != 'void*' and kr != 'void*':
                                try:
                                    tn = c_ast.Typename(name=None, quals=[], align=None, type=ctype_node(lt))
                                    n.rvalue = c_ast.Cast(to_type=tn, expr=n.rvalue)
                                    changed = True
                                    break
                                except Exception:
                                    pass
                    continue
                if isinstance(n, c_ast.BinaryOp) and n.op in ('-', '*', '/', '%'):
                    lk, rk = is_ptr(n.left), is_ptr(n.right)
                    nn = None
                    if n.op == '-' and lk and rk:
                        if is_u8(n.left) and is_u8(n.right):
                            continue
                        nl = n.left if is_u8(n.left) else c_ast.Cast(to_type=u8p_t, expr=n.left)
                        nr = n.right if is_u8(n.right) else c_ast.Cast(to_type=u8p_t, expr=n.right)
                        nn = c_ast.BinaryOp('-', nl, nr)
                    elif n.op == '-' and lk != rk:
                        if lk:
                            nn = c_ast.BinaryOp('-', c_ast.Cast(to_type=s32_t, expr=n.left), n.right)
                        else:
                            nn = c_ast.BinaryOp('-', n.left, c_ast.Cast(to_type=s32_t, expr=n.right))
                    elif n.op in ('*', '/', '%') and (lk or rk):
                        nl = c_ast.Cast(to_type=s32_t, expr=n.left) if lk else n.left
                        nr = c_ast.Cast(to_type=s32_t, expr=n.right) if rk else n.right
                        if lk != rk or (n.op == '*' and lk and rk):
                            nn = c_ast.BinaryOp(n.op, nl, nr)
                        elif n.op in ('/', '%') and lk and rk:
                            nn = c_ast.BinaryOp(n.op, nl, nr)
                    if nn is not None:
                        self.replace_recursive(self.fd.body, lambda x, old=n, new=nn: new if x is old else x)
                        changed = True
                        break
                elif isinstance(n, c_ast.UnaryOp) and n.op == '-':
                    if is_ptr(n.expr):
                        nn = c_ast.UnaryOp('-', c_ast.Cast(to_type=s32_t, expr=n.expr))
                        self.replace_recursive(self.fd.body, lambda x, old=n, new=nn: new if x is old else x)
                        changed = True
                        break
                elif isinstance(n, c_ast.UnaryOp) and n.op == '*':
                    try:
                        et = (self._type_text_of(n.expr) or '').replace(' ', '')
                    except Exception:
                        et = ''
                    if not et:
                        try:
                            et = (self.ptr_key(n.expr) or '').replace(' ', '')
                        except Exception:
                            et = ''
                    try:
                        pk = (self.ptr_key(n.expr) or '').replace(' ', '')
                    except Exception:
                        pk = ''
                    if et == 'void*' or pk == 'void*':
                        tn = c_ast.Typename(name=None, quals=[], align=None,
                            type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                type=c_ast.IdentifierType(['void'])))))
                        n.expr = c_ast.Cast(to_type=tn, expr=n.expr)
                        changed = True
                        break
                elif isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID):
                    if n.name.name in ('GenSrem', 'GenBitsF32'):
                        args0 = n.args.exprs if (n.args and n.args.exprs) else []
                        did0 = False
                        for i, a in enumerate(args0):
                            if strong_ptr(a):
                                args0[i] = c_ast.Cast(to_type=s32_t, expr=a)
                                did0 = True
                        if did0:
                            changed = True
                            break
                    params = None
                    if n.name.name == self.name:
                        ft0 = self.fd.decl.type
                        if isinstance(ft0, c_ast.FuncDecl) and ft0.args and ft0.args.params:
                            params = [ctype_text(p.type) for p in ft0.args.params if isinstance(p, c_ast.Decl)]
                    if params is None:
                        for ex in self.externs:
                            if (' ' + n.name.name + '(') in ex:
                                mm2 = re.search(r'\(([^)]*)\)\s*;', ex)
                                if mm2:
                                    body = mm2.group(1).strip()
                                    if body == 'void' or not body:
                                        params = []
                                    else:
                                        params = [x.strip() for x in body.split(',')]
                                break
                    if params is None:
                        mm = re.search(r'_([0-9a-fA-F]{8})$', n.name.name)
                        if not mm:
                            continue
                        try:
                            _, params = get_callee_sig(int(mm.group(1), 16))
                        except Exception:
                            params = None
                    args = n.args.exprs if (n.args and n.args.exprs) else []
                    if not params:
                        if n.name.name in ('GenSrem', 'GenBitsF32') and len(args) >= 1:
                            did = False
                            for i, a in enumerate(args):
                                if strong_ptr(a):
                                    args[i] = c_ast.Cast(to_type=s32_t, expr=a)
                                    did = True
                            if did:
                                changed = True
                                break
                        continue
                    if len(params) != len(args):
                        continue
                    for i, (a, pr) in enumerate(zip(args, params)):
                        if '*' in pr and not strong_ptr(a):
                            args[i] = c_ast.Cast(to_type=void_t, expr=a)
                            changed = True
                            break
                        if '*' not in pr and strong_ptr(a):
                            args[i] = c_ast.Cast(to_type=s32_t, expr=a)
                            changed = True
                            break
                    if changed:
                        break
            if not changed:
                break
        # Float constants/expressions cast directly to pointers: route through u32 bit pattern.
        for _ in range(500):
            changed = False
            for n in list(walk(self.fd.body)):
                if isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type):
                    e = n.expr
                    is_float = isinstance(e, c_ast.Constant) and ('float' in e.type or '.' in e.value or 'e' in e.value.lower())
                    if not is_float:
                        try:
                            is_float = self.hint_expr(e) == 'float'
                        except Exception:
                            is_float = False
                    if is_float and not (isinstance(e, c_ast.Cast) and not is_pointer_type(e.to_type)):
                        n.expr = c_ast.Cast(to_type=s32_t, expr=e)
                        changed = True
                        break
            if not changed:
                break

    def check_pointer_assignments(self):
        def mk_cast(typtxt, expr):
            typtxt = (typtxt or 'u32').strip()
            if not typtxt or typtxt == '?':
                typtxt = 'u32'
            tn = c_ast.Typename(name=None, quals=[], align=None, type=ctype_node(typtxt))
            return c_ast.Cast(to_type=tn, expr=expr)
        # Promote u32/s32 return type to void * when every return value is a pointer or 0.
        ft = self.fd.decl.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
        if ft is not None and ctype_text(ft.type) in ('u32', 's32'):
            rets = [n.expr for n in walk(self.fd.body) if isinstance(n, c_ast.Return) and n.expr is not None]
            if rets and any(self.expr_ptr(e) for e in rets) and all(
                    self.expr_ptr(e) or (isinstance(e, c_ast.Constant) and const_int(e) == 0)
                    for e in rets):
                declname = getattr(ft.type, 'declname', None)
                ft.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                    declname=declname, quals=[], align=None, type=c_ast.IdentifierType(['void'])))
                self.ret_text = 'void *'
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.Return) and n.expr is not None:
                rt = self.fd.decl.type.type if isinstance(self.fd.decl.type, c_ast.FuncDecl) else None
                rtxt = ctype_text(rt) if rt is not None else ''
                ep = self.expr_ptr(n.expr)
                if ep and '*' not in rtxt and not rtxt.startswith('float'):
                    n.expr = mk_cast(rtxt or 'u32', n.expr)
                elif not ep and '*' in rtxt and not isinstance(n.expr, c_ast.Constant):
                    if not (isinstance(n.expr, c_ast.Cast) and is_pointer_type(n.expr.to_type)):
                        n.expr = mk_cast(rtxt, n.expr)
                continue
            if not isinstance(n, c_ast.Assignment):
                continue
            lp, rp = self.expr_ptr(n.lvalue), self.expr_ptr(n.rvalue)
            if lp and not rp:
                if isinstance(n.rvalue, c_ast.Constant) and const_int(n.rvalue) == 0:
                    continue
                lt = self._type_text_of(n.lvalue) or 'void *'
                if '*' not in lt:
                    lt = 'void *'
                n.rvalue = mk_cast(lt, n.rvalue)
            elif rp and not lp:
                lt = self._type_text_of(n.lvalue) or 'u32'
                if '*' in lt or lt.startswith(('GenObj', 'LocalView', 'Arg', 'Vtable')) or lt.startswith('?'):
                    lt = 'u32'
                n.rvalue = mk_cast(lt, n.rvalue)

    def reinterpret_float_assignments(self):
        """Raw word stores into float-typed storage preserve bit patterns."""
        self.decls = self.collect_decls()
        def struct_field_is_float(e):
            if not isinstance(e, c_ast.StructRef):
                return False
            if id(e) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(e)]
                if vn in self.view_types and self.view_types[vn][1].get(off, '').startswith('float'):
                    return True
            off = parse_field_member(e.field.name) if isinstance(e.field, c_ast.ID) else None
            if off is not None:
                sn = self._struct_of_expr(e.name)
                if sn:
                    for t in self._struct_fields_map(sn).get(off, ()):
                        if t.startswith('float'):
                            return True
            return False
        def is_float_lval(e):
            if isinstance(e, c_ast.ID):
                d = self.decls.get(e.name)
                return d is not None and ctype_text(d.type).startswith('float')
            if isinstance(e, c_ast.StructRef):
                if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None)
                        and isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(e.field.name)
                    return info is not None and info.get('ptype', '').startswith('float')
                if self.frame_type(e) == 'float' or self.hint_expr(e) == 'float':
                    return True
                if id(e) in getattr(self, 'member_meta', {}):
                    vn, off = self.member_meta[id(e)]
                    if vn in self.view_types and self.view_types[vn][1].get(off, '').startswith('float'):
                        return True
                return self.expr_types.get(id(e), '').startswith('float')
            return False
        def is_float_rval(e):
            if isinstance(e, c_ast.Cast):
                tt = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
                return ctype_text(tt).startswith('float')
            if isinstance(e, c_ast.Constant):
                return e.type == 'float' or '.' in e.value
            if isinstance(e, c_ast.ID):
                d = self.decls.get(e.name)
                if d is not None and ctype_text(d.type).startswith('float'):
                    return True
            if isinstance(e, c_ast.BinaryOp):
                if e.op in ('==', '!=', '<', '<=', '>', '>=', '&&', '||'):
                    return False
                return is_float_rval(e.left) or is_float_rval(e.right)
            if isinstance(e, c_ast.FuncCall):
                if isinstance(e.name, c_ast.ID) and e.name.name in (
                        'GenAbsF', 'GenSqrtF', 'GenBitsF32', 'GenNegF', 'GenAddF', 'GenSubF', 'GenMulF', 'GenDivF',
                        'gt_fpu_abs', 'gt_fpu_sqrt', 'gt_fpu_from_bits', 'gt_fpu_neg', 'gt_fpu_add', 'gt_fpu_sub',
                        'gt_fpu_mul', 'gt_fpu_div', 'gt_fpu_cvt_s_w'):
                    return True
                return self.hint_expr(e) == 'float'
            if isinstance(e, c_ast.ArrayRef):
                base = e.name
                if isinstance(base, c_ast.Cast):
                    bt = base.to_type.type if isinstance(base.to_type, c_ast.Typename) else base.to_type
                    if ctype_text(bt).replace(' ', '').startswith('float*'):
                        return True
                elif isinstance(base, c_ast.ID):
                    d = self.decls.get(base.name)
                    if d is not None and ctype_text(d.type).startswith('float'):
                        return True
                elif isinstance(base, c_ast.StructRef):
                    if (isinstance(base.name, c_ast.ID) and base.name.name == getattr(self, 'frame_var', None)
                            and isinstance(base.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                        info = self.frame_fields.get(base.field.name)
                        if info is not None and info.get('ptype', '').startswith('float'):
                            return True
                    if struct_field_is_float(base):
                        return True
            if isinstance(e, c_ast.UnaryOp) and e.op in ('+', '-', '~'):
                if e.op == '~':
                    return False
                return is_float_rval(e.expr)
            if isinstance(e, c_ast.StructRef):
                if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None)
                        and isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(e.field.name)
                    if info is not None:
                        return info.get('ptype', '').startswith('float')
                if struct_field_is_float(e):
                    return True
            return False
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.Assignment):
                continue
            l, r = n.lvalue, n.rvalue
            if not is_float_lval(l) or is_float_rval(r):
                continue
            if self.expr_ptr(r) or isinstance(r, c_ast.UnaryOp) and r.op in ('&', '*'):
                continue
            u32t = c_ast.Typename(name=None, quals=[], align=None,
                                  type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                      type=c_ast.IdentifierType(['u32'])))
            cast = c_ast.Cast(to_type=u32t, expr=r)
            n.rvalue = c_ast.FuncCall(c_ast.ID('GenBitsF32'), c_ast.ExprList([cast]))

    def _struct_fields_map(self, sname):
        out = {}
        for sn, placed, _end in self.new_structs:
            if sn == sname:
                for o, t in placed:
                    out.setdefault(o, set()).add(t)
                break
        return out

    def _set_struct_field_type_by_name(self, sname, off, ft):
        """Replace/add a scalar field type on a nested or object struct."""
        rec = None
        for r in getattr(self, '_nested_views', {}).values():
            if r.get('type') == sname:
                rec = r
                break
        def _is_ptr_or_fn_t(t):
            return t is not None and ('*' in t or t.startswith(('Vcall_', 'FnPtr_', 'GenVfn_', 'GenFp_', 'GenCode')))
        if rec is not None:
            old = rec['fields'].get(off)
            if _is_ptr_or_fn_t(old):
                return False
            rec['fields'][off] = ft
        for i, (sn, placed, end) in enumerate(self.new_structs):
            if sn != sname:
                continue
            fts = [t for o, t in placed if o == off]
            if fts and any(_is_ptr_or_fn_t(t) for t in fts):
                return False
            newp = [(o, t) for o, t in placed if o != off] + [(off, ft)]
            newp.sort(key=lambda x: (x[0], x[1]))
            newend = max((o + (4 if '*' in t else type_size_str(t)) for o, t in newp), default=end)
            self.new_structs[i] = (sn, newp, newend)
            return True
        return False

    def _apply_nested_float_path(self, root_sname, path, off):
        cur = root_sname
        for step in path:
            fmap = self._struct_fields_map(cur)
            fts = fmap.get(step)
            if not fts:
                return False
            target = None
            for t in sorted(fts):
                if '*' in t:
                    base = t.replace('*', '').strip()
                    if base in {r.get('type') for r in getattr(self, '_nested_views', {}).values()} or \
                       any(sn == base for sn, _p, _e in self.new_structs):
                        target = base
                        break
            if target is None:
                return False
            cur = target
        return self._set_struct_field_type_by_name(cur, off, 'float')

    def apply_float_field_hints(self, hints):
        if not hints:
            return
        direct = hints.get('direct', {}) if isinstance(hints, dict) and 'direct' in hints else hints
        nested = hints.get('nested', {}) if isinstance(hints, dict) else {}
        params = list(self.param_names.values())
        for pidx, offsets in direct.items():
            if pidx >= len(params):
                continue
            var = params[pidx]
            for off in sorted(offsets):
                if var in self.view_types:
                    sname, fields = self.view_types[var]
                    old = fields.get(off)
                    if old is None or '*' not in old:
                        self._set_view_field_type(var, off, 'float')
                rec = getattr(self, '_nested_views', {}).get(('var', var))
                if rec is not None:
                    self._set_struct_field_type_by_name(rec['type'], off, 'float')
        for (pidx, path), offsets in nested.items():
            if pidx >= len(params) or not path:
                continue
            var = params[pidx]
            roots = []
            if var in self.view_types:
                roots.append(self.view_types[var][0])
            rec = getattr(self, '_nested_views', {}).get(('var', var))
            if rec is not None and rec['type'] not in roots:
                roots.append(rec['type'])
            for root in roots:
                for off in sorted(offsets):
                    self._apply_nested_float_path(root, path, off)

    def _set_pointer_pointee_unsigned(self, name, target):
        for d in self._decl_nodes().get(name, []):
            if not isinstance(d.type, c_ast.PtrDecl):
                continue
            inner = d.type.type
            if not isinstance(inner, c_ast.TypeDecl):
                continue
            old = ctype_text(inner)
            if (old, target) not in (('s8', 'u8'), ('s16', 'u16')):
                continue
            d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType([target])))
            set_typename_declname(d.type, d.name)

    def _set_scalar_unsigned(self, name, target):
        for d in self._decl_nodes().get(name, []):
            if isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl, c_ast.FuncDecl)):
                continue
            old = ctype_text(d.type)
            if (old, target) not in (('s8', 'u8'), ('s16', 'u16')):
                continue
            d.type = c_ast.TypeDecl(declname=d.name, quals=[], align=None,
                                    type=c_ast.IdentifierType([target]))

    def _unsigned_expr_type(self, e):
        if e is None:
            return None
        if isinstance(e, c_ast.Cast):
            t = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            tt = ctype_text(t)
            if tt in ('u8', 'u16'):
                return tt
            return None
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            inner = e.expr
            while isinstance(inner, c_ast.Cast):
                inner = inner.expr
            if isinstance(inner, c_ast.ID):
                d = self.decls.get(inner.name)
                if d is not None and isinstance(d.type, c_ast.PtrDecl):
                    base = ptr_pointee(d.type)
                    if base is not None:
                        txt = ctype_text(base)
                        if txt in ('u8', 'u16'):
                            return txt
            return None
        if isinstance(e, c_ast.StructRef):
            if id(e) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(e)]
                ft = self.view_types.get(vn, (None, {}))[1].get(off)
                if ft in ('u8', 'u16'):
                    return ft
            return None
        if isinstance(e, c_ast.ID):
            d = self.decls.get(e.name)
            if d is not None and isinstance(d.type, c_ast.TypeDecl):
                txt = ctype_text(d.type)
                if txt in ('u8', 'u16'):
                    return txt
        return None

    def _promote_unsigned_locals(self):
        self.decls = self.collect_decls()
        # Build parent map so only assignments to scalar locals count.
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID):
                target = self._unsigned_expr_type(n.rvalue)
                if target is not None:
                    self._set_scalar_unsigned(n.lvalue.name, target)
            elif isinstance(n, c_ast.Decl) and n.name and n.init is not None:
                init = n.init
                if isinstance(init, c_ast.InitList) and len(init.exprs) == 1:
                    init = init.exprs[0]
                target = self._unsigned_expr_type(init)
                if target is not None:
                    self._set_scalar_unsigned(n.name, target)
        self.decls = self.collect_decls()

    def apply_unsigned_field_hints(self, hints):
        if not hints:
            return
        direct = hints.get('direct', {})
        nested = hints.get('nested', {})
        params = list(self.param_names.values())
        for pidx, offsets in direct.items():
            if pidx >= len(params):
                continue
            var = params[pidx]
            is_view = var in self.view_types or ('var', var) in getattr(self, '_nested_views', {})
            if is_view:
                for off in sorted(offsets):
                    typ = offsets[off]
                    if var in self.view_types:
                        old = self.view_types[var][1].get(off)
                        if old is not None and ('*' in old or old.startswith(('Vcall_', 'FnPtr_', 'GenVfn_', 'GenFp_', 'GenCode'))):
                            continue
                        self._set_view_field_type(var, off, typ)
                    rec = getattr(self, '_nested_views', {}).get(('var', var))
                    if rec is not None:
                        old = rec['fields'].get(off)
                        if old is not None and ('*' in old or old.startswith(('Vcall_', 'FnPtr_', 'GenVfn_', 'GenFp_', 'GenCode'))):
                            continue
                        self._set_struct_field_type_by_name(rec['type'], off, typ)
            else:
                # Scalar pointer parameter: only retype when width matches unsigned load.
                kinds = set(offsets.values())
                target = 'u16' if 'u16' in kinds else ('u8' if 'u8' in kinds else None)
                if target:
                    self._set_pointer_pointee_unsigned(var, target)
        for (pidx, path), offsets in nested.items():
            if pidx >= len(params) or not path:
                continue
            var = params[pidx]
            roots = []
            if var in self.view_types:
                roots.append(self.view_types[var][0])
            rec = getattr(self, '_nested_views', {}).get(('var', var))
            if rec is not None and rec['type'] not in roots:
                roots.append(rec['type'])
            for root in roots:
                for off in sorted(offsets):
                    self._set_struct_field_unsigned_path(root, path, off, offsets[off])
        self._promote_unsigned_locals()

    def _set_struct_field_unsigned_path(self, root_sname, path, off, typ):
        cur = root_sname
        for step in path:
            fmap = self._struct_fields_map(cur)
            fts = fmap.get(step)
            if not fts:
                return False
            target = None
            for t in sorted(fts):
                if '*' in t:
                    base = t.replace('*', '').strip()
                    if base in {r.get('type') for r in getattr(self, '_nested_views', {}).values()} or \
                       any(sn == base for sn, _p, _e in self.new_structs):
                        target = base
                        break
            if target is None:
                return False
            cur = target
        return self._set_struct_field_type_by_name(cur, off, typ)

    def _recover_missing_call_args(self, target_addr, nparams):
        """Recover dropped args for thunk calls from the EBOOT call-site registers."""
        try:
            from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
            from capstone.mips import MIPS_OP_REG, MIPS_OP_IMM, MIPS_OP_MEM
        except Exception:
            return None
        if INPUTS is None:
            return None
        size = self.fmeta.get('size') or 0
        if not size:
            return None
        code = INPUTS.code_bytes(self.addr, size)
        if not code:
            return None
        md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
        md.detail = True
        try:
            insns = list(md.disasm(code, self.addr))
        except Exception:
            return None
        params = list(self.param_names.values())
        desc = {}
        for i, r in enumerate(('a0', 'a1', 'a2', 'a3')):
            if i < len(params):
                desc[r] = ('arg', params[i], 0)
        branch_likely = {'beqzl', 'beql', 'bnel', 'bnezl', 'blezl', 'bgtzl', 'bltzl', 'bgezl'}
        skip_delay = False
        found = []

        def expr_of(d):
            if d is None:
                return None
            if d[0] == 'arg':
                return c_ast.ID(d[1]) if d[2] == 0 else None
            if d[0] == 'field':
                var, off = d[1], d[2]
                for n in walk(self.fd.body):
                    if isinstance(n, c_ast.StructRef) and id(n) in getattr(self, 'member_meta', {}):
                        vn, o = self.member_meta[id(n)]
                        if vn == var and o == off and isinstance(n.field, c_ast.ID):
                            return c_ast.StructRef(c_ast.ID(var), n.type, c_ast.ID(n.field.name))
                if var in self.view_types:
                    sname, fields = self.view_types[var]
                    if off in fields:
                        fmap = self._struct_fields_map(sname)
                        fts = fmap.get(off) or {fields[off]}
                        fname = field_member_name(off, fields[off], fts)
                        return c_ast.StructRef(c_ast.ID(var), '->', c_ast.ID(fname))
                dcl = self.decls.get(var)
                if dcl is not None and isinstance(dcl.type, c_ast.PtrDecl) and off % 4 == 0:
                    return c_ast.ArrayRef(c_ast.ID(var), c_ast.Constant('u32', str(off // 4)))
            return None

        for ins in insns:
            if skip_delay:
                skip_delay = False
                continue
            m = ins.mnemonic
            ops = ins.operands
            if m in branch_likely:
                skip_delay = True
                continue
            if m in ('move', 'or', 'addu', 'daddu') and len(ops) >= 2 and ops[0].type == MIPS_OP_REG:
                dst = md.reg_name(ops[0].reg)
                if len(ops) >= 3 and ops[1].type == MIPS_OP_REG and ops[2].type == MIPS_OP_REG:
                    r1, r2 = md.reg_name(ops[1].reg), md.reg_name(ops[2].reg)
                    if r2 == 'zero' and r1 in desc:
                        desc[dst] = desc[r1]
                        continue
                    if r1 == 'zero' and r2 in desc:
                        desc[dst] = desc[r2]
                        continue
                elif len(ops) >= 2 and ops[1].type == MIPS_OP_REG and m == 'move':
                    src = md.reg_name(ops[1].reg)
                    if src in desc:
                        desc[dst] = desc[src]
                        continue
                desc.pop(dst, None)
                continue
            if m in ('addiu', 'daddiu') and len(ops) >= 3 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_REG and ops[2].type == MIPS_OP_IMM:
                dst, base, imm = md.reg_name(ops[0].reg), md.reg_name(ops[1].reg), ops[2].imm
                if base in desc and desc[base][0] == 'arg':
                    desc[dst] = ('arg', desc[base][1], desc[base][2] + imm)
                else:
                    desc.pop(dst, None)
                continue
            if m == 'lw' and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_MEM:
                dst = md.reg_name(ops[0].reg)
                base = md.reg_name(ops[1].mem.base)
                disp = ops[1].mem.disp
                if base in desc and desc[base][0] == 'arg':
                    desc[dst] = ('field', desc[base][1], desc[base][2] + disp)
                else:
                    desc.pop(dst, None)
                continue
            if m == 'jal' and ops and ops[0].type == MIPS_OP_IMM:
                if ops[0].imm == target_addr:
                    exprs = []
                    for i in range(nparams):
                        if i >= 4:
                            exprs = []
                            break
                        exprs.append(expr_of(desc.get('a%d' % i)))
                    if exprs and all(e is not None for e in exprs):
                        found.append(exprs)
                for r in ('a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'):
                    desc.pop(r, None)
                continue
            if m.startswith(('j', 'b')) or m in ('sw', 'sb', 'sh', 'swl', 'swr', 'swc1', 'nop'):
                continue
            if ops and ops[0].type == MIPS_OP_REG:
                desc.pop(md.reg_name(ops[0].reg), None)
        if not found:
            return None
        return found[0]

    def sync_nested_view_fields(self):
        """Copy decomp-derived field widths/floats from param views into nested var views."""
        if not hasattr(self, '_nested_views'):
            return
        widths = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4,
                  'float': 4, 'u64': 8, 's64': 8}
        for var, (top_sname, top_fields) in list(self.view_types.items()):
            rec = self._nested_views.get(('var', var))
            if rec is None:
                continue
            sname = rec['type']
            cur = self._struct_fields_map(sname)
            for off, ft in sorted(top_fields.items()):
                if off not in rec['fields'] and off not in cur:
                    if '*' not in ft:
                        self._set_struct_field_type_by_name(sname, off, ft)
                    continue
                old = rec['fields'].get(off)
                if old is None or '*' in old:
                    continue
                if ft.startswith('float') and not old.startswith('float'):
                    self._set_struct_field_type_by_name(sname, off, 'float')
                elif widths.get(ft, 4) < widths.get(old, 4):
                    self._set_struct_field_type_by_name(sname, off, ft)
            # keep nested struct sorted/complete
            for i, (sn, placed, end) in enumerate(self.new_structs):
                if sn == sname:
                    newp = sorted(rec['fields'].items())
                    newend = max((o + (4 if '*' in t else type_size_str(t)) for o, t in newp), default=end)
                    self.new_structs[i] = (sn, newp, newend)
                    break

    def _arith_scale(self, e):
        if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
            if id(e) in getattr(self, '_byte_ptr_casts', set()):
                return self._arith_scale(e.expr)
            tt = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            txt = ctype_text(tt).replace(' ', '')
            if '**' in txt:
                return 4
            if txt in ('void*', 'u8*', 's8*', 'char*', 'undefined*', 'undefined1*'):
                return 1
            base = txt.replace('*', '').strip()
            if base in ('u16', 's16', 'u32', 's32', 'u64', 's64', 'float', 'double', 'int'):
                return type_size_str(('u64' if base == 'u64' else 's64' if base == 's64' else 'u32' if base in ('u32','s32','float','int') else 'u16' if base in ('u16','s16') else base))
            return 4
        if isinstance(e, c_ast.ID):
            txt = self.orig_types.get(e.name, '')
            if '*' in txt:
                if txt.count('*') >= 2:
                    return 4
                base = txt.replace('*', '').strip()
                if base in ('u8', 's8', 'void', 'char', 'undefined', 'undefined1', 'code', 'GenCode'):
                    return 1
                return type_size_str(base) if base in ('u16', 's16', 'u32', 's32', 'u64', 's64', 'float', 'double') else 4
            return 1
        if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-'):
            sl = self._arith_scale(e.left)
            if sl != 1:
                return sl
            return self._arith_scale(e.right)
        if isinstance(e, (c_ast.StructRef, c_ast.ArrayRef, c_ast.UnaryOp)):
            g = getattr(self, '_ghidra_member_type', {}).get(id(e))
            if g is not None and '*' not in g:
                # Ghidra loaded an integer here (`n * 0xa8 + *(int *)(p + 0x34)`, 0x899a8): its arithmetic is in
                # bytes even after a later pass retypes the member as a struct pointer
                return 1
            tt = self._type_text_of(e)
            if tt and '*' in tt:
                if tt.count('*') >= 2:
                    return 4
                base = tt.replace('*', '').strip()
                if base in ('u8', 's8', 'void', 'char', 'undefined', 'undefined1', 'code', 'GenCode'):
                    return 1
                if base in ('u16', 's16'):
                    return 2
                if base in ('u32', 's32', 'float', 'double', 'int'):
                    return 4
                return 4
            return 1
        if isinstance(e, c_ast.UnaryOp) and e.op == '&':
            return 1
        return 1

    def fixup_byte_pointer_arith(self):
        """Make address arithmetic explicitly byte-addressed on typed object pointers."""
        self.decls = self.collect_decls()
        if not hasattr(self, '_byte_ptr_casts'):
            self._byte_ptr_casts = set()
        def void_cast(e):
            cast = self._void_cast(e)
            self._byte_ptr_casts.add(id(cast))
            return cast
        def u8_cast(e):
            return c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['u8'])))), expr=e)
        def s32_cast(e):
            return c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['s32']))), expr=e)
        def scaled(e, scale):
            if scale == 1:
                return e
            c = self._const_off(e)
            if c is not None:
                v = c * scale
                if v < 0:
                    return c_ast.UnaryOp('-', c_ast.Constant('int', str(-v)))
                return c_ast.Constant('int', str(v))
            return c_ast.BinaryOp('*', e, c_ast.Constant('int', str(scale)))
        def u32_cast(e):
            return c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['u32']))), expr=e)
        def ptradd(ptr, delta, minus=False):
            ptt = self._type_text_of(ptr)
            if not ptt or '*' not in ptt:
                ptt = self.ptr_key(ptr)
            if not ptt or '*' not in ptt:
                ptt = 'void *'
            try:
                tn = c_ast.Typename(name=None, quals=[], align=None, type=ctype_node(ptt))
            except Exception:
                tn = c_ast.Typename(name=None, quals=[], align=None,
                    type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                        type=c_ast.IdentifierType(['void']))))
            cast = c_ast.Cast(to_type=tn, expr=c_ast.BinaryOp('-' if minus else '+', u32_cast(ptr), delta))
            self._byte_ptr_casts.add(id(cast))
            return cast
        def already_byte_ptr(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                txt = ctype_text(e.to_type).replace(' ', '')
                if txt in ('void*', 'u8*', 's8*', 'char*'):
                    return True
            return False
        def strict_byte_ptr(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                txt = ctype_text(e.to_type).replace(' ', '')
                if txt in ('u8*', 's8*', 'char*'):
                    return True
            return False
        for _ in range(12):
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.BinaryOp) or n.op not in ('+', '-'):
                    continue
                lp = self.expr_ptr(n.left)
                rp = self.expr_ptr(n.right)
                newnode = None
                low_ids = getattr(self, '_low_lit_ids', set())
                if n.op == '+' and id(n.left) in low_ids and rp:
                    newnode = ptradd(n.right, n.left)
                elif n.op == '+' and id(n.right) in low_ids and lp:
                    newnode = ptradd(n.left, n.right)
                elif n.op == '-' and lp and rp:
                    if not (strict_byte_ptr(n.left) and strict_byte_ptr(n.right)):
                        newnode = s32_cast(c_ast.BinaryOp('-', u8_cast(n.left), u8_cast(n.right)))
                elif n.op == '-' and rp and not lp and not already_byte_ptr(n.right):
                    newnode = s32_cast(c_ast.BinaryOp('-', u8_cast(n.left), u8_cast(n.right)))
                elif lp and not rp and n.op == '-':
                    if not already_byte_ptr(n.left):
                        newnode = ptradd(n.left, scaled(n.right, self._arith_scale(n.left)), minus=True)
                elif lp and not rp:
                    if not already_byte_ptr(n.left):
                        newnode = ptradd(n.left, scaled(n.right, self._arith_scale(n.left)))
                elif rp and not lp:
                    if not already_byte_ptr(n.right):
                        newnode = ptradd(n.right, scaled(n.left, self._arith_scale(n.right)))
                if newnode is not None:
                    self.replace_recursive(self.fd.body, lambda x, old=n, new=newnode: new if x is old else x)
                    changed = True
                    break
            if not changed:
                break
        self.decls = self.collect_decls()

    def lower_srem(self):
        """Lower signed '%' to an Allegrex-safe helper (no divide-by-zero trap)."""
        self.decls = self.collect_decls()
        for _ in range(8):
            changed = False
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.BinaryOp) and n.op == '%':
                    lt = self.scalar_expr_type(n.left)
                    rt = self.scalar_expr_type(n.right)
                    if lt == 'float' or rt == 'float':
                        continue
                    if lt in ('s32', None) or rt in ('s32', None):
                        call = c_ast.FuncCall(c_ast.ID('GenSrem'), c_ast.ExprList([n.left, n.right]))
                        self.replace_recursive(self.fd.body, lambda x, old=n, new=call: new if x is old else x)
                        changed = True
                        break
            if not changed:
                break

    def transform_calls(self):
        parent = self.build_parent_map()
        decls = self.collect_decls()
        self.decls = decls
        # refresh data pointer names canonical? IDs already replaced; add mapped symbols with void* decl
        data_ptrs = set()
        for ex in self.externs:
            mm = re.match(r'extern\s+void\s*\*\s*(\w+);', ex)
            if mm: data_ptrs.add(mm.group(1))
        for ex in self.externs:
            mm = re.match(r'extern\s+u8\s+(\w+)\[\];', ex)
            if mm: data_ptrs.add(mm.group(1))
        calls = [n for n in walk(self.fd.body) if isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID)]
        for node in calls:
            old = node.name.name
            if old == self.name or old.startswith(('__builtin_', 'gt_fpu_')) or old in ('GenSqrtF', 'GenAbsF', 'GenSrem', 'GenBitsF32',
                    'GenClz', 'GenCacheOp', 'GenSync', 'GenLoadLE', 'GenStoreLE', 'GenTrap', 'GenPmfLookupPtr', 'GenPmfFromU32', 'GenNegF', 'GenAddF', 'GenSubF', 'GenMulF', 'GenDivF',
                    'gt_fpu_trunc_w', 'gt_fpu_cvt_s_w', 'gt_u32_from_ptr'):
                continue
            target_addr = None
            for ce in (self.row.get('callees') or []):
                if ce.get('name') == old:
                    try:
                        target_addr = int(ce['addr'], 16)
                    except Exception:
                        target_addr = None
                    break
            if target_addr is None:
                m = re.search(r'_([0-9a-fA-F]{8})$', old)
                if m:
                    target_addr = int(m.group(1), 16)
            is_import = (old in IMPORT_NAMES) and target_addr is None
            if not is_import and target_addr is None:
                raise RuntimeError('unknown callee ' + old)
            args = node.args.exprs if (node.args is not None and node.args.exprs is not None) else []
            if target_addr == self.addr or old == self.old_fn:
                fparams = self.fd.decl.type.args.params if self.fd.decl.type.args else []
                args = list(args)
                if len(args) > len(fparams):
                    args = args[:len(fparams)]
                elif len(args) < len(fparams):
                    for i in range(len(args), len(fparams)):
                        pd = fparams[i]
                        nm = getattr(pd, 'name', None)
                        if nm:
                            args.append(c_ast.ID(nm))
                        else:
                            args.append(c_ast.Constant('int', '0'))
                newargs = []
                for a, d in zip(args, fparams):
                    pt = ctype_text(d.type)
                    if '*' in pt and self.expr_ptr(a):
                        at = self.ptr_key(a)
                        if at is None or self._norm_type(pt) != self._norm_type(at):
                            tn = c_ast.Typename(name=None, quals=[], align=None, type=ctype_node(pt))
                            a = c_ast.Cast(to_type=tn, expr=a)
                    newargs.append(a)
                node.args = c_ast.ExprList(newargs)
                node.name = c_ast.ID(self.name)
                continue
            def hint_of(a):
                return self.hint_expr(a)
            def fmt_param(txt, name):
                t = self._norm_type(txt)
                m = re.match(r'^(.*?)(\*+)$', t)
                if m:
                    return m.group(1) + ' ' + m.group(2) + name
                return t + ' ' + name
            def pname_for(txt, i):
                if '*' in txt:
                    return 'object' if i == 1 else 'object%d' % i
                if txt.startswith('float') or txt.startswith('double'):
                    return 'fvalue' if i == 1 else 'fvalue%d' % i
                return 'value' if i == 1 else 'value%d' % i
            def sig_params(types):
                if not types:
                    return 'void'
                return ', '.join(fmt_param(t, pname_for(t, i + 1)) for i, t in enumerate(types))
            def ptype_for_arg(arg, p, h):
                pn = self._norm_type(p) if p else ''
                if h == 'float':
                    return 'float'
                if h != 'void *':
                    if p and '*' not in p:
                        return self._norm_type(p)
                    return 'u32'
                # pointer-valued argument
                ak = self.ptr_key(arg)
                if p and '*' in p:
                    if pn and pn != 'void*' and ak and self._ptr_compatible(pn, ak):
                        return pn
                    return 'void *'
                if ak is None:
                    return 'u32'
                return 'void *'
            hints = [hint_of(a) for a in args]
            if is_import:
                base_ret, base_params = 'void', []
                # imports: use call hints; return based on usage
                usage = self.call_usage(node, parent)
                if usage == 'pointer': ret = 'void *'
                elif usage == 'float': ret = 'float'
                elif usage == 'ignored': ret = 'void'
                else: ret = 'u32'
                params = []
                for a, h in zip(args, hints):
                    params.append('float' if h == 'float' else ('void *' if h == 'void *' else 'u32'))
                sym = old
                key = ('imp', old, ret, tuple(params))
                if key not in CALLEE_REG:
                    if any(k[0] == 'imp' and k[1] == old for k in CALLEE_REG):
                        raise RuntimeError('import signature conflict ' + old)
                    CALLEE_REG[key] = sym
                else:
                    sym = CALLEE_REG[key]
                self.externs.append('extern %s %s(%s);' % (ret, sym, sig_params(params)))
                if not hasattr(self, 'call_param_types'):
                    self.call_param_types = {}
                self.call_param_types[id(node)] = list(params)
                node.name = c_ast.ID(sym)
                continue
            # numeric callee
            try:
                base_ret, base_params = get_callee_sig(target_addr)
            except Exception:
                base_ret, base_params = 'void', None
            if base_params is not None and len(args) < len(base_params):
                recovered = self._recover_missing_call_args(target_addr, len(base_params))
                if recovered and len(recovered) == len(base_params):
                    args = recovered
                    node.args = c_ast.ExprList(args)
                    hints = [hint_of(a) for a in args]
            rm = RETMASK.get(target_addr) if RETMASK is not None else None
            if rm == 4:
                base_ret = 'float'
            elif rm is not None and (rm & 1) and not (rm & 4):
                if base_ret and 'float' in base_ret:
                    base_ret = 'u32'
            usage = self.call_usage(node, parent)
            if base_params is not None and len(base_params) == len(args):
                params = []
                for a, p, h in zip(args, base_params, hints):
                    p_is_ptr = '*' in p
                    arg_is_ptr = (isinstance(a, c_ast.StructRef) or self.expr_ptr(a)
                                  or self.ptr_key(a) is not None)
                    if h == 'float':
                        params.append('float')
                    elif h == 'void *':
                        params.append(ptype_for_arg(a, p, h))
                    elif p_is_ptr:
                        if arg_is_ptr:
                            params.append(ptype_for_arg(a, p, 'void *'))
                        else:
                            params.append('u32')
                    elif arg_is_ptr:
                        params.append(ptype_for_arg(a, p, 'void *'))
                    else:
                        params.append(self._norm_type(p))
            else:
                params = []
                for a, h in zip(args, hints):
                    arg_is_ptr = (isinstance(a, c_ast.StructRef) or self.expr_ptr(a)
                                  or self.ptr_key(a) is not None)
                    if h == 'float':
                        params.append('float')
                    elif h == 'void *':
                        params.append(ptype_for_arg(a, None, h))
                    elif arg_is_ptr:
                        params.append(ptype_for_arg(a, None, 'void *'))
                    else:
                        params.append('u32')
            if usage == 'pointer':
                ret = 'void *'
            elif usage == 'float':
                ret = 'float'
            elif usage == 'ignored':
                ret = base_ret if base_ret else 'void'
                if ret not in ('void',) and '*' in ret:
                    ret = 'void'  # ignored pointer return can stay void? safer keep declared? use void
                elif ret == 'void':
                    ret = 'void'
            else:
                # scalar used
                if base_ret and base_ret not in ('void',) and '*' not in base_ret:
                    ret = base_ret
                else:
                    ret = 'u32'
            if ret == 'void *' and 'void *' in params:
                pass
            # float/pointer argument propagation
            for a, p in zip(args, params):
                if p.startswith('float'):
                    self._floatify_expr(a)
                elif '*' in p:
                    self._pointerify_expr(a, p)
            if ret == 'float':
                par = parent.get(id(node))
                if isinstance(par, c_ast.Assignment) and par.rvalue is node:
                    self._floatify_expr(par.lvalue)
                elif isinstance(par, c_ast.Return):
                    pass
            key = ('fn', target_addr, ret, tuple(params))
            if key not in CALLEE_REG:
                sym = direct_callee_symbol(target_addr, ret, params)
                CALLEE_REG[key] = sym
            sym = CALLEE_REG[key]
            self.externs.append('extern %s %s(%s);' % (ret, sym, sig_params(params)))
            if not hasattr(self, 'call_param_types'):
                self.call_param_types = {}
            self.call_param_types[id(node)] = list(params)
            node.name = c_ast.ID(sym)

    def expr_ptr(self, e):
        if e is None: return False
        if isinstance(e, c_ast.UnaryOp) and e.op == '&': return True
        if isinstance(e, c_ast.ID):
            if e.name.startswith(('gen_func_', 'gen_label_', 'gen_code_')): return True
            if e.name in self.view_types or e.name in getattr(self, 'data_ptr_names', set()): return True
            d = self.decls.get(e.name)
            if d is not None and isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)): return True
            ty, arr = self.extern_type_for(e.name)
            if ty and ('*' in ty or arr): return True
            return False
        if isinstance(e, c_ast.Cast):
            if is_pointer_type(e.to_type) or is_func_ptr_type(e.to_type): return True
            return False
        if isinstance(e, c_ast.StructRef):
            if id(e) in getattr(self, 'expr_ptrs', set()): return True
            tt = self._field_type_text(e)
            if tt is not None:
                return '*' in tt
            ft = self.frame_type(e)
            if ft is not None:
                return ft == 'void *'
            return False
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            tt = self._type_text_of(e)
            return bool(tt and '*' in tt)
        if isinstance(e, c_ast.ArrayRef):
            tt = self._type_text_of(e)
            if tt is not None:
                return '*' in tt
            return self.hint_expr(e) == 'void *'
        if isinstance(e, c_ast.BinaryOp):
            if e.op in ('+','-'):
                lp, rp = self.expr_ptr(e.left), self.expr_ptr(e.right)
                if e.op == '-' and lp and rp:
                    return False
                return lp or rp
            return False
        if isinstance(e, c_ast.FuncCall):
            if isinstance(e.name, c_ast.ID):
                for ex in self.externs:
                    mm = re.match(r'extern\s+(.+?)\s+' + re.escape(e.name.name) + r'\s*\(', ex)
                    if mm:
                        return '*' in mm.group(1)
                m = re.search(r'_([0-9a-fA-F]{8})$', e.name.name)
                if m:
                    try:
                        ret, _ = get_callee_sig(int(m.group(1),16))
                        if '*' in ret: return True
                    except Exception: pass
                return False
            try:
                pm = self.build_parent_map()
                rt = self._vt_ret_type(e, pm, self.decls)
                if rt and '*' in rt:
                    return True
            except Exception:
                pass
            return False
        return False

    def validate_conversions(self):
        def u32_typename():
            return c_ast.Typename(name=None, quals=[], align=None,
                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType(['u32'])))
        def u32_cast(e):
            return c_ast.Cast(to_type=u32_typename(), expr=e)
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.Cast):
                # explicit pointer/int casts are emitted with diagnostic pragmas;
                # on the 32-bit guest they are exact word operations.
                continue
            if isinstance(n, c_ast.BinaryOp):
                if n.op == '+' and self.expr_ptr(n.left) and self.expr_ptr(n.right):
                    n.left = u32_cast(n.left)
                    n.right = u32_cast(n.right)
                elif n.op in ('>>', '<<', '&', '|', '^'):
                    if self.expr_ptr(n.left):
                        n.left = u32_cast(n.left)
                    if self.expr_ptr(n.right):
                        n.right = u32_cast(n.right)
                elif n.op in ('==', '!=', '<', '<=', '>', '>='):
                    pl, pr = self.expr_ptr(n.left), self.expr_ptr(n.right)
                    if pl != pr:
                        other = n.right if pl else n.left
                        if n.op in ('<', '<=', '>', '>=') or not isinstance(other, c_ast.Constant):
                            if pl:
                                n.left = u32_cast(n.left)
                            else:
                                n.right = u32_cast(n.right)
            if isinstance(n, c_ast.UnaryOp) and n.op in ('~',) and self.expr_ptr(n.expr):
                n.expr = u32_cast(n.expr)
        # unconditional self recursion (thunk decomp bug)
        calls = [n for n in walk(self.fd.body) if isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID) and n.name.name == self.name]
        if calls and len(self.fd.body.block_items or []) <= 2:
            # if first/only statement is the self call
            for it in self.fd.body.block_items or []:
                if isinstance(it, c_ast.FuncCall) and isinstance(it.name, c_ast.ID) and it.name.name == self.name:
                    raise RuntimeError('unconditional self recursion')

    def check_known_ids(self):
        known = set()
        for n in walk(self.fd):
            if isinstance(n, c_ast.Decl) and n.name:
                known.add(n.name)
        known.add(self.name)
        known.update(self.param_names.values())
        for ex in self.externs:
            m = re.search(r'\b(\w+)\s*(?:\[|;|\()', ex.split(None, 2)[2] if len(ex.split(None, 2)) > 2 else ex)
            if m: known.add(m.group(1))
            # extern decl symbol name: find last identifier before ( or ; or [
            mm = re.search(r'(\w+)\s*(?:\(|;|\[)', ex)
            if mm: known.add(mm.group(1))
        # call names already replaced but externs include them; declarations include callee names too
        parent = {}
        for n in walk(self.fd):
            for _, ch in n.children():
                if isinstance(ch, list):
                    for x in ch:
                        if x is not None: parent[id(x)] = n
                elif ch is not None:
                    parent[id(ch)] = n
        for n in walk(self.fd):
            if isinstance(n, c_ast.ID):
                if n.name in known or n.name in ('NULL', 'sizeof') or n.name.startswith(('__builtin_', 'gt_fpu_')) or n.name in ('GenSqrtF', 'GenAbsF', 'GenSrem', 'GenBitsF32',
                        'GenClz', 'GenCacheOp', 'GenSync', 'GenLoadLE', 'GenStoreLE', 'GenTrap', 'GenPmfLookupPtr', 'GenPmfFromU32', 'GenNegF', 'GenAddF', 'GenSubF', 'GenMulF', 'GenDivF',
                        'gt_fpu_trunc_w', 'gt_fpu_cvt_s_w', 'gt_fpu_round_w', 'gt_fpu_ceil_w', 'gt_fpu_floor_w', 'gt_fpu_cvt_w',
                        'gt_u32_from_ptr'):
                    continue
                par = parent.get(id(n))
                if isinstance(par, c_ast.StructRef) and par.field is n:
                    continue
                raise RuntimeError('unknown id ' + n.name)

    def _const_off(self, e):
        if isinstance(e, c_ast.UnaryOp) and e.op == '-':
            c = const_int(e.expr)
            if c is not None:
                return -c
        if isinstance(e, c_ast.UnaryOp) and e.op == '+':
            return self._const_off(e.expr)
        return const_int(e)

    def _set_view_field_type(self, vn, off, ft):
        if vn in self.view_types:
            sname, fields = self.view_types[vn]
            fields[off] = ft
        for mid, meta in getattr(self, 'member_meta', {}).items():
            if meta[0] == vn and meta[1] == off:
                self.expr_types[mid] = ft
                if '*' in ft:
                    self.expr_ptrs.add(mid)
                else:
                    self.expr_ptrs.discard(mid)
        sname = self.view_types[vn][0] if vn in self.view_types else ('LocalView_%s_%s' % (self.a8, vn))
        for i, (sn, placed, end) in enumerate(self.new_structs):
            if sn == sname:
                newp = [(o, ft if (o == off and not t.startswith('Vtable_')) else t) for o, t in placed]
                if not any(o == off and t == ft for o, t in newp):
                    newp.append((off, ft))
                    newp.sort()
                newend = max((o + (4 if '*' in t else type_size_str(t)) for o, t in newp), default=end)
                self.new_structs[i] = (sn, newp, newend)
                break

    def _promote_decl_u8ptr(self, name):
        d = self.decls.get(name)
        if d is None:
            return
        d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
            declname=None, quals=[], align=None,
            type=c_ast.IdentifierType(['u8'])))
        set_typename_declname(d.type, d.name)

    def build_nested_views(self):
        self._nested_views = {}
        for _ in range(8):
            changed = False
            parent = self.build_parent_map()
            for n in walk(self.fd.body):
                if not (isinstance(n, c_ast.UnaryOp) and n.op == '*'):
                    continue
                par = parent.get(id(n))
                if isinstance(par, c_ast.FuncCall) and par.name is n:
                    continue
                inner = n.expr
                if id(n) in getattr(self, 'plain_deref_ids', set()):
                    continue
                if not isinstance(inner, c_ast.Cast) and isinstance(inner, c_ast.ID):
                    dd = self.decls.get(inner.name)
                    if dd is not None and isinstance(dd.type, c_ast.PtrDecl):
                        continue
                cast_type = None
                if isinstance(inner, c_ast.Cast) and (is_pointer_type(inner.to_type) or is_func_ptr_type(inner.to_type)):
                    t = inner.to_type
                    cast_type = ptr_pointee(t)
                    if cast_type is None:
                        tt = t.type if isinstance(t, c_ast.Typename) else t
                        cast_type = ptr_pointee(tt)
                    base = inner.expr
                else:
                    base = inner
                base = self._strip_ptr_casts(base)
                off = 0
                ptr_expr = None
                if isinstance(base, c_ast.BinaryOp) and base.op in ('+', '-'):
                    c = self._const_off(base.right)
                    if c is not None:
                        off = c; ptr_expr = base.left
                    else:
                        c = self._const_off(base.left)
                        if c is not None and base.op == '+':
                            off = c; ptr_expr = base.right
                else:
                    ptr_expr = base
                if ptr_expr is None or off < 0:
                    continue
                ptr_expr = self._strip_ptr_casts(ptr_expr)
                if isinstance(ptr_expr, c_ast.BinaryOp):
                    continue
                key = None
                storage_ok = False
                if isinstance(ptr_expr, c_ast.StructRef):
                    if id(ptr_expr) in getattr(self, 'member_meta', {}):
                        vn, foff = self.member_meta[id(ptr_expr)]
                        key = ('member', vn, foff)
                        storage_ok = True
                    elif (isinstance(ptr_expr.name, c_ast.ID) and
                          ptr_expr.name.name == getattr(self, 'frame_var', None) and
                          isinstance(ptr_expr.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                        fld = ptr_expr.field.name
                        info = self.frame_fields.get(fld)
                        if info is not None and not info.get('arr'):
                            key = ('frame', fld)
                            storage_ok = True
                    elif id(ptr_expr) in getattr(self, 'expr_types', {}):
                        key = ('membernode', id(ptr_expr))
                        storage_ok = True
                elif isinstance(ptr_expr, c_ast.ArrayRef):
                    if (isinstance(ptr_expr.name, c_ast.StructRef) and
                        isinstance(ptr_expr.name.name, c_ast.ID) and
                        ptr_expr.name.name.name == getattr(self, 'frame_var', None) and
                        isinstance(ptr_expr.name.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                        fld = ptr_expr.name.field.name
                        info = self.frame_fields.get(fld)
                        if info is not None:
                            key = ('framearr', fld)
                            storage_ok = True
                    elif isinstance(ptr_expr.name, c_ast.ID) and ptr_expr.name.name in self.decls:
                        d = self.decls[ptr_expr.name.name]
                        if isinstance(d.type, c_ast.ArrayDecl):
                            key = ('arr', ptr_expr.name.name)
                            storage_ok = True
                elif isinstance(ptr_expr, c_ast.ID) and ptr_expr.name in self.decls:
                    key = ('var', ptr_expr.name)
                    storage_ok = True
                if not storage_ok:
                    continue
                # field type
                if cast_type is not None:
                    if isinstance(cast_type, c_ast.PtrDecl) or is_pointer_type(cast_type):
                        ft = 'void *'
                    else:
                        ft = ctype_text(cast_type)
                        if ft in ('?', 'void') or ft.startswith('code'):
                            ft = 'u32'
                else:
                    if isinstance(ptr_expr, c_ast.ID):
                        d = self.decls.get(ptr_expr.name)
                        if d is not None and isinstance(d.type, c_ast.PtrDecl):
                            ct = ptr_pointee(d.type)
                            if ct is not None:
                                ft = 'void *' if isinstance(ct, c_ast.PtrDecl) else ctype_text(ct)
                            else:
                                ft = 'u32'
                        else:
                            ft = 'u32'
                    else:
                        ft = 'u32'
                if key not in self._nested_views:
                    idx = len(self._nested_views) + 1
                    sname = 'NestedView_%s_%d' % (self.a8, idx)
                    self._nested_views[key] = {'type': sname, 'fields': {}}
                    self.new_structs.append((sname, [], 0))
                rec = self._nested_views[key]
                if off in rec['fields'] and rec['fields'][off] != ft:
                    oldft = rec['fields'][off]
                    if oldft == 'void *' or ft == 'void *':
                        rec['fields'][off] = 'void *'
                        ft = 'void *'
                    elif '*' in oldft and '*' in ft:
                        ft = oldft
                    elif '*' in oldft:
                        ft = oldft
                    elif '*' in ft:
                        rec['fields'][off] = ft
                    else:
                        ft = oldft
                else:
                    rec['fields'][off] = ft
                sname = rec['type']
                placed = sorted(rec['fields'].items())
                end = max((o + (4 if '*' in t else type_size_str(t)) for o, t in placed), default=0)
                for i, (sn, pl, en) in enumerate(self.new_structs):
                    if sn == sname:
                        self.new_structs[i] = (sn, placed, end)
                        break
                ptrtype = sname + ' *'
                if key[0] == 'member':
                    self._set_view_field_type(key[1], key[2], ptrtype)
                elif key[0] in ('frame', 'framearr'):
                    self.frame_fields[key[1]]['ptype'] = ptrtype
                elif key[0] == 'var':
                    d = self.decls.get(key[1])
                    if d is not None:
                        d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                            declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType([sname])))
                        set_typename_declname(d.type, d.name)
                elif key[0] == 'membernode':
                    self.expr_types[key[1]] = ptrtype
                    self.expr_ptrs.add(key[1])
                    owner = getattr(self, '_nested_node_owner', {}).get(key[1])
                    if owner is not None:
                        self._set_nested_field_type(owner[0], owner[1], ptrtype)
                elif key[0] == 'arr':
                    d = self.decls.get(key[1])
                    if d is not None and isinstance(d.type, c_ast.ArrayDecl):
                        d.type.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                            declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType([sname])))
                        set_typename_declname(d.type, d.name)
                member = c_ast.StructRef(ptr_expr, '->', c_ast.ID(field_member_name(off, ft, [ft])))
                self.expr_types[id(member)] = ft
                if ft == 'void *':
                    self.expr_ptrs.add(id(member))
                if not hasattr(self, '_nested_node_owner'):
                    self._nested_node_owner = {}
                    self._nested_field_nodes = {}
                self._nested_node_owner[id(member)] = (sname, off)
                self._nested_field_nodes.setdefault((sname, off), []).append(member)
                self.replace_recursive(self.fd.body, lambda node, m=member, old=n: m if node is old else node)
                changed = True
                break
            if not changed:
                break

    def _set_nested_field_type(self, sname, off, ft):
        for rec in self._nested_views.values():
            if rec['type'] == sname:
                rec['fields'][off] = ft
                placed = sorted(rec['fields'].items())
                end = max((o + (4 if '*' in t else type_size_str(t)) for o, t in placed), default=0)
                for i, (sn, pl, en) in enumerate(self.new_structs):
                    if sn == sname:
                        self.new_structs[i] = (sn, placed, end)
                        break
                break
        for node in getattr(self, '_nested_field_nodes', {}).get((sname, off), []):
            self.expr_types[id(node)] = ft
            if '*' in ft:
                self.expr_ptrs.add(id(node))
            else:
                self.expr_ptrs.discard(id(node))

    def fixup_bad_pointer_casts(self):
        for _ in range(8):
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.Cast):
                    continue
                if not is_pointer_type(n.to_type):
                    continue
                if is_func_ptr_type(n.to_type):
                    continue
                if self.expr_ptr(n.expr):
                    continue
                base = n.expr
                prom = False
                pe = None
                if isinstance(base, c_ast.BinaryOp) and base.op in ('+', '-'):
                    c = self._const_off(base.right)
                    if c is not None:
                        pe = base.left
                    else:
                        c = self._const_off(base.left)
                        if c is not None and base.op == '+':
                            pe = base.right
                elif not isinstance(base, c_ast.BinaryOp):
                    pe = base
                if pe is not None:
                    pe = self._strip_ptr_casts(pe)
                    if isinstance(pe, c_ast.StructRef):
                        if id(pe) in getattr(self, 'member_meta', {}):
                            vn, foff = self.member_meta[id(pe)]
                            self._set_view_field_type(vn, foff, 'u8 *')
                            prom = True
                        elif (isinstance(pe.name, c_ast.ID) and
                              pe.name.name == getattr(self, 'frame_var', None) and
                              isinstance(pe.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                            info = self.frame_fields.get(pe.field.name)
                            if info is not None and not info.get('arr'):
                                info['ptype'] = 'u8 *'
                                prom = True
                    elif isinstance(pe, c_ast.ArrayRef):
                        if (isinstance(pe.name, c_ast.StructRef) and
                            isinstance(pe.name.name, c_ast.ID) and
                            pe.name.name.name == getattr(self, 'frame_var', None) and
                            isinstance(pe.name.field, c_ast.ID)):
                            info = self.frame_fields.get(pe.name.field.name)
                            if info is not None:
                                info['ptype'] = 'u8 *'
                                prom = True
                        elif isinstance(pe.name, c_ast.ID) and pe.name.name in self.decls:
                            d = self.decls[pe.name.name]
                            if isinstance(d.type, c_ast.ArrayDecl):
                                d.type.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                    declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['u8'])))
                                prom = True
                    elif isinstance(pe, c_ast.ID) and pe.name in self.decls:
                        d = self.decls[pe.name]
                        if not isinstance(d.type, c_ast.PtrDecl):
                            self._promote_decl_u8ptr(pe.name)
                            prom = True
                if prom:
                    pmap = self.build_parent_map()
                    par = pmap.get(id(n))
                    if isinstance(par, c_ast.UnaryOp) and par.op == '*':
                        continue
                    # normalize the cast target to void * to avoid alignment casts
                    n.to_type = c_ast.Typename(name=None, quals=[], align=None,
                        type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType(['void']))))
                    changed = True
                    break
                # direct function call returning pointer (extern already says void *)
                if isinstance(base, c_ast.FuncCall):
                    if isinstance(base.name, c_ast.ID):
                        for ex in self.externs:
                            if re.match(r'extern\s+void \*\s*' + re.escape(base.name.name) + r'\s*\(', ex):
                                n.to_type = c_ast.Typename(name=None, quals=[], align=None,
                                    type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['void']))))
                                changed = True
                                break
                        if changed:
                            break
            if not changed:
                break

    def fixup_pointer_arith(self):
        if not hasattr(self, 'view_elem_size'):
            return
        for _ in range(6):
            parent = self.build_parent_map()
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.BinaryOp) or n.op not in ('+', '-'):
                    continue
                v = None
                other = None
                swapped = False
                if isinstance(n.left, c_ast.ID) and n.left.name in self.view_types:
                    v = n.left.name; other = n.right
                elif n.op == '+' and isinstance(n.right, c_ast.ID) and n.right.name in self.view_types:
                    v = n.right.name; other = n.left; swapped = True
                if v is None:
                    continue
                # both pointer operands: pointer difference, leave for now
                if self.expr_ptr(other) or (isinstance(other, c_ast.ID) and other.name in self.view_types):
                    continue
                size = self.view_elem_size.get(v, 1)
                u8cast = c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                    type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                        type=c_ast.IdentifierType(['u8'])))), expr=c_ast.ID(v))
                if not hasattr(self, '_byte_ptr_casts'):
                    self._byte_ptr_casts = set()
                self._byte_ptr_casts.add(id(u8cast))
                c = self._const_off(other)
                if c is not None:
                    val = c * size
                    if val < 0:
                        newother = c_ast.UnaryOp('-', c_ast.Constant('int', str(-val)))
                    else:
                        newother = c_ast.Constant('int', hex(val) if val >= 10 else str(val))
                else:
                    if size == 1:
                        newother = other
                    else:
                        newother = c_ast.BinaryOp('*', other, c_ast.Constant('int', str(size)))
                if c is not None and n.op == '+' and not swapped and val >= 0:
                    fields = self.view_types[v][1]
                    if val in fields:
                        member = c_ast.StructRef(
                            c_ast.ID(v), '->', c_ast.ID(field_member_name(val, fields[val], [fields[val]])))
                        self.member_meta[id(member)] = (v, val)
                        self.expr_types[id(member)] = fields[val]
                        if '*' in fields[val]:
                            self.expr_ptrs.add(id(member))
                        newnode = c_ast.UnaryOp('&', member)
                    else:
                        newnode = c_ast.BinaryOp('+', u8cast, newother)
                elif n.op == '-' and v is not None and not swapped:
                    newnode = c_ast.BinaryOp('-', u8cast, newother)
                elif n.op == '+' and not swapped:
                    newnode = c_ast.BinaryOp('+', u8cast, newother)
                elif swapped:
                    newnode = c_ast.BinaryOp('+', u8cast, newother)
                else:
                    continue
                self.replace_recursive(self.fd.body, lambda x, old=n, new=newnode: new if x is old else x)
                changed = True
                break
            if not changed:
                break

    def _set_struct_field_type(self, node, ft):
        if isinstance(node, c_ast.StructRef):
            if id(node) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(node)]
                if vn in self.view_types:
                    old = self.view_types[vn][1].get(off)
                    if old is not None and old != ft and '*' in old and not old.startswith('Vtable_'):
                        self._set_view_field_type(vn, off, ft)
                        return True
            if (isinstance(node.name, c_ast.ID) and
                    node.name.name == getattr(self, 'frame_var', None) and
                    isinstance(node.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(node.field.name)
                if info is not None and info.get('ptype') != ft and '*' in info.get('ptype', ''):
                    info['ptype'] = ft
                    return True
        return False

    def promote_pointer_targets(self):
        struct_names = set(sname for sname, _, _ in self.new_structs)
        for _ in range(5):
            changed = False
            self.decls = self.collect_decls()
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.Assignment):
                    continue
                l, r = n.lvalue, n.rvalue
                if isinstance(l, c_ast.ID):
                    d = self.decls.get(l.name)
                    if d is not None and isinstance(d.type, c_ast.PtrDecl):
                        tk = self._norm_type(ctype_text(d.type))
                        m = re.match(r'^((?:GenObj|LocalView|Arg\d+Object|VtableObject)\w*)\*$', tk)
                        if m and m.group(1) in struct_names:
                            ft = m.group(1) + ' *'
                            def is_vt_field(rn):
                                if id(rn) in getattr(self, 'member_meta', {}):
                                    vn, off = self.member_meta[id(rn)]
                                    old = self.view_types.get(vn, (None, {}))[1].get(off, '')
                                    return old.startswith(('Vtable_', 'GenVt_')) and not ft.startswith(('Vtable_', 'GenVt_'))
                                return False
                            for rn in self._struct_refs_in(r):
                                if is_vt_field(rn):
                                    if rn is r:
                                        tn = c_ast.Typename(name=None, quals=[], align=None,
                                            type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                type=c_ast.IdentifierType([ft[:-2].strip()]))))
                                        n.rvalue = c_ast.Cast(to_type=tn, expr=r)
                                        changed = True
                                    continue
                                if self._set_struct_field_type(rn, ft):
                                    changed = True
                elif isinstance(l, c_ast.StructRef):
                    rk = self.ptr_key(r)
                    if rk and rk.startswith(('GenObj', 'LocalView', 'Arg', 'Vtable')) and rk.endswith('*'):
                        if rk[:-1] in struct_names:
                            if self._set_struct_field_type(l, rk[:-1] + ' *'):
                                changed = True
                for rn in self._struct_refs_in(r):
                    rk = self.ptr_key(rn)
                    if rk and rk.startswith(('GenObj', 'LocalView', 'Arg', 'Vtable')) and rk.endswith('*') and rk[:-1] in struct_names:
                        if id(rn) in getattr(self, 'member_meta', {}):
                            vn, off = self.member_meta[id(rn)]
                            oldft = self.view_types.get(vn, (None, {}))[1].get(off, '')
                            if oldft.startswith(('Vtable_', 'GenVt_')) and not rk.startswith(('Vtable_', 'GenVt_')):
                                continue
                        if self._set_struct_field_type(l, rk[:-1] + ' *'):
                            changed = True
            if not changed:
                break

    def _struct_refs_in(self, e):
        out = []
        if e is None:
            return out
        for n in walk(e):
            if isinstance(n, c_ast.StructRef):
                out.append(n)
        return out

    def unify_view_structs(self):
        canon = {}
        old_to_new = {}
        for name, placed, end in self.new_structs:
            sig = (tuple(placed), end)
            if sig in canon:
                old_to_new[name] = canon[sig]
            else:
                canon[sig] = name
        if not old_to_new:
            return
        def repl_txt(txt):
            if not txt:
                return txt
            for old, new in old_to_new.items():
                txt = re.sub(r'\b' + re.escape(old) + r'\b', new, txt)
            return txt
        newlist = []
        seen = set()
        for name, placed, end in self.new_structs:
            nn = old_to_new.get(name, name)
            if nn in seen:
                continue
            seen.add(nn)
            newlist.append((nn, [(o, repl_txt(ft)) for o, ft in placed], end))
        self.new_structs = newlist
        for vn, (sname, fields) in list(self.view_types.items()):
            self.view_types[vn] = (old_to_new.get(sname, sname),
                                   {o: repl_txt(ft) for o, ft in fields.items()})
        for rec in getattr(self, '_nested_views', {}).values():
            rec['type'] = old_to_new.get(rec.get('type'), rec.get('type'))
            rec['fields'] = {o: repl_txt(ft) for o, ft in rec.get('fields', {}).items()}
        def repl_type(t):
            if isinstance(t, c_ast.IdentifierType):
                t.names = [old_to_new.get(x, x) for x in t.names]
            elif hasattr(t, 'type'):
                repl_type(t.type)
        for n in walk(self.fd):
            if isinstance(n, c_ast.Decl) and n.type is not None:
                repl_type(n.type)
            tt = getattr(n, 'to_type', None)
            if tt is not None:
                repl_type(tt)
        for info in getattr(self, 'frame_fields', {}).values():
            info['ptype'] = repl_txt(info.get('ptype', ''))
        for mid in list(getattr(self, 'expr_types', {}).keys()):
            self.expr_types[mid] = repl_txt(self.expr_types[mid])
        self.externs = [repl_txt(ex) for ex in self.externs]
        self.decls = self.collect_decls()

    def fixup_pointer_types(self):
        # view var set
        view_names = set(self.view_types.keys())
        vt = {vn: self.view_types[vn][0] for vn in view_names}
        # assignment: LHS ID view var, RHS Cast(pointer) -> retarget cast to view struct pointer
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID) and n.lvalue.name in vt:
                r = n.rvalue
                if isinstance(r, c_ast.Cast) and is_pointer_type(r.to_type) and not is_func_ptr_type(r.to_type):
                    r.to_type = c_ast.Typename(name=None, quals=[], align=None,
                        type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType([vt[n.lvalue.name]]))))
            if isinstance(n, c_ast.Assignment) and isinstance(n.rvalue, c_ast.ID) and n.rvalue.name in vt:
                # assigning view ptr to something expecting scalar ptr: wrap cast to lvalue's declared scalar ptr type? skip
                pass

        # unused params: insert (void)name; after leading declarations in top compound
        used = set()
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.ID): used.add(n.name)
        unused = [p.name for p in self.param_decls if p.name and p.name not in used]
        if unused:
            items = self.fd.body.block_items or []
            idx = 0
            while idx < len(items) and isinstance(items[idx], c_ast.Decl):
                idx += 1
            adds = []
            for nm in unused:
                adds.append(c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                    type=c_ast.TypeDecl(declname=None, quals=[], align=None, type=c_ast.IdentifierType(['void']))),
                    expr=c_ast.ID(nm)))
            self.fd.body.block_items = items[:idx] + adds + items[idx:]

    def split_mixed_locals(self):
        tracked = set(self.local_names.values())
        body = self.fd.body
        top_items = body.block_items or []
        parent = {}
        for nn in walk(body):
            for _, ch in nn.children():
                if isinstance(ch, list):
                    for x in ch:
                        if x is not None:
                            parent[id(x)] = nn
                elif ch is not None:
                    parent[id(ch)] = nn

        def linear_assign(a):
            cur = a
            while True:
                p = parent.get(id(cur))
                if p is None:
                    return False
                if p is body:
                    return True
                if isinstance(p, (c_ast.For, c_ast.While, c_ast.DoWhile)):
                    return False
                if isinstance(p, c_ast.If):
                    if p.cond is not cur:
                        return False
                if isinstance(p, c_ast.Compound) and p is not body:
                    return False
                cur = p

        assigns = collections.defaultdict(list)
        for n in walk(body):
            if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID) and n.lvalue.name in tracked:
                assigns[n.lvalue.name].append(n)
        new_decls = []
        for var, lst in list(assigns.items()):
            if len(lst) <= 1:
                continue
            if not all(linear_assign(a) for a in lst):
                continue
            orig_type = getattr(self, 'orig_local_types', {}).get(var, 'u32')
            if '*' in orig_type:
                continue
            if var in self.view_types or var in getattr(self, 'forced_view_fields', {}):
                continue
            st = {'cur': var, 'count': 0}

            def make_new(typetxt=None):
                newname = 'v_' + var
                k = 2
                while newname in self.used_names:
                    newname = 'v_%s%d' % (var, k)
                    k += 1
                self.used_names.add(newname)
                tt = (typetxt or orig_type).strip()
                if '*' in tt:
                    base = tt.replace('*', '').strip()
                    t = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                        type=c_ast.IdentifierType([base])))
                else:
                    t = ctype_node(tt)
                set_typename_declname(t, newname)
                new_decls.append(c_ast.Decl(name=newname, quals=[], align=None,
                                            storage=[], funcspec=[], type=t,
                                            init=None, bitsize=None))
                return newname

            def rhs_type(r):
                if self.expr_ptr(r):
                    tt = self._type_text_of(r)
                    if tt and '*' in tt:
                        return tt
                    return 'void *'
                return orig_type

            def trans(node):
                if node is None:
                    return
                if isinstance(node, c_ast.Assignment) and isinstance(node.lvalue, c_ast.ID) and node.lvalue.name == var:
                    trans(node.rvalue)
                    st['count'] += 1
                    rt = rhs_type(node.rvalue)
                    first_ptr = (st['count'] == 1 and '*' in rt)
                    if st['count'] == 1 and not first_ptr:
                        newname = var
                    else:
                        newname = make_new(rt)
                    node.lvalue.name = newname
                    st['cur'] = newname
                    return
                if isinstance(node, c_ast.ID) and node.name == var:
                    node.name = st['cur']
                    return
                for _, ch in node.children():
                    if isinstance(ch, list):
                        for x in ch:
                            trans(x)
                    elif ch is not None:
                        trans(ch)

            for item in top_items:
                trans(item)
        if new_decls:
            items = body.block_items
            idx = 0
            while idx < len(items) and isinstance(items[idx], c_ast.Decl):
                idx += 1
            body.block_items = items[:idx] + new_decls + items[idx:]

    def split_mixed_view_locals(self, allow_demote=True):
        """Split locals reused as both scalar and pointer/view values by definition."""
        self.decls = self.collect_decls()
        body = self.fd.body
        parent = {}
        for nn in walk(body):
            for _, ch in nn.children():
                if isinstance(ch, list):
                    for x in ch:
                        if x is not None:
                            parent[id(x)] = nn
                elif ch is not None:
                    parent[id(ch)] = nn
        params = set(self.param_names.values())
        decl_of = {}
        for n in walk(body):
            if isinstance(n, c_ast.Decl) and n.name and n.name not in params:
                decl_of.setdefault(n.name, n)
        tracked = set(decl_of)
        assigns = collections.defaultdict(list)
        uses = collections.defaultdict(list)
        for n in walk(body):
            if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID):
                if n.lvalue.name in tracked:
                    assigns[n.lvalue.name].append(n)
            elif isinstance(n, c_ast.ID) and n.name in tracked:
                uses[n.name].append(n)
        def classify(r):
            if r is None:
                return None
            if isinstance(r, c_ast.Constant):
                if const_int(r) == 0:
                    return None
                return 'scalar'
            if isinstance(r, c_ast.Cast):
                tt = r.to_type.type if isinstance(r.to_type, c_ast.Typename) else r.to_type
                if is_func_ptr_type(r.to_type) or '*' in ctype_text(tt):
                    return 'ptr'
                return 'scalar'
            if isinstance(r, c_ast.UnaryOp):
                if r.op == '&':
                    return 'ptr'
                if r.op == '*':
                    tt = self._type_text_of(r)
                    return 'ptr' if tt and '*' in tt else 'scalar'
                return 'scalar'
            if isinstance(r, c_ast.FuncCall):
                if isinstance(r.name, c_ast.ID):
                    ty, arr = self.extern_type_for(r.name.name)
                    if ty:
                        return 'ptr' if ('*' in ty or arr) else 'scalar'
                    m = re.search(r'_([0-9a-fA-F]{8})$', r.name.name)
                    if m:
                        try:
                            ret, _ = get_callee_sig(int(m.group(1), 16))
                        except Exception:
                            ret = None
                        if ret:
                            return 'ptr' if '*' in ret else 'scalar'
                    return 'scalar'
                return None
            if isinstance(r, c_ast.StructRef):
                tt = self._field_type_text(r)
                if tt is None:
                    tt = self.expr_types.get(id(r))
                if tt:
                    return 'ptr' if '*' in tt else 'scalar'
                return None
            if isinstance(r, c_ast.ArrayRef):
                tt = self._type_text_of(r)
                if tt:
                    return 'ptr' if '*' in tt else 'scalar'
                return None
            if isinstance(r, c_ast.ID):
                if r.name in self.view_types or r.name in getattr(self, 'data_ptr_names', set()):
                    return 'ptr'
                d = self.decls.get(r.name)
                if d is not None:
                    return 'ptr' if '*' in ctype_text(d.type) else 'scalar'
                ty, arr = self.extern_type_for(r.name)
                if ty:
                    return 'ptr' if ('*' in ty or arr) else 'scalar'
                return None
            if isinstance(r, c_ast.BinaryOp):
                if r.op in ('+', '-') and self.expr_ptr(r):
                    return 'ptr'
                return 'scalar'
            return None
        node_idx_all = {}
        for i, n in enumerate(walk(body)):
            node_idx_all[id(n)] = i

        self_ptr_param_idxs = set()
        _ft_sp = self.fd.decl.type
        if isinstance(_ft_sp, c_ast.FuncDecl) and _ft_sp.args and _ft_sp.args.params:
            for _pi, _pp in enumerate(_ft_sp.args.params):
                if isinstance(_pp, c_ast.Decl) and isinstance(_pp.type, c_ast.PtrDecl):
                    self_ptr_param_idxs.add(_pi)

        def classify_by_uses(var_name, a_node, next_pos):
            pos_a = node_idx_all.get(id(a_node), -1)
            has_ptr = False
            has_scalar = False
            for u in uses.get(var_name, []):
                pu_idx = node_idx_all.get(id(u), -1)
                if not (pos_a < pu_idx < next_pos):
                    continue
                pu = parent.get(id(u))
                if isinstance(pu, c_ast.StructRef) and pu.name is u:
                    has_ptr = True
                elif isinstance(pu, c_ast.ArrayRef) and pu.name is u:
                    has_ptr = True
                elif isinstance(pu, c_ast.UnaryOp) and pu.op == '*' and pu.expr is u:
                    has_ptr = True
                elif isinstance(pu, c_ast.Cast) and is_pointer_type(pu.to_type) and pu.expr is u:
                    has_ptr = True
                elif isinstance(pu, c_ast.ExprList):
                    call_p = parent.get(id(pu))
                    if isinstance(call_p, c_ast.FuncCall) and isinstance(call_p.name, c_ast.ID) and call_p.name.name == self.name:
                        try:
                            aidx = pu.exprs.index(u)
                            if aidx in self_ptr_param_idxs:
                                has_ptr = True
                        except ValueError:
                            pass
                elif isinstance(pu, c_ast.BinaryOp) and pu.op in ('==', '!='):
                    other = pu.right if pu.left is u else pu.left
                    if self.expr_ptr(other):
                        has_ptr = True
                elif isinstance(pu, c_ast.BinaryOp) and pu.op == '-' and pu.left is u:
                    gp = parent.get(id(pu))
                    if isinstance(gp, c_ast.Cast) and not is_pointer_type(gp.to_type):
                        gp = parent.get(id(gp))
                    if isinstance(gp, c_ast.BinaryOp) and gp.op in ('<', '<=', '>', '>=') and isinstance(pu.right, c_ast.Constant):
                        has_scalar = True
                elif isinstance(pu, c_ast.BinaryOp) and pu.op in ('*', '/', '%', '<<', '>>', '&', '|', '^'):
                    has_scalar = True
                elif isinstance(pu, c_ast.UnaryOp) and pu.op in ('-', '~'):
                    has_scalar = True
                elif isinstance(pu, c_ast.BinaryOp) and pu.op in ('<', '<=', '>', '>='):
                    other = pu.right if pu.left is u else pu.left
                    if not self.expr_ptr(other):
                        has_scalar = True
            if has_ptr and not has_scalar:
                return 'ptr'
            if has_scalar and not has_ptr:
                return 'scalar'
            return None

        new_decls = []
        for var, lst in list(assigns.items()):
            if len(lst) < 2:
                continue
            d = self.decls.get(var)
            if d is None:
                continue
            dtype = ctype_text(d.type).strip()
            dtype_norm = dtype.replace(' ', '')
            if dtype_norm.startswith('float'):
                continue
            want_ptr = '*' in dtype
            lst_sorted = sorted(lst, key=lambda a: node_idx_all.get(id(a), 0))
            kinds = []
            kind_map = {}
            for idx_a, a in enumerate(lst_sorted):
                next_p = node_idx_all.get(id(lst_sorted[idx_a + 1]), 10**9) if idx_a + 1 < len(lst_sorted) else 10**9
                uk = classify_by_uses(var, a, next_p)
                rk = classify(a.rvalue)
                k = uk if uk is not None else rk
                kinds.append((a, k))
                kind_map[id(a)] = k
            concrete = {k for _, k in kinds if k is not None}
            if want_ptr:
                if concrete <= {'ptr'}:
                    continue
                if allow_demote and concrete == {'scalar'} and var not in getattr(self, 'view_types', {}) and var not in getattr(self, 'forced_view_fields', {}):
                    ptr_use = False
                    for u in uses.get(var, []):
                        pu = parent.get(id(u))
                        if isinstance(pu, c_ast.StructRef) and pu.name is u:
                            ptr_use = True
                        elif isinstance(pu, c_ast.ArrayRef) and pu.name is u:
                            ptr_use = True
                        elif isinstance(pu, c_ast.UnaryOp) and pu.op == '*' and pu.expr is u:
                            ptr_use = True
                        elif isinstance(pu, c_ast.Cast) and is_pointer_type(pu.to_type):
                            ptr_use = True
                        if ptr_use:
                            break
                    if not ptr_use:
                        ty = self.orig_types.get(var) or 's32'
                        if '*' in ty:
                            ty = 's32'
                        dn = decl_of.get(var)
                        if dn is not None:
                            tt = ctype_node(ty)
                            set_typename_declname(tt, var)
                            dn.type = tt
                            self.decls[var] = dn
                        continue
            else:
                if concrete <= {'scalar'}:
                    continue
            bad = False
            node_idx = {}
            for i, n in enumerate(walk(body)):
                node_idx[id(n)] = i
            loop_anc = []
            for a, k in kinds:
                p = parent.get(id(a))
                while p is not None:
                    if isinstance(p, (c_ast.While, c_ast.For, c_ast.DoWhile)):
                        loop_anc.append(p)
                    p = parent.get(id(p))
            for a, k in kinds:
                if k is None:
                    continue
                cur = a
                p = parent.get(id(cur))
                while p is not None:
                    if isinstance(p, c_ast.If):
                        if cur is not p.cond:
                            match_dtype = (k == ('ptr' if want_ptr else 'scalar'))
                            pos_p = node_idx.get(id(p), 0)
                            same_before = any(
                                kb == k and node_idx.get(id(b), 0) < pos_p and
                                not self._is_descendant(b, p, parent)
                                for b, kb in kinds if b is not a)
                            safe_wrap = any(self._is_descendant(lp, p, parent) for lp in loop_anc) and not any(
                                node_idx.get(id(u), 0) > pos_p and not self._is_descendant(u, p, parent)
                                for u in uses.get(var, []))
                            if not (match_dtype or same_before or safe_wrap):
                                bad = True
                                break
                    elif isinstance(p, (c_ast.Switch, c_ast.TernaryOp)):
                        bad = True
                        break
                    cur = p
                    p = parent.get(id(cur))
                if bad:
                    break
            if bad:
                continue
            if loop_anc:
                for lp in set(loop_anc):
                    body_node = getattr(lp, 'stmt', None)
                    if body_node is None:
                        body_node = lp
                    cond = getattr(lp, 'cond', None)
                    if cond is not None:
                        for n in walk(cond):
                            if isinstance(n, c_ast.ID) and n.name == var:
                                bad = True
                    body_ids = {id(n) for n in walk(body_node)}
                    first_a = None
                    for a, _k in kinds:
                        if id(a) in body_ids:
                            pos = node_idx.get(id(a), 0)
                            if first_a is None or pos < first_a:
                                first_a = pos
                    if first_a is not None:
                        for u in uses.get(var, []):
                            pu = node_idx.get(id(u), 0)
                            if id(u) in body_ids:
                                if pu < first_a:
                                    # loop-carried: the first iteration reads a pre-loop assignment, later ones the
                                    # in-loop one (0x1dc768's counter and its decrement). One name must serve both,
                                    # so reject unless a pre-loop assignment exists and every assignment feeding the
                                    # use has the same kind
                                    pre = {_k for a, _k in kinds
                                           if node_idx.get(id(a), 0) < node_idx.get(id(lp), 0)
                                           and not self._is_descendant(a, lp, parent)}
                                    inside = {_k for a, _k in kinds if id(a) in body_ids}
                                    if not pre or len((pre | inside) - {None}) > 1:
                                        bad = True
                            else:
                                if pu > node_idx.get(id(lp), 0) and not any(
                                        self._is_descendant(u, lp2, parent) for lp2 in set(loop_anc)):
                                    # a later assignment between loop and use makes the
                                    # loop-carried value dead at this use
                                    if not any(node_idx.get(id(lp), 0) < node_idx.get(id(a), 0) < pu and
                                               not self._is_descendant(a, lp, parent)
                                               for a, _k in kinds):
                                        bad = True
                if bad:
                    continue
            st = {'cur': var}
            used = set()
            names = {'ptr': None, 'scalar': None}

            def newname(base, suffix):
                nm = '%s_%s' % (base, suffix)
                k = 2
                while nm in self.used_names or nm in used or nm in decl_of:
                    nm = '%s_%s%d' % (base, suffix, k)
                    k += 1
                used.add(nm)
                self.used_names.add(nm)
                return nm

            def add_decl(nm, typtxt):
                tt = typtxt.strip()
                if '*' in tt:
                    base = tt.replace('*', '').strip()
                    t = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                        type=c_ast.IdentifierType([base])))
                else:
                    t = ctype_node(tt)
                set_typename_declname(t, nm)
                new_decls.append(c_ast.Decl(name=nm, quals=[], align=None,
                                            storage=[], funcspec=[], type=t,
                                            init=None, bitsize=None))

            def ensure_name(kind, rvalue):
                if names[kind] is not None:
                    return names[kind]
                if (kind == 'ptr') == want_ptr:
                    names[kind] = var
                    return var
                if kind == 'scalar':
                    nm = newname(var, 'i')
                    ty = self.orig_types.get(var) or 's32'
                    if '*' in ty:
                        ty = 's32'
                    add_decl(nm, ty)
                else:
                    nm = newname(var, 'p')
                    ty = self._type_text_of(rvalue) if rvalue is not None else None
                    if not ty or '*' not in ty:
                        ty = 'void *' if want_ptr or True else dtype
                    add_decl(nm, ty)
                    if var in getattr(self, 'view_types', {}):
                        self.view_types[nm] = self.view_types[var]
                names[kind] = nm
                return nm

            def trans(node):
                if node is None:
                    return
                if isinstance(node, c_ast.Assignment) and isinstance(node.lvalue, c_ast.ID) and node.lvalue.name == var:
                    trans(node.rvalue)
                    kind = kind_map.get(id(node))
                    if kind is None:
                        kind = classify(node.rvalue)
                    if kind is None:
                        nm = st.get('cur') or var
                    else:
                        nm = ensure_name(kind, node.rvalue)
                    node.lvalue.name = nm
                    st['cur'] = nm
                    return
                if isinstance(node, c_ast.ID) and node.name == var:
                    node.name = st.get('cur') or var
                    return
                for _, ch in node.children():
                    if isinstance(ch, list):
                        for x in ch:
                            trans(x)
                    elif ch is not None:
                        trans(ch)

            for item in (body.block_items or []):
                trans(item)
        if new_decls:
            items = body.block_items
            idx = 0
            while idx < len(items) and isinstance(items[idx], c_ast.Decl):
                idx += 1
            body.block_items = items[:idx] + new_decls + items[idx:]
        self.decls = self.collect_decls()

    def _is_descendant(self, node, anc, parent):
        p = parent.get(id(node))
        while p is not None:
            if p is anc:
                return True
            p = parent.get(id(p))
        return False

    def promote_locals(self):
        """Promote scalar locals/params that carry pointers to void *."""
        for _ in range(6):
            changed = False
            decls = self.collect_decls()
            self.decls = decls
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID):
                    d = decls.get(n.lvalue.name)
                    if d is not None and not isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                        if self.hint_expr(n.rvalue) == 'void *':
                            d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                declname=None, quals=[], align=None,
                                type=c_ast.IdentifierType(['void'])))
                            set_typename_declname(d.type, d.name)
                            changed = True
                    elif d is not None and isinstance(d.type, c_ast.PtrDecl):
                        if isinstance(n.rvalue, c_ast.ID):
                            rd = decls.get(n.rvalue.name)
                            if rd is not None and not isinstance(rd.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                                rd.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                    declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['void'])))
                                set_typename_declname(rd.type, rd.name)
                                changed = True
                if isinstance(n, c_ast.Assignment) and self.expr_ptr(n.lvalue):
                    if isinstance(n.rvalue, c_ast.ID):
                        rd = decls.get(n.rvalue.name)
                        if rd is not None and not isinstance(rd.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                            rd.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                declname=None, quals=[], align=None,
                                type=c_ast.IdentifierType(['void'])))
                            set_typename_declname(rd.type, rd.name)
                            changed = True
                    elif isinstance(n.rvalue, c_ast.BinaryOp) and n.rvalue.op in ('+', '-'):
                        terms_a = []
                        def _collect_add_a(node, neg=False):
                            if isinstance(node, c_ast.BinaryOp) and node.op == '+':
                                _collect_add_a(node.left, neg); _collect_add_a(node.right, neg)
                            elif isinstance(node, c_ast.BinaryOp) and node.op == '-' and not neg:
                                _collect_add_a(node.left, False); _collect_add_a(node.right, True)
                            else:
                                terms_a.append((node, neg))
                        _collect_add_a(n.rvalue)
                        def _tptr_a(t):
                            while isinstance(t, c_ast.Cast) and not is_pointer_type(t.to_type):
                                t = t.expr
                            return self.hint_expr(t) == 'void *'
                        if not any(_tptr_a(t) for t, _ in terms_a):
                            bids = [t.name for t, neg in terms_a if not neg and isinstance(t, c_ast.ID)
                                    and (t.name in decls) and not isinstance(decls[t.name].type, (c_ast.PtrDecl, c_ast.ArrayDecl))]
                            if len(set(bids)) == 1:
                                bname = bids[0]
                                pmap_a = self.build_parent_map()
                                bad_a = False
                                for u in walk(self.fd.body):
                                    if isinstance(u, c_ast.ID) and u.name == bname:
                                        up = pmap_a.get(id(u))
                                        if isinstance(up, c_ast.BinaryOp) and up.op in ('*', '/', '%', '<<', '>>', '&', '|', '^'):
                                            bad_a = True
                                            break
                                if not bad_a:
                                    d = decls[bname]
                                    d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                        declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['void'])))
                                    set_typename_declname(d.type, d.name)
                                    changed = True
                if isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type):
                    if isinstance(n.expr, c_ast.ID):
                        d = decls.get(n.expr.name)
                        if d is not None and not isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                            d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                declname=None, quals=[], align=None,
                                type=c_ast.IdentifierType(['void'])))
                            set_typename_declname(d.type, d.name)
                            changed = True
                    elif isinstance(n.expr, c_ast.BinaryOp) and n.expr.op in ('+', '-'):
                        # Promote unique unscaled base ID inside (T *)(base + scaled_idx + const)
                        terms = []
                        def _collect_add(node, neg=False):
                            if isinstance(node, c_ast.BinaryOp) and node.op == '+':
                                _collect_add(node.left, neg); _collect_add(node.right, neg)
                            elif isinstance(node, c_ast.BinaryOp) and node.op == '-' and not neg:
                                _collect_add(node.left, False); _collect_add(node.right, True)
                            else:
                                terms.append((node, neg))
                        _collect_add(n.expr)
                        def _term_is_ptr(t):
                            while isinstance(t, c_ast.Cast) and not is_pointer_type(t.to_type):
                                t = t.expr
                            return self.hint_expr(t) == 'void *'
                        has_ptr_term = any(_term_is_ptr(t) for t, _ in terms)
                        if not has_ptr_term:
                            # Collect locals assigned from integer arithmetic (shifts/muls/bitops) — they are offsets, not base pointers
                            int_assigned = set()
                            for u in walk(self.fd.body):
                                if (isinstance(u, c_ast.Assignment) and isinstance(u.lvalue, c_ast.ID)
                                        and isinstance(u.rvalue, c_ast.BinaryOp)
                                        and u.rvalue.op in ('*', '/', '%', '<<', '>>', '&', '|', '^')):
                                    int_assigned.add(u.lvalue.name)
                            base_ids = []
                            for t, neg in terms:
                                if not neg and isinstance(t, c_ast.ID) and t.name not in int_assigned:
                                    d = decls.get(t.name)
                                    if d is not None and not isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                                        base_ids.append(t.name)
                            if len(set(base_ids)) == 1:
                                bname = base_ids[0]
                                pmap_l = self.build_parent_map()
                                bad_use = False
                                for u in walk(self.fd.body):
                                    if isinstance(u, c_ast.ID) and u.name == bname:
                                        up = pmap_l.get(id(u))
                                        if isinstance(up, c_ast.BinaryOp) and up.op in ('*', '/', '%', '<<', '>>', '&', '|', '^'):
                                            bad_use = True
                                            break
                                if not bad_use:
                                    d = decls[bname]
                                    d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                        declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['void'])))
                                    set_typename_declname(d.type, d.name)
                                    changed = True
                if isinstance(n, c_ast.BinaryOp) and n.op in ('==', '!='):
                    for side, other in ((n.left, n.right), (n.right, n.left)):
                        cand_id = None
                        if isinstance(side, c_ast.ID):
                            cand_id = side.name
                        elif (isinstance(side, c_ast.BinaryOp) and side.op in ('+', '-')
                              and isinstance(side.left, c_ast.ID) and isinstance(side.right, c_ast.Constant)):
                            cand_id = side.left.name
                        other_u = other
                        if isinstance(other_u, c_ast.Cast) and not is_pointer_type(other_u.to_type):
                            other_u = other_u.expr
                        if cand_id and self.hint_expr(other_u) == 'void *':
                            d = decls.get(cand_id)
                            if d is not None and not isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                                pmap_c = self.build_parent_map()
                                bad_c = False
                                for u in walk(self.fd.body):
                                    if isinstance(u, c_ast.ID) and u.name == cand_id:
                                        up = pmap_c.get(id(u))
                                        if isinstance(up, c_ast.BinaryOp) and up.op in ('*', '/', '%', '<<', '>>', '&', '|', '^'):
                                            bad_c = True
                                            break
                                if not bad_c:
                                    d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                        declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['void'])))
                                    set_typename_declname(d.type, d.name)
                                    changed = True
                if isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID):
                    args = n.args.exprs if (n.args and n.args.exprs) else []
                    mm = re.search(r'_([0-9a-fA-F]{8})$', n.name.name)
                    if mm:
                        try:
                            _, params = get_callee_sig(int(mm.group(1), 16))
                        except Exception:
                            params = None
                        if params is not None and len(params) == len(args):
                            for a, p in zip(args, params):
                                if '*' in p and isinstance(a, c_ast.ID):
                                    d = decls.get(a.name)
                                    if d is not None and not isinstance(d.type, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                                        d.type = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                            declname=None, quals=[], align=None,
                                            type=c_ast.IdentifierType(['void'])))
                                        set_typename_declname(d.type, d.name)
                                        changed = True
            for n in walk(self.fd.body):
                if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.StructRef):
                    if id(n.lvalue) in getattr(self, 'member_meta', {}):
                        if self.hint_expr(n.rvalue) == 'void *' and self.expr_types.get(id(n.lvalue)) != 'void *':
                            vn, off = self.member_meta[id(n.lvalue)]
                            cur_ft = self.expr_types.get(id(n.lvalue))
                            if cur_ft is None and vn in self.view_types:
                                cur_ft = self.view_types[vn][1].get(off)
                            if cur_ft and '*' in cur_ft and cur_ft != 'void *':
                                self.expr_ptrs.add(id(n.lvalue))
                                continue
                            self.expr_types[id(n.lvalue)] = 'void *'
                            self.expr_ptrs.add(id(n.lvalue))
                            # update only the owning view struct
                            vn_sname = None
                            if vn in self.view_types:
                                sname, fields = self.view_types[vn]
                                vn_sname = sname
                                fields[off] = 'void *'
                            for i, (sn, placed, end) in enumerate(self.new_structs):
                                if vn_sname is not None and sn != vn_sname:
                                    continue
                                newp = [(o, 'void *' if (o == off and not ft.startswith('Vtable_')) else ft) for o, ft in placed]
                                if not any(o == off and t == 'void *' for o, t in newp):
                                    newp.append((off, 'void *'))
                                    newp.sort()
                                if newp != placed:
                                    self.new_structs[i] = (sn, newp, end)
                            changed = True
            if not changed:
                break

    def promote_data_decls(self):
        """Turn scalar data symbols used as pointers into pointer symbols (same EBOOT address)."""
        parent = self.build_parent_map()
        decls = self.collect_decls()
        ptr_names = set()
        for ex in self.externs:
            mm = re.match(r'extern\s+void\s*\*\s*(\w+);', ex)
            if mm:
                ptr_names.add(mm.group(1))
        by_addr = {}
        for ex in list(self.externs):
            mm = re.match(r'extern\s+(u8|s8|u16|s16|u32|s32|u64|s64|float)\s+(gen_\w+_([0-9a-fA-F]{8}));', ex)
            if mm:
                by_addr[mm.group(2)] = mm.group(3)
        changed = True
        while changed:
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.ID):
                    continue
                nm = n.name
                if nm not in by_addr:
                    continue
                par = parent.get(id(n))
                need = False
                if isinstance(par, c_ast.Assignment):
                    if par.lvalue is n:
                        need = self.hint_expr(par.rvalue) == 'void *'
                    elif par.rvalue is n:
                        need = self.hint_expr(par.lvalue) == 'void *'
                elif isinstance(par, c_ast.Cast):
                    need = is_pointer_type(par.to_type)
                elif isinstance(par, c_ast.BinaryOp) and par.op in ('+', '-'):
                    other = par.right if par.left is n else par.left
                    if not self.expr_ptr(other):
                        anc = parent.get(id(par))
                        while isinstance(anc, c_ast.BinaryOp) and anc.op in ('+', '-'):
                            anc = parent.get(id(anc))
                        ptr_ctx = (isinstance(anc, c_ast.Cast) and is_pointer_type(anc.to_type)) or (
                            isinstance(anc, c_ast.Assignment) and (
                                self.expr_ptr(anc.lvalue) or self.hint_expr(anc.lvalue) == 'void *'))
                        if ptr_ctx:
                            # Only promote if nm isn't used as a plain integer elsewhere (e.g. compare/mul/shift).
                            bad_use = False
                            for u in walk(self.fd.body):
                                if isinstance(u, c_ast.ID) and u.name == nm:
                                    up = parent.get(id(u))
                                    if isinstance(up, c_ast.BinaryOp) and up.op in ('*', '/', '%', '<<', '>>', '&', '|', '^', '<', '>', '<=', '>='):
                                        bad_use = True
                                        break
                            if not bad_use:
                                need = True
                elif isinstance(par, c_ast.BinaryOp) and par.op in ('==', '!=', '<', '>', '<=', '>='):
                    other = par.right if par.left is n else par.left
                    need = self.hint_expr(other) == 'void *'
                elif isinstance(par, c_ast.FuncCall):
                    args = par.args.exprs if (par.args and par.args.exprs) else []
                    mm = re.search(r'_([0-9a-fA-F]{8})$', par.name.name) if isinstance(par.name, c_ast.ID) else None
                    if mm:
                        try:
                            _, params = get_callee_sig(int(mm.group(1), 16))
                        except Exception:
                            params = None
                        if params and n in args and args.index(n) < len(params) and '*' in params[args.index(n)]:
                            need = True
                if need:
                    addr = by_addr[nm]
                    newsym = 'gen_ptr_%08x' % int(addr, 16)
                    self._sym_decl(newsym, 'extern void *%s;' % newsym)
                    self.data_ptr_names.add(newsym)
                    # rename all matching IDs and map old symbol to new for this function
                    for x in walk(self.fd.body):
                        if isinstance(x, c_ast.ID) and x.name == nm:
                            x.name = newsym
                    by_addr.pop(nm, None)
                    changed = True
                    break

    def normalize_pointer_casts(self):
        self.decls = self.collect_decls()
        void_t = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['void']))))
        u32p_t = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['u32']))))
        voidpp_t = c_ast.Typename(name=None, quals=[], align=None,
                                  type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                                      type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                          type=c_ast.IdentifierType(['void'])))))
        pmap0 = self.build_parent_map()
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.ArrayRef):
                bt = self._type_text_of(n.name)
                try:
                    pk = self.ptr_key(n.name)
                except Exception:
                    pk = None
                if (bt and self._norm_type(bt) == 'void*') or (pk and self._norm_type(pk) == 'void*'):
                    n.name = c_ast.Cast(to_type=u32p_t, expr=n.name)
            elif isinstance(n, c_ast.UnaryOp) and n.op == '*':
                bt = self._type_text_of(n.expr)
                try:
                    pk = self.ptr_key(n.expr)
                except Exception:
                    pk = None
                if (bt and self._norm_type(bt) == 'void*') or (pk and self._norm_type(pk) == 'void*'):
                    par = pmap0.get(id(n))
                    want_ptr = ((isinstance(par, c_ast.Cast) and is_pointer_type(par.to_type))
                                or (isinstance(par, c_ast.Assignment) and par.rvalue is n and self.expr_ptr(par.lvalue))
                                or (isinstance(par, c_ast.Assignment) and par.lvalue is n and self.expr_ptr(par.rvalue)))
                    n.expr = c_ast.Cast(to_type=voidpp_t if want_ptr else u32p_t, expr=n.expr)
        for _ in range(4):
            parent = self.build_parent_map()
            repl = {}
            dropped = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.Cast):
                    continue
                if id(n) in getattr(self, '_protected_ptr_casts', set()):
                    continue
                if not is_pointer_type(n.to_type) or is_func_ptr_type(n.to_type):
                    continue
                if not self.expr_ptr(n.expr):
                    continue
                tt = n.to_type.type if isinstance(n.to_type, c_ast.Typename) else n.to_type
                ttxt = self._norm_type(ctype_text(tt))
                par = parent.get(id(n))
                unsafe = False
                if isinstance(par, c_ast.BinaryOp) and par.op in ('+', '-'):
                    unsafe = True
                elif isinstance(par, c_ast.ArrayRef):
                    if ttxt != 'void*':
                        continue
                    unsafe = True
                elif isinstance(par, c_ast.StructRef) and par.name is n:
                    unsafe = True
                elif isinstance(par, c_ast.UnaryOp) and par.op == '*':
                    unsafe = True
                    if ttxt != 'void*':
                        continue
                if unsafe:
                    if ttxt != 'void*':
                        n.to_type = void_t
                    continue
                ki = self.ptr_key(n.expr)
                context_key = None
                context_known = False
                if isinstance(par, c_ast.Assignment) and par.rvalue is n:
                    context_key = self.ptr_key(par.lvalue)
                    context_known = context_key is not None
                elif isinstance(par, c_ast.Return):
                    ft = self.fd.decl.type
                    if isinstance(ft, c_ast.FuncDecl) and isinstance(ft.type, c_ast.PtrDecl):
                        context_key = self._norm_type(ctype_text(ft.type))
                        context_known = True
                elif isinstance(par, c_ast.BinaryOp) and par.op in ('==', '!=', '<', '>', '<=', '>='):
                    other = par.right if par.left is n else par.left
                    if (isinstance(other, c_ast.Cast) and is_pointer_type(other.to_type) and
                            self._norm_type(ctype_text(other.to_type.type if isinstance(other.to_type, c_ast.Typename) else other.to_type)) == 'void*'):
                        context_key = self.ptr_key(other.expr)
                    else:
                        context_key = self.ptr_key(other)
                    context_known = context_key is not None
                elif isinstance(par, c_ast.ExprList):
                    call = parent.get(id(par))
                    if isinstance(call, c_ast.FuncCall):
                        try:
                            idx = par.exprs.index(n)
                        except (ValueError, AttributeError):
                            idx = -1
                        params = getattr(self, 'call_param_types', {}).get(id(call))
                        if params is not None and 0 <= idx < len(params):
                            pt = self._norm_type(params[idx])
                            if '*' in pt:
                                context_key = pt
                                context_known = True
                if context_known and ki is not None and self._ptr_compatible(context_key, ki):
                    repl[id(n)] = n.expr
                    dropped = True
                    continue
                if ttxt != 'void*':
                    n.to_type = void_t
            if repl:
                self.replace_recursive(self.fd.body,
                    lambda node, r=repl: r.get(id(node), node) if id(node) in r else node)
            if not dropped:
                break
        # Pointer differences must not subtract void*/u32 operands: cast both to u8*.
        u8p_t = c_ast.Typename(name=None, quals=[], align=None,
                               type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                   type=c_ast.IdentifierType(['u8']))))
        def is_u8_ptr_cast(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                tt = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
                return self._norm_type(ctype_text(tt)) == 'u8*'
            return False
        s32_t = c_ast.Typename(name=None, quals=[], align=None,
                               type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                   type=c_ast.IdentifierType(['s32'])))
        def is_ptr_like(e):
            if isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                return self.ptr_key(e) is not None
            try:
                return self.ptr_key(e) is not None
            except Exception:
                return False
        def unwrap_int_ptr(e):
            if is_ptr_like(e):
                return e
            if isinstance(e, c_ast.Cast) and not is_pointer_type(e.to_type):
                tt = ctype_text(e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type)
                if tt in ('s32', 'u32', 'int', 'unsigned int') and is_ptr_like(e.expr):
                    return e.expr
            return None
        def make_u8_diff(pa, pb):
            nl = pa if is_u8_ptr_cast(pa) else c_ast.Cast(to_type=u8p_t, expr=pa)
            nr = pb if is_u8_ptr_cast(pb) else c_ast.Cast(to_type=u8p_t, expr=pb)
            return c_ast.BinaryOp('-', nl, nr)
        for _ in range(6):
            changed = False
            for n in list(walk(self.fd.body)):
                if not isinstance(n, c_ast.BinaryOp) or n.op not in ('-', '*'):
                    continue
                if n.op == '-':
                    pl = unwrap_int_ptr(n.left)
                    pr = unwrap_int_ptr(n.right)
                    nn = None
                    if pl is not None and pr is not None:
                        if not (is_u8_ptr_cast(n.left) and is_u8_ptr_cast(n.right)):
                            nn = make_u8_diff(pl, pr)
                    elif pl is not None and isinstance(n.right, c_ast.BinaryOp) and n.right.op in ('+', '-'):
                        pr1 = unwrap_int_ptr(n.right.left)
                        pr2 = unwrap_int_ptr(n.right.right)
                        if pr1 is not None and pr2 is None:
                            op2 = '-' if n.right.op == '+' else '+'
                            nn = c_ast.BinaryOp(op2, make_u8_diff(pl, pr1), n.right.right)
                        elif n.right.op == '+' and pr2 is not None and pr1 is None:
                            nn = c_ast.BinaryOp('-', make_u8_diff(pl, pr2), n.right.left)
                    elif pr is not None and isinstance(n.left, c_ast.BinaryOp) and n.left.op in ('+', '-'):
                        pl1 = unwrap_int_ptr(n.left.left)
                        pl2 = unwrap_int_ptr(n.left.right)
                        if pl1 is not None and pl2 is None:
                            nn = c_ast.BinaryOp(n.left.op, make_u8_diff(pl1, pr), n.left.right)
                        elif n.left.op == '+' and pl2 is not None and pl1 is None:
                            nn = c_ast.BinaryOp('+', make_u8_diff(pl2, pr), n.left.left)
                    if nn is not None:
                        self.replace_recursive(self.fd.body, lambda x, old=n, new=nn: new if x is old else x)
                        changed = True
                        break
                lk = is_ptr_like(n.left)
                rk = is_ptr_like(n.right)
                if not lk and not rk:
                    continue
                nn = None
                if n.op == '-' and lk and rk:
                    if is_u8_ptr_cast(n.left) and is_u8_ptr_cast(n.right):
                        continue
                    nn = make_u8_diff(n.left, n.right)
                elif n.op == '-' and rk and not lk:
                    nn = c_ast.BinaryOp('-', n.left, c_ast.Cast(to_type=s32_t, expr=n.right))
                elif n.op == '-' and lk and not rk:
                    nn = c_ast.BinaryOp('-', c_ast.Cast(to_type=s32_t, expr=n.left), n.right)
                elif n.op == '*' and (lk != rk):
                    if lk:
                        nn = c_ast.BinaryOp('*', c_ast.Cast(to_type=s32_t, expr=n.left), n.right)
                    else:
                        nn = c_ast.BinaryOp('*', n.left, c_ast.Cast(to_type=s32_t, expr=n.right))
                if nn is None:
                    continue
                self.replace_recursive(self.fd.body, lambda x, old=n, new=nn: new if x is old else x)
                changed = True
                break
            if not changed:
                break

    @staticmethod
    def _norm_type(txt):
        return ''.join(txt.split())

    def ptr_key(self, e):
        """Canonical C pointer type of a pointer-valued expression, or None."""
        if e is None:
            return None
        if isinstance(e, c_ast.ID):
            n = e.name
            if n in self.view_types:
                sname, _ = self.view_types[n]
                return self._norm_type(sname + ' *')
            d = self.decls.get(n)
            if d is not None:
                t = d.type
                if isinstance(t, c_ast.ArrayDecl):
                    el = ctype_text(t.type)
                    if '*' in el:
                        return self._norm_type(el)
                    # array of scalar decays to pointer only when used as pointer; here expression is array value
                    return self._norm_type(el + ' *')
                if isinstance(t, c_ast.PtrDecl):
                    return self._norm_type(ctype_text(t))
            ty, arr = self.extern_type_for(n)
            if ty:
                if arr:
                    el = self._norm_type(ty)
                    return el + '*'
                if '*' in ty:
                    return self._norm_type(ty)
            if n in getattr(self, 'data_ptr_names', set()):
                return 'void*'
            return None
        if isinstance(e, c_ast.StructRef):
            ft = None
            if id(e) in getattr(self, 'member_meta', {}):
                vn, off = self.member_meta[id(e)]
                if vn in self.view_types:
                    _, fields = self.view_types[vn]
                    ft = fields.get(off)
            if ft is None:
                ft = getattr(self, 'expr_types', {}).get(id(e))
            if ft is None and (isinstance(e.name, c_ast.ID) and
                    e.name.name == getattr(self, 'frame_var', None) and
                    isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(e.field.name)
                if info is not None:
                    ft = info.get('ptype')
            if (isinstance(e.name, c_ast.ID) and
                    e.name.name == getattr(self, 'frame_var', None) and
                    isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(e.field.name)
                if info is not None and info.get('arr'):
                    pt = info.get('ptype', '')
                    if pt:
                        return self._norm_type(pt + ' *')
            if ft is not None and '*' in ft:
                return self._norm_type(ft)
            return None
        if isinstance(e, c_ast.ArrayRef):
            name = e.name
            if isinstance(name, c_ast.StructRef):
                if (isinstance(name.name, c_ast.ID) and
                        name.name.name == getattr(self, 'frame_var', None) and
                        isinstance(name.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(name.field.name)
                    if info is not None:
                        pt = info.get('ptype', '')
                        if info.get('arr') and '*' in pt:
                            return self._norm_type(pt)
                        return None
            if isinstance(name, c_ast.ID):
                d = self.decls.get(name.name)
                if d is not None and isinstance(d.type, c_ast.ArrayDecl):
                    el = ctype_text(d.type.type)
                    if '*' in el:
                        return self._norm_type(el)
                    return None
                if d is not None and isinstance(d.type, c_ast.PtrDecl):
                    base = ptr_pointee(d.type)
                    if base is not None and isinstance(base, (c_ast.PtrDecl, c_ast.ArrayDecl)):
                        return self._norm_type(ctype_text(base))
            return None
        if isinstance(e, c_ast.UnaryOp) and e.op == '&':
            inner = e.expr
            if isinstance(inner, c_ast.ID):
                d = self.decls.get(inner.name)
                if d is not None:
                    t = d.type
                    if isinstance(t, c_ast.PtrDecl):
                        return self._norm_type(ctype_text(t) + ' *')
                    if isinstance(t, c_ast.ArrayDecl):
                        return self._norm_type(ctype_text(t))
                    return self._norm_type(ctype_text(t) + ' *')
                if inner.name in getattr(self, 'data_ptr_names', set()):
                    return 'void*'
            if isinstance(inner, c_ast.StructRef):
                ft = None
                if id(inner) in getattr(self, 'member_meta', {}):
                    vn, off = self.member_meta[id(inner)]
                    if vn in self.view_types:
                        _, fields = self.view_types[vn]
                        ft = fields.get(off)
                if ft is None:
                    ft = getattr(self, 'expr_types', {}).get(id(inner))
                if ft is None and (isinstance(inner.name, c_ast.ID) and
                        inner.name.name == getattr(self, 'frame_var', None) and
                        isinstance(inner.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(inner.field.name)
                    if info is not None:
                        ft = info.get('ptype')
                if ft:
                    return self._norm_type(ft + '*')
                return 'void*'
            return 'void*'
        if isinstance(e, c_ast.Cast):
            if is_func_ptr_type(e.to_type):
                return None
            if is_pointer_type(e.to_type):
                t = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
                return self._norm_type(ctype_text(t))
            return None
        if isinstance(e, c_ast.UnaryOp) and e.op == '*':
            ik = self.ptr_key(e.expr)
            if ik is not None:
                # deref of pointer-to-pointer yields pointer of one less star
                m = re.match(r'^(.*?)(\*+)$', ik)
                if m and len(m.group(2)) > 1:
                    return m.group(1) + m.group(2)[:-1]
            return None
        if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-'):
            lk = self.ptr_key(e.left)
            rk = self.ptr_key(e.right)
            if e.op == '-' and lk and rk:
                return None
            return lk if lk else rk
        if isinstance(e, c_ast.FuncCall):
            if isinstance(e.name, c_ast.ID):
                for ex in self.externs:
                    mm = re.match(r'extern\s+(.+?)\s+' + re.escape(e.name.name) + r'\s*\(', ex)
                    if mm:
                        rt = mm.group(1).strip()
                        if '*' in rt:
                            return self._norm_type(rt)
                        return None
                m = re.search(r'_([0-9a-fA-F]{8})$', e.name.name)
                if m:
                    try:
                        ret, _ = get_callee_sig(int(m.group(1), 16))
                        if '*' in ret:
                            return self._norm_type(ret)
                    except Exception:
                        pass
            return None
        return None

    def _ptr_compatible(self, a, b):
        if a is None or b is None:
            return False
        if a == 'void*' or b == 'void*':
            return True
        return a == b

    def _void_cast(self, e):
        void_t = c_ast.Typename(name=None, quals=[], align=None,
            type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                type=c_ast.IdentifierType(['void']))))
        return c_ast.Cast(to_type=void_t, expr=e)

    def fixup_comparisons(self):
        self.decls = self.collect_decls()
        def is_zero_const(e):
            return isinstance(e, c_ast.Constant) and const_int(e) == 0
        def unwrap_ptr_int(e):
            if isinstance(e, c_ast.Cast) and not is_pointer_type(e.to_type) and self.expr_ptr(e.expr):
                tt = ctype_text(e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type)
                if tt in ('u32', 's32', 'int', 'unsigned int'):
                    return e.expr
            return None
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.BinaryOp) or n.op not in ('==', '!=', '<', '>', '<=', '>='):
                continue
            ul = unwrap_ptr_int(n.left)
            ur = unwrap_ptr_int(n.right)
            if ul is not None and ur is not None:
                n.left = ul
                n.right = ur
            elif ul is not None and self.expr_ptr(n.right):
                n.left = ul
            elif ur is not None and self.expr_ptr(n.left):
                n.right = ur
            elif ul is not None and is_zero_const(n.right) and n.op in ('==', '!='):
                n.left = ul
            elif ur is not None and is_zero_const(n.left) and n.op in ('==', '!='):
                n.right = ur
            elif ur is not None and is_zero_const(n.left) and n.op == '<':
                # 0 < (u32) ptr  <==>  ptr != 0
                tt = ctype_text(n.right.to_type.type if isinstance(n.right.to_type, c_ast.Typename) else n.right.to_type)
                if tt in ('u32', 'unsigned int'):
                    n.op = '!='
                    n.left = ur
                    n.right = c_ast.Constant('int', '0')
            elif ul is not None and is_zero_const(n.right) and n.op == '>':
                tt = ctype_text(n.left.to_type.type if isinstance(n.left.to_type, c_ast.Typename) else n.left.to_type)
                if tt in ('u32', 'unsigned int'):
                    n.op = '!='
                    n.left = ul
                    n.right = c_ast.Constant('int', '0')
            lp = self.expr_ptr(n.left)
            rp = self.expr_ptr(n.right)
            if lp or rp:
                if lp and rp:
                    kl = self.ptr_key(n.left)
                    kr = self.ptr_key(n.right)
                    if not self._ptr_compatible(kl, kr):
                        if kl != 'void*':
                            n.left = self._void_cast(n.left)
                        else:
                            n.right = self._void_cast(n.right)
                elif lp and is_zero_const(n.right):
                    pass
                elif rp and is_zero_const(n.left):
                    pass
                elif lp and isinstance(n.right, c_ast.Constant):
                    n.right = self._void_cast(n.right)
                elif rp and isinstance(n.left, c_ast.Constant):
                    n.left = self._void_cast(n.left)
            else:
                tl = self.scalar_expr_type(n.left)
                tr = self.scalar_expr_type(n.right)
                if tl and tr:
                    sg = lambda t: t.startswith('s')
                    if sg(tl) != sg(tr) and ('32' in tl and '32' in tr):
                        if sg(tl):
                            n.left = c_ast.Cast(c_ast.Typename(None, [], None,
                                c_ast.TypeDecl(None, [], None, c_ast.IdentifierType(['u32']))), n.left)
                        else:
                            n.right = c_ast.Cast(c_ast.Typename(None, [], None,
                                c_ast.TypeDecl(None, [], None, c_ast.IdentifierType(['u32']))), n.right)

    def _same_ptr_type_expr(self, a, b):
        def base_type(e):
            while isinstance(e, c_ast.Cast) and is_pointer_type(e.to_type):
                e = e.expr
            if isinstance(e, c_ast.UnaryOp) and e.op == '&':
                return 'addr'
            if isinstance(e, c_ast.ID):
                d = self.decls.get(e.name)
                if d is not None:
                    if isinstance(d.type, c_ast.PtrDecl):
                        return ctype_text(d.type)
                    if isinstance(d.type, c_ast.ArrayDecl):
                        return ctype_text(d.type)
                if e.name in self.view_types:
                    return 'view'
            if isinstance(e, c_ast.StructRef):
                ft = self.frame_type(e)
                if ft:
                    return ft
                return self.expr_types.get(id(e), '')
            if isinstance(e, c_ast.UnaryOp) and e.op == '&':
                return 'frameaddr'
            return None
        ta, tb = base_type(a), base_type(b)
        if ta is not None and tb is not None:
            return ta == tb
        return False

    def scalar_expr_type(self, e):
        if isinstance(e, c_ast.Cast):
            t = e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type
            txt = ctype_text(t)
            if txt in ('u32', 's32'):
                return txt
        if isinstance(e, c_ast.ID):
            d = self.decls.get(e.name)
            if d is not None:
                txt = ctype_text(d.type)
                if txt in ('u32', 's32'):
                    return txt
            ex = self.extern_type_for(e.name)
            if ex[0]:
                mm = re.match(r'(u32|s32|u16|s16|u8|s8)$', ex[0])
                if mm:
                    return mm.group(1)
        if isinstance(e, c_ast.StructRef):
            if (isinstance(e.name, c_ast.ID) and e.name.name == getattr(self, 'frame_var', None) and
                    isinstance(e.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                info = self.frame_fields.get(e.field.name)
                if info is not None and not info.get('arr') and info['ptype'] in ('u32', 's32'):
                    return info['ptype']
            ft = self.expr_types.get(id(e))
            if ft in ('u32', 's32'):
                return ft
        if isinstance(e, c_ast.Constant):
            s = e.value.rstrip('uUlL')
            try:
                v = int(s, 0)
                if v >= 0x80000000:
                    return 'u32'
            except Exception:
                pass
        return None

    def render_vt_parts(self):
        if not getattr(self, '_vt_struct_order', None) and not getattr(self, '_vt_pcvar_meta', None):
            return
        parent = self.build_parent_map()
        def ctype_for_hint(h):
            if h == 'void *':
                return 'void *'
            if h == 'float':
                return 'float'
            if h == 'u64':
                return 'u64'
            return 'u32'
        def call_sig(c):
            args = c.args.exprs if (c.args and c.args.exprs) else []
            hints = [self.hint_expr(a) for a in args]
            ret = self._vt_ret_type(c, parent, self.decls)
            return ret, tuple(ctype_for_hint(h) for h in hints)
        def merge_types(a, b):
            if a == b:
                return a
            if a == 'void *' or b == 'void *' or a.endswith('*') or b.endswith('*'):
                return 'void *'
            if 'u64' in (a, b):
                return 'u64'
            if a == 'float' or b == 'float':
                return 'float'
            return 'u32'
        def merge_sigs(sigs):
            if not sigs:
                return 'void', ()
            ret = sigs[0][0]
            for r2, _ in sigs[1:]:
                if r2 != ret:
                    if ret == 'void':
                        ret = r2
                    elif r2 != 'void':
                        ret = 'u32'
            maxn = max(len(p) for _, p in sigs)
            params = []
            for i in range(maxn):
                ts = [p[i] for _, p in sigs if i < len(p)]
                t = ts[0] if ts else 'u32'
                for x in ts[1:]:
                    t = merge_types(t, x)
                params.append(t)
            return ret, tuple(params)
        sig_for_call = {}
        # pcvar typedefs
        pc_sig = {}
        for tname, meta in getattr(self, '_vt_pcvar_meta', {}).items():
            sigs = [call_sig(c) for c in meta['sites']]
            sig = merge_sigs(sigs)
            pc_sig[tname] = sig
            for c in meta['sites']:
                sig_for_call[id(c)] = sig
        def line_typedef(name, sig):
            ret, params = sig
            return 'typedef %s (*%s)(%s);' % (ret, name, ', '.join(params) if params else 'void')
        typlies = []
        for tname, sig in pc_sig.items():
            typlies.append(line_typedef(tname, sig))
        typedef_by_sig = {}
        def sig_typedef(sig):
            if sig not in typedef_by_sig:
                name = 'Vcall_%s_%d' % (self.a8, len(typedef_by_sig) + 1)
                typedef_by_sig[sig] = name
                typlies.append(line_typedef(name, sig))
            return typedef_by_sig[sig]
        struct_lines = []
        vt_resolved = {}
        for vtname in self._vt_struct_order:
            flds = self._vt_struct_fields[vtname]
            if not flds:
                continue
            resolved = {}
            for off, sites in flds.items():
                sigs = []
                fp_names = []
                for st in sites:
                    if st[0] == 'fp':
                        sigs.append(pc_sig[st[1]])
                        fp_names.append(st[1])
                    else:
                        sigs.append(call_sig(st[1]))
                sig = merge_sigs(sigs)
                for st in sites:
                    if st[0] == 'direct':
                        sig_for_call[id(st[1])] = sig
                if fp_names and all(x == fp_names[0] for x in fp_names) and len(fp_names) == len(sites):
                    ftype = fp_names[0]
                else:
                    ftype = sig_typedef(sig)
                resolved[off] = ftype
            vt_resolved[vtname] = resolved
            lines = ['struct __attribute__((may_alias)) %s {' % vtname]
            cur = 0
            for off in sorted(resolved):
                if off > cur:
                    lines.append('    u8 unused_%x[%d];' % (cur, off - cur))
                lines.append('    %s %s;' % (resolved[off], field_member_name(off, resolved[off], [resolved[off]])))
                cur = off + 4
            lines.append('};')
            lines.append('#if __SIZEOF_POINTER__ == 4')
            for off in sorted(resolved):
                lines.append('_Static_assert(offsetof(%s, %s) == 0x%x, "%s.%s");' %
                             (vtname, field_member_name(off, resolved[off], [resolved[off]]), off, vtname, field_member_name(off, resolved[off], [resolved[off]])))
            lines.append('#endif')
            struct_lines.append('\n'.join(lines))
        for vname, fmap in getattr(self, '_vt_var_fields', {}).items():
            if vname not in getattr(self, 'view_types', {}):
                continue
            sname, fields = self.view_types[vname]
            changed = False
            for off, vtname in fmap.items():
                ftype = vt_resolved.get(vtname, {}).get(off)
                if not ftype:
                    continue
                oldft = fields.get(off)
                if oldft != ftype:
                    fields[off] = ftype
                    changed = True
                    mm = getattr(self, 'member_meta', {})
                    et = getattr(self, 'expr_types', {})
                    for sn_node in walk(self.fd.body):
                        if isinstance(sn_node, c_ast.StructRef) and id(sn_node) in mm:
                            vn2, of2 = mm[id(sn_node)]
                            if vn2 == vname and of2 == off:
                                et[id(sn_node)] = ftype
                    for i, (sn, placed, end) in enumerate(self.new_structs):
                        if sn != sname:
                            continue
                        newp = [(o, t) for o, t in placed if o != off] + [(off, ftype)]
                        newp.sort(key=lambda x: (x[0], x[1]))
                        newend = max((o + (4 if '*' in t else type_size_str(t)) for o, t in newp), default=end)
                        self.new_structs[i] = (sn, newp, newend)
                        break
            if changed:
                self.view_types[vname] = (sname, fields)
        # Pad shorter vtable call sites to the merged arity; C has no overloads.
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.FuncCall):
                continue
            sig = sig_for_call.get(id(n))
            if sig is None:
                continue
            args = list(n.args.exprs) if (n.args is not None and n.args.exprs is not None) else []
            want = len(sig[1])
            if len(args) < want:
                obj = None
                nm = n.name
                if isinstance(nm, c_ast.StructRef):
                    inner = nm.name
                    if (isinstance(inner, c_ast.StructRef) and isinstance(inner.field, c_ast.ID)
                            and inner.field.name in ('ptr_0', 'f_0') and isinstance(inner.name, c_ast.ID)):
                        obj = c_ast.ID(inner.name.name)
                for i in range(len(args), want):
                    t = sig[1][i]
                    if t == 'float':
                        val = c_ast.Constant('float', '0.0f')
                    elif '*' in t:
                        if i == 0 and obj is not None:
                            val = c_ast.ID(obj.name)
                        else:
                            val = c_ast.Constant('int', '0')
                    else:
                        val = c_ast.Constant('int', '0')
                    args.append(val)
                n.args = c_ast.ExprList(args)
            # Align scalar struct-field arguments with pointer-typed Vcall slots (e.g. record->u32_34 -> record->voidptr_34).
            for i, a in enumerate(args):
                if i >= want or '*' not in sig[1][i]:
                    continue
                if isinstance(a, c_ast.StructRef) and isinstance(a.field, c_ast.ID):
                    off_a = parse_field_member(a.field.name)
                    if off_a is None or a.field.name.startswith(('ptr_', 'voidptr_')):
                        continue
                    sn_a = self._struct_of_expr(a.name)
                    if not sn_a:
                        continue
                    for idx_s, (sn0, placed0, end0) in enumerate(self.new_structs):
                        if sn0 != sn_a:
                            continue
                        fts0 = sorted({t for o, t in placed0 if o == off_a})
                        ptr_fts = [t for t in fts0 if '*' in t]
                        if not ptr_fts:
                            placed0 = sorted(placed0 + [(off_a, 'void *')], key=lambda x: (x[0], x[1]))
                            self.new_structs[idx_s] = (sn0, placed0, end0)
                            fts0 = sorted({t for o, t in placed0 if o == off_a})
                            ptr_fts = ['void *']
                        grp0 = field_group_types(placed0).get(off_a, set())
                        pchoice = next((t for t in sorted(grp0) if '*' in t), ptr_fts[0])
                        a.field.name = field_member_name(off_a, pchoice, sorted(grp0))
                        break
        self.vt_typedefs = typlies
        self.vt_structs = struct_lines

    def fix_post_void_derefs(self):
        """Cast void* bases of post-pass ArrayRef/UnaryOp('*') to u32* and promote pointer-casted u32 callees."""
        self.decls = self.collect_decls()
        u32p_t = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                    declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['u32']))))
        def is_void_ptr_expr(e):
            bt = self._type_text_of(e)
            if bt and self._norm_type(bt) == 'void*':
                return True
            try:
                pk = self.ptr_key(e)
            except Exception:
                pk = None
            if pk and self._norm_type(pk) == 'void*':
                return True
            if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-'):
                return is_void_ptr_expr(e.left) or is_void_ptr_expr(e.right)
            return False
        voidpp_t = c_ast.Typename(name=None, quals=[], align=None,
                                  type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                                      type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                          type=c_ast.IdentifierType(['void'])))))
        pmap_vd = self.build_parent_map()
        def _deref_wants_ptr(n):
            par = pmap_vd.get(id(n))
            if isinstance(par, c_ast.Cast) and is_pointer_type(par.to_type):
                return True
            if isinstance(par, c_ast.Assignment):
                if par.rvalue is n and self.expr_ptr(par.lvalue):
                    return True
                if par.lvalue is n and self.expr_ptr(par.rvalue):
                    return True
            return False
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.ArrayRef) and is_void_ptr_expr(n.name):
                n.name = c_ast.Cast(to_type=voidpp_t if _deref_wants_ptr(n) else u32p_t, expr=n.name)
            elif isinstance(n, c_ast.UnaryOp) and n.op == '*' and is_void_ptr_expr(n.expr):
                n.expr = c_ast.Cast(to_type=voidpp_t if _deref_wants_ptr(n) else u32p_t, expr=n.expr)
        # Rewrite *(u32*|s32*)addr = (u32|s32)ptr and **(u32**|s32**)addr = (u32|s32)ptr to void**/void***.
        voidppp_t = c_ast.Typename(name=None, quals=[], align=None,
                                   type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                                       type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                           declname=None, quals=[], align=None,
                                           type=c_ast.IdentifierType(['void']))))))
        void_t_vd = c_ast.Typename(name=None, quals=[], align=None,
                                   type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                       declname=None, quals=[], align=None,
                                       type=c_ast.IdentifierType(['void']))))
        for n in list(walk(self.fd.body)):
            if not isinstance(n, c_ast.Assignment):
                continue
            r = n.rvalue
            if not (isinstance(r, c_ast.Cast) and not is_pointer_type(r.to_type) and self.expr_ptr(r.expr)):
                continue
            rtt = ctype_text(r.to_type.type if isinstance(r.to_type, c_ast.Typename) else r.to_type)
            if rtt not in ('u32', 's32', 'int', 'unsigned int'):
                continue
            l = n.lvalue
            if isinstance(l, c_ast.UnaryOp) and l.op == '*':
                if isinstance(l.expr, c_ast.Cast) and is_pointer_type(l.expr.to_type):
                    ltt = self._norm_type(ctype_text(l.expr.to_type))
                    if ltt in ('u32*', 's32*'):
                        l.expr.to_type = voidpp_t
                        n.rvalue = c_ast.Cast(to_type=void_t_vd, expr=r.expr)
                elif (isinstance(l.expr, c_ast.UnaryOp) and l.expr.op == '*'
                      and isinstance(l.expr.expr, c_ast.Cast) and is_pointer_type(l.expr.expr.to_type)):
                    ltt = self._norm_type(ctype_text(l.expr.expr.to_type))
                    if ltt in ('u32**', 's32**'):
                        l.expr.expr.to_type = voidppp_t
                        n.rvalue = c_ast.Cast(to_type=void_t_vd, expr=r.expr)
            elif isinstance(l, c_ast.ArrayRef) and isinstance(l.name, c_ast.Cast) and is_pointer_type(l.name.to_type):
                ltt = self._norm_type(ctype_text(l.name.to_type))
                if ltt in ('u32*', 's32*'):
                    l.name.to_type = voidpp_t
                    n.rvalue = c_ast.Cast(to_type=void_t_vd, expr=r.expr)
        # Rewrite ((void **) base)[k] = (void *)(((u32) ((u32 *) base)[k]) +/- N) to clean u32 refcount update.
        for n in list(walk(self.fd.body)):
            if not isinstance(n, c_ast.Assignment):
                continue
            l = n.lvalue
            if not (isinstance(l, c_ast.ArrayRef) and isinstance(l.name, c_ast.Cast) and is_pointer_type(l.name.to_type)):
                continue
            if self._norm_type(ctype_text(l.name.to_type)) != 'void**':
                continue
            r = n.rvalue
            while isinstance(r, c_ast.Cast) and is_pointer_type(r.to_type):
                r = r.expr
            if not (isinstance(r, c_ast.BinaryOp) and r.op in ('+', '-')):
                continue
            rl = r.left
            if isinstance(rl, c_ast.Cast) and not is_pointer_type(rl.to_type):
                rl = rl.expr
            if (isinstance(rl, c_ast.ArrayRef) and isinstance(rl.name, c_ast.Cast)
                    and self._norm_type(ctype_text(rl.name.to_type)) in ('u32*', 's32*')
                    and not self.expr_ptr(r.right)):
                l.name.to_type = u32p_t
                n.rvalue = c_ast.BinaryOp(r.op, rl, r.right)
        # Rewrite two-stmt pointer-local xadd: X = FUN*_0035c804(a0, a1); if (((u32) X) < 1) { ... }
        need_xadd_decl = False
        for comp in list(walk(self.fd.body)):
            if not isinstance(comp, c_ast.Compound) or not comp.block_items:
                continue
            items = comp.block_items
            i = 0
            while i + 1 < len(items):
                s0, s1 = items[i], items[i + 1]
                if (isinstance(s0, c_ast.Assignment) and isinstance(s0.lvalue, c_ast.ID)
                        and isinstance(s0.rvalue, c_ast.FuncCall) and isinstance(s0.rvalue.name, c_ast.ID)
                        and s0.rvalue.name.name.endswith('_0035c804')
                        and s0.rvalue.args and len(s0.rvalue.args.exprs) == 2
                        and isinstance(s1, c_ast.If) and isinstance(s1.cond, c_ast.BinaryOp)
                        and s1.cond.op in ('<', '<=', '>', '>=', '==', '!=')):
                    vname = s0.lvalue.name
                    d = self.decls.get(vname)
                    if d is not None and isinstance(d.type, c_ast.PtrDecl):
                        # Check if cond is ((u32|s32) vname) OP const or const OP ((u32|s32) vname)
                        def _is_cast_v(e):
                            if isinstance(e, c_ast.ID) and e.name == vname:
                                return True
                            if isinstance(e, c_ast.Cast) and isinstance(e.expr, c_ast.ID) and e.expr.name == vname:
                                return True
                            return False
                        c_left_v = _is_cast_v(s1.cond.left) and isinstance(s1.cond.right, c_ast.Constant)
                        c_right_v = _is_cast_v(s1.cond.right) and isinstance(s1.cond.left, c_ast.Constant)
                        if c_left_v or c_right_v:
                            # Ensure vname is not read inside s1.iftrue/iffalse before being reassigned
                            def _reads_before_write(node):
                                if node is None:
                                    return False
                                if isinstance(node, c_ast.Compound):
                                    for st in (node.block_items or []):
                                        if isinstance(st, c_ast.Assignment) and isinstance(st.lvalue, c_ast.ID) and st.lvalue.name == vname:
                                            return any(isinstance(x, c_ast.ID) and x.name == vname for x in walk(st.rvalue))
                                        if _reads_before_write(st):
                                            return True
                                    return False
                                return any(isinstance(x, c_ast.ID) and x.name == vname for x in walk(node))
                            if not _reads_before_write(s1.iftrue) and not _reads_before_write(s1.iffalse):
                                call_x = c_ast.FuncCall(c_ast.ID('gt_gen_xadd_0035c804'), s0.rvalue.args)
                                if c_left_v:
                                    s1.cond.left = call_x
                                else:
                                    s1.cond.right = call_x
                                del items[i]
                                need_xadd_decl = True
                                continue
                i += 1
        if need_xadd_decl:
            decl_x = 'extern s32 gt_gen_xadd_0035c804(void *ptr, s32 delta);'
            if decl_x not in self.externs:
                self.externs.append(decl_x)
        # Promote extern u32/s32 callees to void * when every call site in this function casts the result to a pointer.
        parent = self.build_parent_map()
        calls_by_sym = {}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID):
                calls_by_sym.setdefault(n.name.name, []).append(n)
        for i, ex in enumerate(self.externs):
            mm = re.match(r'^extern\s+(u32|s32)\s+([A-Za-z_]\w+)\s*\((.*)\);$', ex)
            if not mm:
                continue
            sym = mm.group(2)
            sites = calls_by_sym.get(sym)
            if not sites:
                continue
            if all(isinstance(parent.get(id(c)), c_ast.Cast) and is_pointer_type(parent.get(id(c)).to_type)
                   for c in sites):
                self.externs[i] = 'extern void * %s(%s);' % (sym, mm.group(3))

        # Also promote extern u32/s32 parameters to void * when call sites pass ((s32|u32) ptr) or ((s32|u32) ptr) +/- int.
        u8p_t = c_ast.Typename(name=None, quals=[], align=None,
                               type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(
                                   declname=None, quals=[], align=None,
                                   type=c_ast.IdentifierType(['u8']))))
        def unwrap_ptr_int_arg(e):
            if isinstance(e, c_ast.Cast) and not is_pointer_type(e.to_type) and self.expr_ptr(e.expr):
                tt = ctype_text(e.to_type.type if isinstance(e.to_type, c_ast.Typename) else e.to_type)
                if tt in ('u32', 's32'):
                    return e.expr
            if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-'):
                ul = unwrap_ptr_int_arg(e.left)
                if ul is not None and not self.expr_ptr(e.right):
                    return c_ast.BinaryOp(e.op, c_ast.Cast(to_type=u8p_t, expr=ul), e.right)
                ur = unwrap_ptr_int_arg(e.right)
                if ur is not None and e.op == '+' and not self.expr_ptr(e.left):
                    return c_ast.BinaryOp('+', c_ast.Cast(to_type=u8p_t, expr=ur), e.left)
            return None
        for i, ex in enumerate(self.externs):
            mm = re.match(r'^extern\s+(.+?)\s+([A-Za-z_]\w+)\s*\((.*)\);$', ex)
            if not mm:
                continue
            ret_s, sym, pbody = mm.group(1), mm.group(2), mm.group(3).strip()
            sites = calls_by_sym.get(sym)
            if not sites or pbody in ('', 'void'):
                continue
            plist = [x.strip() for x in pbody.split(',')]
            changed_p = False
            for idx, pr in enumerate(plist):
                if '*' in pr or 'float' in pr or '64' in pr:
                    continue
                if not re.match(r'^(u32|s32|int|unsigned int)\b', pr):
                    continue
                # Check if at least one site has a wrapped ptr-int arg and all sites accept void *
                rewrites = []
                any_unwrapped = False
                ok_all = True
                for c in sites:
                    cargs = c.args.exprs if (c.args and c.args.exprs) else []
                    if idx >= len(cargs):
                        ok_all = False
                        break
                    a = cargs[idx]
                    uw = unwrap_ptr_int_arg(a)
                    if uw is not None:
                        any_unwrapped = True
                        rewrites.append((cargs, idx, uw))
                    elif self.expr_ptr(a) or (isinstance(a, c_ast.Constant) and const_int(a) == 0):
                        pass
                    else:
                        ok_all = False
                        break
                if ok_all and any_unwrapped:
                    for cargs, idx0, uw in rewrites:
                        cargs[idx0] = uw
                    plist[idx] = 'void *arg%d' % (idx + 1)
                    changed_p = True
            if changed_p:
                self.externs[i] = 'extern %s %s(%s);' % (ret_s, sym, ', '.join(plist))

    def wrap_pointer_assignments(self):
        self.decls = self.collect_decls()
        def wrap_if_needed(l, r):
            kl = self.ptr_key(l)
            kr = self.ptr_key(r)
            if isinstance(r, c_ast.StructRef) and isinstance(r.field, c_ast.ID):
                sn_r = self._struct_of_expr(r.name)
                off_r = parse_field_member(r.field.name)
                if sn_r and off_r is not None:
                    for sn0, placed0, _e0 in getattr(self, 'new_structs', []):
                        if sn0 == sn_r:
                            grp0 = field_group_types(placed0).get(off_r, set())
                            for ft0 in grp0:
                                if field_member_name(off_r, ft0, sorted(grp0)) == r.field.name and '*' in ft0:
                                    kr = self._norm_type(ft0)
                                    break
                            break
            if isinstance(r, c_ast.ID) and r.name.startswith(('gen_tbl_', 'gen_arr', 'gen_str_')):
                return self._void_cast(r)
            if isinstance(r, c_ast.BinaryOp) and r.op in ('+', '-') and kl not in (None, 'void*', 'u8*'):
                if isinstance(r.left, c_ast.Cast) and self._norm_type(ctype_text(
                        r.left.to_type.type if isinstance(r.left.to_type, c_ast.Typename) else r.left.to_type)) == 'u8*':
                    return self._void_cast(r)
            if self._ptr_compatible(kl, kr):
                return r
            if isinstance(r, c_ast.Constant) and const_int(r) == 0:
                return r
            return self._void_cast(r)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Assignment):
                l, r = n.lvalue, n.rvalue
                r_is_sym_ptr = isinstance(r, c_ast.ID) and r.name.startswith(('gen_tbl_', 'gen_arr', 'gen_str_', 'gen_ptr_'))
                l_is_ptr = self.expr_ptr(l)
                if not l_is_ptr and isinstance(l, c_ast.StructRef) and id(l) in getattr(self, 'member_meta', {}):
                    vn, off = self.member_meta[id(l)]
                    ft = self.view_types.get(vn, (None, {}))[1].get(off, '')
                    l_is_ptr = '*' in ft
                if l_is_ptr and (self.expr_ptr(r) or r_is_sym_ptr):
                    n.rvalue = wrap_if_needed(l, r)
            elif isinstance(n, c_ast.Return) and n.expr is not None:
                ft = self.fd.decl.type
                if isinstance(ft, c_ast.FuncDecl) and isinstance(ft.type, c_ast.PtrDecl):
                    r = n.expr
                    if self.expr_ptr(r):
                        rk = self._norm_type(ctype_text(ft.type))
                        ek = self.ptr_key(r)
                        if not self._ptr_compatible(rk, ek):
                            n.expr = self._void_cast(r)
                            ek = 'void*'
                        if not (rk == 'void*' or ek == 'void*' or rk == ek):
                            n.expr = self._void_cast(n.expr)

    def guard_pointer_width_casts(self):
        """Route residual pointer<->integer casts through pointer-sized guards.

        A cast between a pointer and an integer of a different width is
        undefined-ish and rejected by -Wpointer-to-int-cast/-Wint-to-pointer-cast
        on one of the two targets. Wrapping the source in __INTPTR_TYPE__/
        __UINTPTR_TYPE__ keeps the exact 32-bit guest word operation on PSP and
        the documented low-word conversion on the 64-bit host. Genuine typed
        passes above run first; this is the fallback for residual guest-word
        expressions (tracked as native-x64 cleanup debt).
        """
        int_types = {
            'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64',
            'char', 'signed char', 'unsigned char', 'short', 'signed short',
            'unsigned short', 'int', 'signed int', 'unsigned int', 'unsigned',
            'long', 'signed long', 'unsigned long', 'long long',
            'signed long long', 'unsigned long long', 'int32_t', 'uint32_t',
            'int64_t', 'uint64_t', 'int16_t', 'uint16_t', 'int8_t', 'uint8_t',
        }
        signed_types = {
            's8', 's16', 's32', 's64', 'char', 'signed char', 'short',
            'signed short', 'int', 'signed int', 'long', 'signed long',
            'long long', 'signed long long', 'int32_t', 'int64_t', 'int16_t',
            'int8_t',
        }

        def guard_cast(typename, expr):
            tn = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType([typename])))
            return c_ast.Cast(to_type=tn, expr=expr)

        def target_text(node):
            try:
                return ctype_text(node.to_type).strip()
            except Exception:
                return ''

        def is_ptr_expr(e):
            try:
                if self.expr_ptr(e):
                    return True
            except Exception:
                pass
            try:
                if self.ptr_key(e) is not None:
                    return True
            except Exception:
                pass
            try:
                t = self._type_text_of(e) or ''
                return '*' in t
            except Exception:
                return False

        def source_is_pointer(node):
            e = node.expr
            if isinstance(e, c_ast.Cast):
                if is_pointer_type(e.to_type):
                    return True
                if target_text(e) in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                    return is_ptr_expr(e.expr)
                return False
            return is_ptr_expr(e)

        for n in list(walk(self.fd.body)):
            if not isinstance(n, c_ast.Cast):
                continue
            tgt = target_text(n)
            if not tgt:
                continue
            tt = tgt.replace(' ', '')
            if tt in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                continue
            is_ptr_tgt = is_pointer_type(n.to_type)
            if is_ptr_tgt:
                e = n.expr
                if isinstance(e, c_ast.Cast) and target_text(e) in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                    continue
                if source_is_pointer(n):
                    continue
                if isinstance(e, c_ast.Constant) and const_int(e) == 0:
                    continue
                if isinstance(e, c_ast.Constant) and e.type in ('float', 'double', 'char'):
                    continue
                n.expr = guard_cast('__INTPTR_TYPE__', e)
            elif tgt in int_types or tt in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64'):
                if isinstance(n.expr, c_ast.Cast) and target_text(n.expr) in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                    continue
                if not source_is_pointer(n):
                    continue
                guardname = '__INTPTR_TYPE__' if tgt in signed_types else '__UINTPTR_TYPE__'
                n.expr = guard_cast(guardname, n.expr)

    def fix_residual_conversions(self):
        """Second-pass typing/conversion cleanup after guard_pointer_width_casts.

        Handles casts/assignments/call arguments/comparisons that the earlier
        passes left with implicit or incompatible pointer/integer types, using
        the generated declarations/field typing to pick explicit casts. Residual
        guest-word conversions still route through __INTPTR_TYPE__/__UINTPTR_TYPE__.
        """
        self.decls = self.collect_decls()
        int_types = {
            'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64',
            'char', 'signedchar', 'unsignedchar', 'short', 'shortint',
            'unsignedshort', 'int', 'signedint', 'unsignedint', 'unsigned',
            'long', 'longint', 'unsignedlong', 'longlong', 'unsignedlonglong',
            'int8_t', 'uint8_t', 'int16_t', 'uint16_t', 'int32_t', 'uint32_t',
            'int64_t', 'uint64_t',
        }
        signed_types = {
            's8', 's16', 's32', 's64', 'char', 'signedchar', 'short', 'shortint',
            'int', 'signedint', 'long', 'longint', 'longlong', 'int8_t',
            'int16_t', 'int32_t', 'int64_t',
        }

        def norm(t):
            return (t or '').replace(' ', '').replace('\t', '')

        def is_ptr_txt(t):
            tt = (t or '').strip()
            if '*' in tt:
                return True
            nt = norm(tt)
            return nt.startswith(('FnPtr_', 'Vcall_', 'GenVfn_', 'GenFp_', 'GenCode'))

        def type_text_node(t):
            try:
                return ctype_text(t).strip()
            except Exception:
                return ''

        def mk_cast(txt, expr):
            node = ctype_node(txt)
            return c_ast.Cast(
                to_type=c_ast.Typename(name=None, quals=[], align=None, type=node),
                expr=expr)

        def cvt_s32(expr):
            return c_ast.FuncCall(c_ast.ID('gt_fpu_bits'), c_ast.ExprList([expr]))
        def is_float_e(e):
            t = (expr_type(e) or '').strip()
            return t.startswith(('float', 'double')) or self.hint_expr(e) == 'float'

        def mk_fnptr(params, ret='u32'):
            plist = []
            for p in (params or ['void']):
                pt = 'void' if p == 'void' else p
                plist.append(c_ast.Decl(name=None, quals=[], align=None, storage=[], funcspec=[],
                                        type=ctype_node(pt), init=None, bitsize=None))
            fd = c_ast.FuncDecl(args=c_ast.ParamList(plist), type=ctype_node(ret))
            tn = c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=fd))
            return tn

        def mk_guard(txt, expr):
            return mk_cast(txt, mk_cast('__INTPTR_TYPE__' if txt == '__INTPTR_TYPE__' else '__UINTPTR_TYPE__', expr))

        def field_name_type(name):
            m = re.match(r'^(u8|s8|u16|s16|u32|s32|u64|s64|f32|float|double)_', name)
            if m:
                return 'float' if m.group(1) in ('f32', 'float') else m.group(1)
            return None

        def expr_type(e):
            if e is None:
                return None
            if isinstance(e, c_ast.Constant):
                if e.type == 'string':
                    return 'char *'
                if e.type in ('float', 'double') or '.' in str(e.value):
                    return 'float'
                return 'u32'
            if isinstance(e, c_ast.Cast):
                return type_text_node(e.to_type)
            if isinstance(e, c_ast.UnaryOp):
                if e.op == '&':
                    return 'void *'
                if e.op == '*':
                    bt = expr_type(e.expr)
                    if bt:
                        b = bt.strip()
                        if '*' in b:
                            idx = b.rfind('*')
                            return (b[:idx] + b[idx + 1:]).strip() or 'void'
                    return None
                if e.op in ('+', '-', '~'):
                    return expr_type(e.expr)
                return 'u32'
            if isinstance(e, c_ast.BinaryOp):
                if e.op in ('==', '!=', '<', '<=', '>', '>=', '&&', '||'):
                    return 'u32'
                lt, rt = expr_type(e.left), expr_type(e.right)
                if e.op in ('+', '-'):
                    lp, rp = is_ptr_txt(lt), is_ptr_txt(rt)
                    if e.op == '-' and lp and rp:
                        return 's32'
                    if lp:
                        return lt
                    if rp:
                        return rt
                return 'u32'
            if isinstance(e, c_ast.ID):
                d = self.decls.get(e.name)
                if d is not None:
                    return type_text_node(d.type)
                try:
                    ty, arr = self.extern_type_for(e.name)
                except Exception:
                    ty, arr = None, False
                if ty:
                    return ty + ('*' if arr else '')
                if e.name.startswith(('gen_arr', 'gen_str', 'gen_tbl', 'gen_ptr', 'gen_func')):
                    return 'void *'
                return None
            if isinstance(e, c_ast.StructRef):
                t = None
                try:
                    t = self._type_text_of(e)
                except Exception:
                    pass
                if not t:
                    try:
                        t = self._field_type_text(e)
                    except Exception:
                        pass
                if not t and id(e) in getattr(self, 'member_meta', {}):
                    vn, off = self.member_meta[id(e)]
                    t = self.view_types.get(vn, (None, {}))[1].get(off)
                if (not t and isinstance(e.name, c_ast.ID)
                        and e.name.name == getattr(self, 'frame_var', None)
                        and isinstance(e.field, c_ast.ID)
                        and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(e.field.name)
                    t = info.get('ptype') if info else None
                if not t and isinstance(e.field, c_ast.ID):
                    t = field_name_type(e.field.name)
                return t
            if isinstance(e, c_ast.ArrayRef):
                if (isinstance(e.name, c_ast.StructRef) and isinstance(e.name.name, c_ast.ID)
                        and e.name.name.name == getattr(self, 'frame_var', None)
                        and isinstance(e.name.field, c_ast.ID)
                        and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(e.name.field.name)
                    if info is not None and info.get('arr'):
                        return info.get('ptype')
                bt = expr_type(e.name)
                if bt and '*' in bt:
                    idx = bt.rfind('*')
                    return (bt[:idx] + bt[idx + 1:]).strip() or 'void'
                return bt
            if isinstance(e, c_ast.FuncCall):
                if isinstance(e.name, c_ast.ID):
                    nm = e.name.name
                    for ex in self.externs:
                        mm = re.match(r'extern\s+(.+?)\s+' + re.escape(nm) + r'\s*\(', ex)
                        if mm:
                            return mm.group(1).strip()
                    m = re.search(r'_([0-9a-fA-F]{8})$', nm)
                    if m:
                        try:
                            ret, _ = get_callee_sig(int(m.group(1), 16))
                            return ret
                        except Exception:
                            pass
                return None
            return None

        def ptr_or_known_ptr(e):
            t = expr_type(e)
            return is_ptr_txt(t)

        def ptrish_inner(e):
            x = e
            saw_int = False
            while isinstance(x, c_ast.Cast) and not is_ptr_txt(type_text_node(x.to_type)):
                nt = norm(type_text_node(x.to_type))
                if nt in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                    saw_int = True
                x = x.expr
                if saw_int and ptr_or_known_ptr(x):
                    return x
            if isinstance(x, c_ast.UnaryOp) and x.op == '&':
                return x
            if ptr_or_known_ptr(x):
                return x
            return None

        # 1) Explicit casts: route residual cross-width casts through guards.
        for n in list(walk(self.fd.body)):
            if not isinstance(n, c_ast.Cast):
                continue
            tgt = type_text_node(n.to_type)
            nt = norm(tgt)
            if nt in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                continue
            e = n.expr
            if isinstance(e, c_ast.Cast) and norm(type_text_node(e.to_type)) in ('__INTPTR_TYPE__', '__UINTPTR_TYPE__'):
                continue
            et = expr_type(e)
            if is_ptr_txt(tgt):
                if isinstance(e, c_ast.Constant) and (e.type == 'string' or const_int(e) == 0):
                    continue
                if isinstance(e, c_ast.BinaryOp) and e.op == '-' and ptr_or_known_ptr(e.left) and ptr_or_known_ptr(e.right):
                    pass
                elif ptr_or_known_ptr(e):
                    continue
                if et and et.strip().startswith(('float', 'double')):
                    continue
                n.expr = mk_cast('__INTPTR_TYPE__', e)
            else:
                src_is_ptr = ptr_or_known_ptr(e) or (isinstance(e, c_ast.UnaryOp) and e.op == '&')
                if not src_is_ptr:
                    continue
                if nt in int_types or re.match(r'^[us](8|16|32|64)$', nt):
                    signed = nt in signed_types
                    n.expr = mk_cast('__INTPTR_TYPE__' if signed else '__UINTPTR_TYPE__', e)
                elif nt.startswith(('float', 'double')):
                    n.expr = mk_cast('__INTPTR_TYPE__', e)

        # 2) Assignments and returns.
        ft = self.fd.decl.type
        ret_txt = type_text_node(ft.type) if isinstance(ft, c_ast.FuncDecl) and ft.type is not None else ''
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.Assignment):
                lt, rt = expr_type(n.lvalue), expr_type(n.rvalue)
                if not lt:
                    continue
                nlt, nrt = norm(lt), norm(rt)
                if is_ptr_txt(lt):
                    if isinstance(n.rvalue, c_ast.Constant) and const_int(n.rvalue) == 0:
                        continue
                    if (isinstance(n.lvalue, (c_ast.StructRef, c_ast.ArrayRef))
                            and is_ptr_txt(rt) and not isinstance(n.rvalue, (c_ast.Cast, c_ast.Constant))):
                        n.rvalue = mk_cast('void *', n.rvalue)
                        continue
                    if isinstance(n.rvalue, c_ast.Cast) and is_ptr_txt(type_text_node(n.rvalue.to_type)):
                        rtt = norm(type_text_node(n.rvalue.to_type))
                        if rtt == nlt or rtt == 'void*' or nlt == 'void*':
                            continue
                        n.rvalue = mk_cast('void *', n.rvalue)
                        continue
                    inner = ptrish_inner(n.rvalue)
                    if inner is not None and not is_ptr_txt(rt):
                        it = norm(expr_type(inner) or '')
                        if nlt == it or nlt == 'void*' or it == 'void*':
                            n.rvalue = inner
                        else:
                            n.rvalue = mk_cast('void *', inner)
                        continue
                    if is_ptr_txt(rt) and isinstance(n.rvalue, (c_ast.StructRef, c_ast.FuncCall, c_ast.ArrayRef)):
                        n.rvalue = mk_cast('void *', n.rvalue)
                        continue
                    if not is_ptr_txt(rt) and not (rt and rt.strip().startswith(('float', 'double'))):
                        n.rvalue = mk_cast(lt, mk_cast('__INTPTR_TYPE__', n.rvalue))
                    elif is_ptr_txt(rt) and nlt != nrt and nlt != 'void*' and nrt != 'void*':
                        if not (isinstance(n.rvalue, c_ast.Cast) and norm(type_text_node(n.rvalue.to_type)) == nlt):
                            n.rvalue = mk_cast('void *', n.rvalue)
                elif nlt in int_types or re.match(r'^[us](8|16|32|64)$', nlt):
                    if is_ptr_txt(rt):
                        if not (isinstance(n.rvalue, c_ast.Cast) and norm(type_text_node(n.rvalue.to_type)) == nlt):
                            n.rvalue = mk_cast(lt, mk_cast('__UINTPTR_TYPE__', n.rvalue))
            elif isinstance(n, c_ast.Return) and n.expr is not None and ret_txt:
                rt = expr_type(n.expr)
                nrt = norm(ret_txt)
                if is_ptr_txt(ret_txt):
                    if isinstance(n.expr, c_ast.Constant) and const_int(n.expr) == 0:
                        continue
                    if not is_ptr_txt(rt) and not (rt and rt.strip().startswith(('float', 'double'))):
                        n.expr = mk_cast(ret_txt, mk_cast('__INTPTR_TYPE__', n.expr))
                    elif is_ptr_txt(rt) and nrt != norm(rt) and nrt != 'void*' and norm(rt) != 'void*':
                        n.expr = mk_cast('void *', n.expr)
                elif nrt in int_types or re.match(r'^[us](8|16|32|64)$', nrt):
                    if is_ptr_txt(rt):
                        n.expr = mk_cast(ret_txt, mk_cast('__UINTPTR_TYPE__', n.expr))

        # 3) Call argument types against extern/self prototypes.
        exmap = {}
        rx = re.compile(r'^extern\s+(.+?)\s+(\w+)\s*\(([^)]*)\);$')
        for ex in self.externs:
            m = rx.match(ex.strip())
            if not m:
                continue
            ret, name, ps = m.group(1).strip(), m.group(2), m.group(3).strip()
            if ps == 'void':
                types = []
            else:
                types = []
                ok = True
                for part in ps.split(','):
                    pt = part.strip()
                    mm = re.match(r'^(.*?)([A-Za-z_]\w*)$', pt)
                    if mm and mm.group(1).strip():
                        types.append(mm.group(1).strip())
                    elif '(' in pt or '*' in pt:
                        types.append(pt)
                    else:
                        ok = False
                        break
                if not ok:
                    types = []
            exmap[name] = (ret, types)
        self_params = []
        if isinstance(ft, c_ast.FuncDecl) and ft.args and ft.args.params:
            for p in ft.args.params:
                if isinstance(p, c_ast.Decl):
                    self_params.append(type_text_node(p.type))
        for node in list(walk(self.fd.body)):
            if not isinstance(node, c_ast.FuncCall) or not isinstance(node.name, c_ast.ID):
                continue
            nm = node.name.name
            args = node.args.exprs if (node.args is not None and node.args.exprs is not None) else []
            if nm == self.name and self_params and len(args) == len(self_params):
                types = self_params
            elif nm in exmap and exmap[nm][1] and len(args) == len(exmap[nm][1]):
                types = exmap[nm][1]
            else:
                continue
            newargs = list(args)
            for i, (a, p) in enumerate(zip(args, types)):
                ptxt = p.strip()
                np = norm(ptxt)
                at = expr_type(a)
                if is_ptr_txt(ptxt):
                    if isinstance(a, c_ast.Constant) and const_int(a) == 0:
                        continue
                    if isinstance(a, c_ast.Cast) and is_ptr_txt(type_text_node(a.to_type)):
                        att = norm(type_text_node(a.to_type))
                        if att == np or att == 'void*' or np == 'void*':
                            continue
                        newargs[i] = mk_cast('void *', a)
                        continue
                    inner = ptrish_inner(a)
                    if inner is not None and not is_ptr_txt(at):
                        it = norm(expr_type(inner) or '')
                        newargs[i] = inner if (np == it or np == 'void*' or it == 'void*') else mk_cast('void *', inner)
                        continue
                    if not is_ptr_txt(at) and not (at and at.strip().startswith(('float', 'double'))):
                        newargs[i] = mk_cast(ptxt, mk_cast('__INTPTR_TYPE__', a))
                    elif is_ptr_txt(at) and np != norm(at) and np != 'void*' and norm(at) != 'void*':
                        newargs[i] = mk_cast('void *', a)
                elif np in int_types or re.match(r'^[us](8|16|32|64)$', np):
                    if is_ptr_txt(at):
                        newargs[i] = mk_cast(ptxt, mk_cast('__UINTPTR_TYPE__', a))
                elif np.startswith(('float', 'double')):
                    if is_ptr_txt(at):
                        newargs[i] = mk_cast(ptxt, mk_cast('__INTPTR_TYPE__', a))
            node.args = c_ast.ExprList(newargs)

        # 4) Pointer/integer comparisons and distinct pointer types.
        for n in list(walk(self.fd.body)):
            if not isinstance(n, c_ast.BinaryOp) or n.op not in ('==', '!=', '<', '<=', '>', '>='):
                continue
            lt, rt = expr_type(n.left), expr_type(n.right)
            def ptr_like_x(e):
                if is_ptr_txt(expr_type(e)):
                    return True
                if isinstance(e, c_ast.StructRef) and isinstance(e.field, c_ast.ID):
                    return bool(re.match(r'^(?:ptr|voidptr|object|gen_ptr)_', e.field.name))
                if isinstance(e, c_ast.ID) and self.extern_type_for(e.name)[0] is not None:
                    return e.name.startswith(('gen_ptr_', 'gen_arr', 'gen_tbl_'))
                return False
            lp, rp = is_ptr_txt(lt), is_ptr_txt(rt)
            if not lp and is_ptr_txt(rt) and ptr_like_x(n.left): lp = True
            if not rp and is_ptr_txt(lt) and ptr_like_x(n.right): rp = True
            if not lp and not rp and (ptr_like_x(n.left) != ptr_like_x(n.right)):
                if ptr_like_x(n.left): lp = True
                if ptr_like_x(n.right): rp = True
            if lp and not rp:
                if isinstance(n.right, c_ast.Constant) and const_int(n.right) == 0:
                    if n.op not in ('==', '!='):
                        n.left = mk_cast('__UINTPTR_TYPE__', n.left)
                else:
                    n.left = mk_cast('void *', n.left)
                    n.right = mk_cast('void *', mk_cast('__INTPTR_TYPE__', n.right))
            elif rp and not lp:
                if isinstance(n.left, c_ast.Constant) and const_int(n.left) == 0:
                    if n.op not in ('==', '!='):
                        n.right = mk_cast('__UINTPTR_TYPE__', n.right)
                else:
                    n.right = mk_cast('void *', n.right)
                    n.left = mk_cast('void *', mk_cast('__INTPTR_TYPE__', n.left))
            elif lp and rp and norm(lt) != norm(rt):
                if n.op in ('==', '!=') and (norm(lt) == 'void*' or norm(rt) == 'void*'):
                    pass
                else:
                    n.left = mk_cast('void *', n.left)
                    n.right = mk_cast('void *', n.right)
            # Address-of / pointer-arithmetic vs NULL is always non-null; convert through an
            # integer guard so -Waddress does not fire on trivially non-null expressions.
            if lp and isinstance(n.right, c_ast.Constant) and const_int(n.right) == 0:
                if isinstance(n.left, c_ast.UnaryOp) and n.left.op == '&':
                    n.left = mk_cast('__UINTPTR_TYPE__', n.left)
                elif isinstance(n.left, c_ast.BinaryOp) and n.left.op in ('+', '-') and ptr_or_known_ptr(n.left):
                    n.left = mk_cast('__UINTPTR_TYPE__', n.left)
            elif rp and isinstance(n.left, c_ast.Constant) and const_int(n.left) == 0:
                if isinstance(n.right, c_ast.UnaryOp) and n.right.op == '&':
                    n.right = mk_cast('__UINTPTR_TYPE__', n.right)
                elif isinstance(n.right, c_ast.BinaryOp) and n.right.op in ('+', '-') and ptr_or_known_ptr(n.right):
                    n.right = mk_cast('__UINTPTR_TYPE__', n.right)

        # 5) Pointer used as an array subscript (guest word index) and divide-by-zero trap idioms.
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.ArrayRef):
                st = expr_type(n.subscript)
                if is_ptr_txt(st):
                    n.subscript = mk_cast('__UINTPTR_TYPE__', n.subscript)
            elif isinstance(n, c_ast.BinaryOp) and n.op in ('/', '%'):
                if isinstance(n.right, c_ast.Constant) and const_int(n.right) == 0:
                    n.op = '*'
                    n.right = c_ast.Constant('int', '0')

        # 6) Switch on pointer-valued condition (guest word switch), float bitops,
        # pointer arithmetic with float/pointer differences, and integer-called values.
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.Switch):
                ct = expr_type(n.cond)
                if is_ptr_txt(ct):
                    n.cond = mk_cast('u32', mk_cast('__UINTPTR_TYPE__', n.cond))
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.BinaryOp):
                if n.op in ('&', '|', '^', '<<', '>>', '%'):
                    if n.left is not None and is_ptr_txt(expr_type(n.left)):
                        n.left = mk_cast('__UINTPTR_TYPE__', n.left)
                    if n.right is not None and is_ptr_txt(expr_type(n.right)):
                        n.right = mk_cast('__UINTPTR_TYPE__', n.right)
                    if is_float_e(n.left):
                        n.left = cvt_s32(n.left)
                    if is_float_e(n.right):
                        n.right = cvt_s32(n.right)
                elif n.op in ('+', '-'):
                    lp, rp = is_ptr_txt(expr_type(n.left)), is_ptr_txt(expr_type(n.right))
                    if n.op == '-' and lp and rp:
                        lt, rt = norm(expr_type(n.left)), norm(expr_type(n.right))
                        if lt != rt:
                            n.left = mk_cast('u8 *', n.left)
                            n.right = mk_cast('u8 *', n.right)
                    elif lp and not rp:
                        if is_float_e(n.right):
                            n.right = cvt_s32(n.right)
                    elif rp and not lp:
                        if is_float_e(n.left):
                            n.left = cvt_s32(n.left)
        for n in list(walk(self.fd.body)):
            if not isinstance(n, c_ast.FuncCall):
                continue
            if not isinstance(n.name, c_ast.ID):
                if isinstance(n.name, c_ast.Cast):
                    continue
                if isinstance(n.name, c_ast.StructRef):
                    continue
                if (isinstance(n.name, c_ast.UnaryOp) and n.name.op == '*'
                        and isinstance(n.name.expr, c_ast.ID)):
                    continue
                args = n.args.exprs if (n.args is not None and n.args.exprs is not None) else []
                pts = []
                for a in args:
                    at = expr_type(a)
                    if is_ptr_txt(at):
                        pts.append('void *')
                    elif (at or '').strip().startswith(('float', 'double')):
                        pts.append('float')
                    else:
                        pts.append('u32')
                if not pts:
                    pts = ['void']
                n.name = c_ast.Cast(to_type=mk_fnptr(pts), expr=mk_cast('__INTPTR_TYPE__', n.name))
        for n in list(walk(self.fd.body)):
            if isinstance(n, c_ast.FuncCall) and isinstance(n.name, c_ast.ID) and n.name.name == '__builtin_strncpy':
                args = n.args.exprs if (n.args is not None and n.args.exprs is not None) else []
                if len(args) >= 2 and not is_ptr_txt(expr_type(args[0])):
                    args[0] = mk_cast('char *', mk_cast('__INTPTR_TYPE__', args[0]))
                for i, a in enumerate(args):
                    if i < 2 and is_ptr_txt(expr_type(a)) and norm(expr_type(a)) not in ('char*', 'void*'):
                        args[i] = mk_cast('char *', a)
                n.args = c_ast.ExprList(args)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Switch):
                ct = expr_type(n.cond)
                if is_ptr_txt(ct):
                    n.cond = mk_cast('u32', mk_cast('__UINTPTR_TYPE__', n.cond))
                elif (ct or '').strip().startswith(('float', 'double')):
                    n.cond = c_ast.FuncCall(c_ast.ID('gt_fpu_bits'), c_ast.ExprList([n.cond]))

    def improve_local_names(self):
        locals_decl = {}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Decl) and n.name and not isinstance(n, c_ast.Typename):
                if n.name == getattr(self, 'frame_var', None):
                    continue
                if n.name in self.param_names.values():
                    continue
                locals_decl[n.name] = n
        if not locals_decl:
            return
        usage = {k: {'field': False, 'index': False, 'call': False, 'arith': False,
                     'cmp': False, 'assign': False, 'addr': False} for k in locals_decl}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.StructRef) and isinstance(n.name, c_ast.ID):
                if n.name.name in usage:
                    usage[n.name.name]['field'] = True
            elif isinstance(n, c_ast.ArrayRef) and isinstance(n.name, c_ast.ID):
                if n.name.name in usage:
                    usage[n.name.name]['index'] = True
                if isinstance(n.subscript, c_ast.ID) and n.subscript.name in usage:
                    usage[n.subscript.name]['index'] = True
            elif isinstance(n, c_ast.FuncCall):
                if isinstance(n.name, c_ast.ID) and n.name.name in usage:
                    usage[n.name.name]['call'] = True
                for a in (n.args.exprs if (n.args and n.args.exprs) else []):
                    if isinstance(a, c_ast.ID) and a.name in usage:
                        usage[a.name]['call'] = True
                    elif isinstance(a, c_ast.UnaryOp) and a.op == '&' and isinstance(a.expr, c_ast.ID) and a.expr.name in usage:
                        usage[a.expr.name]['addr'] = True
            elif isinstance(n, c_ast.BinaryOp):
                for side in (n.left, n.right):
                    if isinstance(side, c_ast.ID) and side.name in usage:
                        if n.op in ('+', '-'):
                            if isinstance(side, c_ast.ID):
                                usage[side.name]['arith'] = True
                        elif n.op in ('<', '>', '<=', '>=', '==', '!='):
                            usage[side.name]['cmp'] = True
            elif isinstance(n, c_ast.Assignment):
                if isinstance(n.lvalue, c_ast.ID) and n.lvalue.name in usage:
                    usage[n.lvalue.name]['assign'] = True
                    if isinstance(n.rvalue, c_ast.FuncCall):
                        usage[n.lvalue.name]['call'] = True
                if isinstance(n.rvalue, c_ast.ID) and n.rvalue.name in usage:
                    usage[n.rvalue.name]['assign'] = True
            elif isinstance(n, c_ast.Cast):
                if isinstance(n.expr, c_ast.ID) and n.expr.name in usage:
                    pass
        used = set(self.used_names)
        # include external/global names to avoid shadowing
        for ex in self.externs:
            mm = re.search(r'(\w+)\s*(?:\(|;|\[)', ex)
            if mm:
                used.add(mm.group(1))
        used.add(self.name)
        vocab = {
            'array': ['buffer', 'array', 'byte_block', 'storage', 'scratch', 'table_area', 'memory_block', 'raw_bytes', 'work_area', 'data_block'],
            'field_ptr': ['object_ptr', 'item_ptr', 'node_ptr', 'record_ptr', 'owner_ptr', 'target_ptr', 'slot_ptr', 'entry_ptr', 'context_ptr', 'link_ptr', 'handle_ptr', 'ref_ptr', 'child_ptr', 'element_ptr'],
            'arith_ptr': ['cursor', 'scan_ptr', 'walk_ptr', 'offset_ptr', 'position_ptr', 'range_ptr', 'limit_ptr', 'next_ptr', 'step_ptr', 'base_ptr', 'byte_ptr', 'iter_ptr', 'source_ptr', 'dest_ptr'],
            'slot': ['slot_ptr', 'out_slot', 'ref_slot', 'frame_slot', 'address_slot', 'result_slot', 'store_slot', 'target_slot'],
            'ptr': ['aux_ptr', 'temp_ptr', 'call_ptr', 'data_ptr', 'work_ptr', 'state_ptr', 'value_ptr', 'context_ptr', 'target', 'handle', 'link', 'ref', 'item', 'object'],
            'float': ['value_f', 'scale_f', 'ratio_f', 'factor_f', 'weight_f', 'delta_f', 'time_f', 'rate_f', 'level_f', 'offset_f', 'limit_f', 'range_f', 'amount_f', 'gain_f', 'output_f'],
            'index': ['index', 'count', 'position', 'limit', 'step', 'slot_index', 'entry_index', 'item_index', 'range_index', 'cursor_index', 'max_count', 'next_index', 'start_index', 'end_index'],
            'arith': ['offset', 'delta', 'distance', 'stride', 'amount', 'adjustment', 'increment', 'shift', 'size', 'byte_offset', 'element_count', 'error_margin', 'base_offset', 'step_size', 'total', 'difference'],
            'cmp': ['state', 'status', 'mode', 'flag', 'kind', 'result', 'code', 'category', 'condition', 'signal', 'phase', 'level', 'type_value', 'status_code'],
            'call': ['result', 'call_result', 'out_value', 'status_value', 'op_result', 'computed', 'response', 'outcome', 'return_value', 'sum_value', 'evaluation', 'value_result', 'query_result', 'api_result'],
            'default': ['word', 'value', 'data_word', 'field_value', 'raw_word', 'bits', 'code_word', 'token', 'payload', 'raw_value', 'cell', 'slot_value', 'entry_value', 'quantity', 'number']
        }
        cat_cursor = {}
        def make_cat(cat):
            names = vocab.get(cat, vocab['default'])
            k = cat_cursor.get(cat, 0)
            while k < len(names) and names[k] in used:
                k += 1
            if k < len(names):
                cand = names[k]; cat_cursor[cat] = k + 1
            else:
                idx = k - len(names) + 1
                base = names[-1]
                cand = '%s_%d' % (base, idx)
                while cand in used:
                    idx += 1; cand = '%s_%d' % (base, idx)
                cat_cursor[cat] = k + 1
            used.add(cand)
            return cand
        ren = {}
        for old, d in locals_decl.items():
            t = ctype_text(d.type)
            u = usage[old]
            isptr = '*' in t
            isarr = isinstance(d.type, c_ast.ArrayDecl)
            if isarr:
                cat = 'array'
            elif isptr:
                if u['field']:
                    cat = 'field_ptr'
                elif u['arith'] or u['index']:
                    cat = 'arith_ptr'
                elif u['addr']:
                    cat = 'slot'
                else:
                    cat = 'ptr'
            elif t.startswith('float') or t.startswith('double'):
                cat = 'float'
            elif u['index']:
                cat = 'index'
            elif u['arith']:
                cat = 'arith'
            elif u['cmp']:
                cat = 'cmp'
            elif u['call']:
                cat = 'call'
            else:
                cat = 'default'
            ren[old] = make_cat(cat)
        for old, new in ren.items():
            d = locals_decl[old]
            d.name = new
            set_typename_declname(d.type, new)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.ID) and n.name in ren:
                n.name = ren[n.name]
        self.local_names = {k: ren.get(v, v) for k, v in self.local_names.items()}
        self.decls = self.collect_decls()

    def fix_view_local_decls(self):
        self.decls = self.collect_decls()
        for n in walk(self.fd.body):
            if not isinstance(n, c_ast.StructRef) or not isinstance(n.name, c_ast.ID):
                continue
            if id(n) not in getattr(self, 'member_meta', {}):
                continue
            vn, _off = self.member_meta[id(n)]
            if vn not in getattr(self, 'view_types', {}):
                continue
            sname = self.view_types[vn][0]
            nm = n.name.name
            d = self.decls.get(nm)
            if d is None:
                continue
            if isinstance(d.type, c_ast.PtrDecl):
                base = ptr_pointee(d.type)
                if base is not None and ctype_text(base) == sname:
                    continue
            t = c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                    type=c_ast.IdentifierType([sname])))
            d.type = t
            set_typename_declname(d.type, d.name)
        self.decls = self.collect_decls()

    def fix_pointer_subscripts(self):
        u32p = c_ast.Typename(name=None, quals=[], align=None,
                              type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                  type=c_ast.IdentifierType(['u32']))))
        def base_txt(e):
            try:
                t = self._type_text_of(e)
            except Exception:
                t = None
            if not t:
                try:
                    t = self.ptr_key(e)
                except Exception:
                    t = None
            return (t or '').replace(' ', '')
        for _ in range(200):
            changed = False
            for n in walk(self.fd.body):
                if not isinstance(n, c_ast.ArrayRef):
                    continue
                b = n.name
                # frame array fields themselves must keep C array indexing by pointer stride
                if (isinstance(b, c_ast.StructRef) and isinstance(b.name, c_ast.ID)
                        and b.name.name == getattr(self, 'frame_var', None)
                        and isinstance(b.field, c_ast.ID) and hasattr(self, 'frame_fields')):
                    info = self.frame_fields.get(b.field.name)
                    if info is not None and info.get('arr'):
                        continue
                if isinstance(b, c_ast.Cast) and is_pointer_type(b.to_type):
                    tt = b.to_type.type if isinstance(b.to_type, c_ast.Typename) else b.to_type
                    if self._norm_type(ctype_text(tt)) == 'u32*':
                        continue
                bt = base_txt(b)
                if any(x in bt for x in ('LocalView', 'Arg', 'Vtable', 'GenObj', 'GenVt')):
                    if '*' in bt:
                        nc = c_ast.Cast(to_type=u32p, expr=b)
                        self.expr_types[id(nc)] = 'u32 *'
                        self.expr_ptrs.add(id(nc))
                        n.name = nc
                        self.expr_types[id(n)] = 'u32'
                        self.expr_ptrs.discard(id(n))
                        changed = True
                        break
            if not changed:
                break
        self.decls = self.collect_decls()

    def simplify_redundant_casts(self):
        def is_pointer_expr(e):
            if e is None:
                return False
            try:
                if self.expr_ptr(e):
                    return True
            except Exception:
                pass
            try:
                t = self._type_text_of(e) or ''
            except Exception:
                t = ''
            if '*' in t:
                return True
            if isinstance(e, c_ast.ID):
                d = self.decls.get(e.name)
                if d is not None and is_pointer_type(d.type):
                    return True
            return False
        def ctxt(n):
            tt = n.to_type.type if isinstance(n.to_type, c_ast.Typename) else n.to_type
            try:
                return ctype_text(tt).replace(' ', '')
            except Exception:
                return ''
        u8_t = c_ast.Typename(name=None, quals=[], align=None,
                              type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                  type=c_ast.IdentifierType(['u8']))))
        def is_u32_cast(e):
            if isinstance(e, c_ast.Cast) and not is_pointer_type(e.to_type):
                try:
                    return ctxt(e) in ('u32', 's32')
                except Exception:
                    return False
            return False
        for _ in range(30):
            changed = False
            parent = self.build_parent_map()
            for n in list(walk(self.fd.body)):
                par0 = parent.get(id(n))
                # (s32)(ptr_a - ptr_b) is a no-op on the 32-bit target.
                if (isinstance(n, c_ast.Cast) and not is_pointer_type(n.to_type)
                        and ctxt(n) in ('u32', 's32') and isinstance(n.expr, c_ast.BinaryOp)
                        and n.expr.op == '-'
                        and is_pointer_expr(n.expr.left) and is_pointer_expr(n.expr.right)):
                    self.replace_recursive(self.fd.body, lambda x, old=n: old.expr if x is old else x)
                    changed = True
                    break
                # Prefer a concrete pointer field member when casting a void-pointer
                # view field back to its typed pointer.
                if (isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type) and not is_func_ptr_type(n.to_type)
                        and isinstance(n.expr, c_ast.StructRef) and isinstance(n.expr.field, c_ast.ID)
                        and id(n.expr) in getattr(self, 'member_meta', {})):
                    vn, offm = self.member_meta[id(n.expr)]
                    if vn in getattr(self, 'view_types', {}):
                        sn = self.view_types[vn][0]
                        tgt = ctxt(n)
                        for sn0, placed, _e in getattr(self, 'new_structs', []):
                            if sn0 != sn:
                                continue
                            fts = sorted({t for o, t in placed if o == offm})
                            candft = [t for t in fts if t.replace(' ', '') == tgt]
                            if candft:
                                ftc = candft[0]
                                fm = field_member_name(offm, ftc, fts)
                                if n.expr.field.name != fm:
                                    n.expr.field.name = fm
                                self.replace_recursive(self.fd.body, lambda x, old=n: old.expr if x is old else x)
                                changed = True
                                break
                        if changed:
                            break
                if (isinstance(n, c_ast.Cast) and not is_pointer_type(n.to_type)
                        and ctxt(n) in ('u32', 's32') and is_pointer_expr(n.expr)
                        and isinstance(par0, c_ast.BinaryOp) and par0.op in ('==', '!=')
                        and ((isinstance(par0.left, c_ast.Constant) and par0.left.value in ('0', '0x0'))
                             or (isinstance(par0.right, c_ast.Constant) and par0.right.value in ('0', '0x0')))):
                    self.replace_recursive(self.fd.body, lambda x, old=n: old.expr if x is old else x)
                    changed = True
                    break
                # Rewrite pointer-vs-pointer comparisons wrapped in (u32|s32) casts to (u8 *) comparisons.
                if (isinstance(n, c_ast.BinaryOp) and n.op in ('==', '!=', '<', '<=', '>', '>=')):
                    l_is = is_u32_cast(n.left) and is_pointer_expr(n.left.expr)
                    r_is = is_u32_cast(n.right) and is_pointer_expr(n.right.expr)
                    if (l_is and r_is) or (l_is and is_pointer_expr(n.right)) or (r_is and is_pointer_expr(n.left)):
                        nl = c_ast.Cast(to_type=u8_t, expr=n.left.expr if l_is else n.left)
                        nr = c_ast.Cast(to_type=u8_t, expr=n.right.expr if r_is else n.right)
                        n.left, n.right = nl, nr
                        changed = True
                        break
                # Unwrap dead integer-via-pointer round-trips: (u32)((T *) const) -> const, (u32)((T *)((s32) ptr)) -> (u32) ptr.
                if (is_u32_cast(n) and isinstance(n.expr, c_ast.Cast) and is_pointer_type(n.expr.to_type)
                        and not is_func_ptr_type(n.expr.to_type)):
                    inner_e = n.expr.expr
                    if self._const_off(inner_e) is not None:
                        self.replace_recursive(self.fd.body, lambda x, old=n, rep=inner_e: rep if x is old else x)
                        changed = True
                        break
                    if is_u32_cast(inner_e) and is_pointer_expr(inner_e.expr):
                        n.expr = inner_e.expr
                        changed = True
                        break
                # Rewrite pointer-vs-sentinel constant comparisons ((u32|s32) ptr) ==/-1 to ptr == (void *)(__INTPTR_TYPE__)(-1).
                if (isinstance(n, c_ast.BinaryOp) and n.op in ('==', '!=')):
                    for side_attr, other_attr in (('left', 'right'), ('right', 'left')):
                        side = getattr(n, side_attr)
                        other = getattr(n, other_attr)
                        cv = self._const_off(other)
                        if is_u32_cast(side) and is_pointer_expr(side.expr) and cv is not None:
                            if cv == 0:
                                setattr(n, side_attr, side.expr)
                            else:
                                intptr_t = c_ast.Typename(name=None, quals=[], align=None,
                                    type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['__INTPTR_TYPE__'])))
                                voidp_t = c_ast.Typename(name=None, quals=[], align=None,
                                    type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                        type=c_ast.IdentifierType(['void']))))
                                setattr(n, side_attr, side.expr)
                                setattr(n, other_attr, c_ast.Cast(to_type=voidp_t, expr=c_ast.Cast(to_type=intptr_t, expr=other)))
                            changed = True
                            break
                    if changed:
                        break
                # Rewrite pointer difference ((s32|u32) p1) - ((s32|u32) p2) -> ((u8 *) p1) - ((u8 *) p2).
                if (isinstance(n, c_ast.BinaryOp) and n.op == '-'
                        and is_u32_cast(n.left) and is_pointer_expr(n.left.expr)
                        and is_u32_cast(n.right) and is_pointer_expr(n.right.expr)):
                    n.left = c_ast.Cast(to_type=u8_t, expr=n.left.expr)
                    n.right = c_ast.Cast(to_type=u8_t, expr=n.right.expr)
                    changed = True
                    break
                # Reassociate ((s32|u32) p1) + (x - ((s32|u32) p2)) -> (((u8 *) p1) - ((u8 *) p2)) + x.
                if (isinstance(n, c_ast.BinaryOp) and n.op == '+'
                        and is_u32_cast(n.left) and is_pointer_expr(n.left.expr)
                        and isinstance(n.right, c_ast.BinaryOp) and n.right.op == '-'
                        and is_u32_cast(n.right.right) and is_pointer_expr(n.right.right.expr)):
                    diff_node = c_ast.BinaryOp('-', c_ast.Cast(to_type=u8_t, expr=n.left.expr),
                                               c_ast.Cast(to_type=u8_t, expr=n.right.right.expr))
                    n.left = diff_node
                    n.right = n.right.left
                    changed = True
                    break
                # Rewrite ((void *) ((u32|s32 *) base)[idx]) -> ((void **) base)[idx] and ((u32|s32 *) base)[idx] = (u32|s32) ptr -> ((void **) base)[idx] = ptr.
                voidpp_t2 = c_ast.Typename(name=None, quals=[], align=None,
                    type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                        type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType(['void'])))))
                if (isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type) and not is_func_ptr_type(n.to_type)
                        and isinstance(n.expr, c_ast.ArrayRef)
                        and isinstance(n.expr.name, c_ast.Cast) and is_pointer_type(n.expr.name.to_type)
                        and ctxt(n.expr.name) in ('u32*', 's32*')):
                    n.expr.name = c_ast.Cast(to_type=voidpp_t2, expr=n.expr.name.expr)
                    changed = True
                    break
                if (isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ArrayRef)
                        and isinstance(n.lvalue.name, c_ast.Cast) and is_pointer_type(n.lvalue.name.to_type)
                        and ctxt(n.lvalue.name) in ('u32*', 's32*')
                        and is_u32_cast(n.rvalue) and is_pointer_expr(n.rvalue.expr)):
                    n.lvalue.name = c_ast.Cast(to_type=voidpp_t2, expr=n.lvalue.name.expr)
                    n.rvalue = n.rvalue.expr
                    changed = True
                    break
                # Promote extern integer callee cast directly to a pointer to a void *-returning alias.
                if (isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type) and not is_func_ptr_type(n.to_type)
                        and isinstance(n.expr, c_ast.FuncCall) and isinstance(n.expr.name, c_ast.ID)):
                    cnm = n.expr.name.name
                    maddr = re.search(r'_([0-9a-fA-F]{8})$', cnm)
                    if maddr and cnm != self.name:
                        matched_ex = None
                        for ex in self.externs:
                            mm = re.match(r'^extern\s+(?:u32|s32|u16|s16|u8|s8)\s+' + re.escape(cnm) + r'\s*\(([^)]*)\);$', ex)
                            if mm:
                                matched_ex = mm.group(1)
                                break
                        if matched_ex is not None:
                            taddr = int(maddr.group(1), 16)
                            pstr = matched_ex.strip()
                            plist = [] if pstr in ('', 'void') else [p.strip() for p in pstr.split(',')]
                            ptypes = [re.sub(r'\s+\w+$', '', p.replace('*', '* ')).strip() for p in plist]
                            nsym = direct_callee_symbol(taddr, 'void *', ptypes)
                            new_ex = 'extern void *%s(%s);' % (nsym, matched_ex)
                            if new_ex not in self.externs:
                                self.externs.append(new_ex)
                            n.expr.name = c_ast.ID(nsym)
                            changed = True
                            break
                if (isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type) and not is_func_ptr_type(n.to_type)):
                    # strip an integer round-trip inside a pointer cast: (u8 *)((s32) p) -> (u8 *) p
                    if isinstance(n.expr, c_ast.Cast) and not is_pointer_type(n.expr.to_type):
                        try:
                            itag = ctxt(n.expr)
                        except Exception:
                            itag = ''
                        if itag in ('u32', 's32') and is_pointer_expr(n.expr.expr):
                            n.expr = n.expr.expr
                            changed = True
                            break
                    if is_pointer_expr(n.expr):
                        try:
                            it = (self._type_text_of(n.expr) or '').replace(' ', '')
                        except Exception:
                            it = ''
                        outer0 = ctxt(n)
                        if it == outer0:
                            self.replace_recursive(self.fd.body, lambda x, old=n: old.expr if x is old else x)
                            changed = True
                            break
                if isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type) and not is_func_ptr_type(n.to_type):
                    u8pp_t = c_ast.Typename(name=None, quals=[], align=None,
                                            type=c_ast.PtrDecl(quals=[], type=c_ast.PtrDecl(quals=[],
                                                type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                                    type=c_ast.IdentifierType(['u8'])))))
                    def _has_ptr_in_chain(node):
                        if is_pointer_expr(node):
                            return True
                        if isinstance(node, c_ast.BinaryOp) and node.op in ('+', '-'):
                            return _has_ptr_in_chain(node.left) or _has_ptr_in_chain(node.right)
                        return False
                    # Walk nested +/- chains inside a pointer cast and replace ((s32|u32) ptr) or *((s32|u32 *) p) with byte pointer.
                    def _rewrite_ptr_add_chain(node):
                        if is_u32_cast(node) and is_pointer_expr(node.expr):
                            return c_ast.Cast(to_type=u8_t, expr=node.expr), True
                        if (isinstance(node, c_ast.UnaryOp) and node.op == '*'
                                and isinstance(node.expr, c_ast.Cast) and is_pointer_type(node.expr.to_type)
                                and ctxt(node.expr) in ('s32*', 'u32*')):
                            return c_ast.UnaryOp('*', c_ast.Cast(to_type=u8pp_t, expr=node.expr.expr)), True
                        if isinstance(node, c_ast.BinaryOp) and node.op in ('+', '-'):
                            if not _has_ptr_in_chain(node.right):
                                nl, cl = _rewrite_ptr_add_chain(node.left)
                                if cl:
                                    return c_ast.BinaryOp(node.op, nl, node.right), True
                            if node.op == '+' and not _has_ptr_in_chain(node.left):
                                nr, cr = _rewrite_ptr_add_chain(node.right)
                                if cr:
                                    return c_ast.BinaryOp('+', nr, node.left), True
                        return node, False
                    e = n.expr
                    if isinstance(e, c_ast.BinaryOp) and e.op in ('+', '-') and not _has_ptr_in_chain(e):
                        newbin, did_chain = _rewrite_ptr_add_chain(e)
                        if did_chain:
                            outer = ctxt(n)
                            par = parent.get(id(n))
                            drop = False
                            if isinstance(par, c_ast.Assignment) and par.rvalue is n and isinstance(par.lvalue, c_ast.ID):
                                lt = (self._type_text_of(par.lvalue) or '').replace(' ', '')
                                drop = lt in ('void*', 'u8*', 's8*', 'char*')
                            elif isinstance(par, c_ast.FuncCall) and n in (par.args.exprs if par.args and par.args.exprs else []):
                                drop = outer in ('void*', 'u8*', 's8*', 'char*')
                            newnode = newbin if (drop and outer in ('void*', 'u8*', 's8*', 'char*')) else c_ast.Cast(to_type=n.to_type, expr=newbin)
                            self.replace_recursive(self.fd.body, lambda x, old=n, new=newnode: new if x is old else x)
                            changed = True
                            break
                if not isinstance(n, c_ast.Cast):
                    continue
                inner = n.expr
                while isinstance(inner, c_ast.Cast):
                    if is_pointer_type(n.to_type) and is_pointer_type(inner.to_type):
                        if is_func_ptr_type(n.to_type) or is_func_ptr_type(inner.to_type):
                            break
                        n.expr = inner.expr
                        changed = True
                        inner = n.expr
                        continue
                    if ctxt(n) == ctxt(inner):
                        n.expr = inner.expr
                        changed = True
                        inner = n.expr
                        continue
                    break
                if changed:
                    break
            if not changed:
                break
        # Hoist repeated byte-pointer casts of immutable parameters/locals.
        assigned = set()
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.Assignment) and isinstance(n.lvalue, c_ast.ID):
                assigned.add(n.lvalue.name)
        casts = {}
        for n in walk(self.fd.body):
            if (isinstance(n, c_ast.Cast) and is_pointer_type(n.to_type)
                    and not is_func_ptr_type(n.to_type) and isinstance(n.expr, c_ast.ID)
                    and n.expr.name not in assigned and n.expr.name != getattr(self, 'frame_var', None)):
                try:
                    if ctxt(n) == 'u8*':
                        casts.setdefault(n.expr.name, []).append(n)
                except Exception:
                    pass
        used = set()
        for n in walk(self.fd):
            if isinstance(n, c_ast.ID) and n.name:
                used.add(n.name)
        repl = {}
        for vn, ns in casts.items():
            if len(ns) < 2:
                continue
            alias = vn + '_bytes'
            while alias in used:
                alias += '_1'
            used.add(alias)
            for cnode in ns:
                repl[id(cnode)] = alias
            # insert declaration at top of function body
            d = c_ast.Decl(name=alias, quals=[], align=None, storage=[], funcspec=[],
                           type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                type=c_ast.IdentifierType(['u8']))),
                           init=c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                                type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                                    type=c_ast.IdentifierType(['u8'])))), expr=c_ast.ID(vn)),
                           bitsize=None)
            set_typename_declname(d.type, alias)
            if self.fd.body.block_items is None:
                self.fd.body.block_items = []
            ins_at = 0
            while ins_at < len(self.fd.body.block_items) and isinstance(self.fd.body.block_items[ins_at], c_ast.Decl):
                ins_at += 1
            self.fd.body.block_items.insert(ins_at, d)
        if repl:
            self.replace_recursive(self.fd.body, lambda x: c_ast.ID(repl[id(x)]) if id(x) in repl else x)

    def apply_field_aliases(self):
        """Finalize union member names for fields accessed with multiple types."""
        if not hasattr(self, 'member_meta'):
            return
        meta = self.member_meta
        node_ft = {}
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.StructRef) and id(n) in meta and isinstance(n.field, c_ast.ID):
                vn, off = meta[id(n)]
                if vn not in self.view_types:
                    continue
                ft = getattr(self, 'expr_types', {}).get(id(n))
                if ft is None:
                    ft = self.view_types[vn][1].get(off)
                if ft is None:
                    continue
                node_ft[id(n)] = ft
                sname = self.view_types[vn][0]
                by = {}
                for sn, placed, end in self.new_structs:
                    if sn == sname:
                        for o, f in placed:
                            by.setdefault(o, set()).add(f)
                        break
                by.setdefault(off, set()).add(ft)
                placed = sorted((o, f) for o, fs in by.items() for f in sorted(fs))
                end = max((o + (4 if '*' in f else type_size_str(f)) for o, f in placed), default=0)
                for i, (sn, pl, en) in enumerate(self.new_structs):
                    if sn == sname:
                        self.new_structs[i] = (sn, placed, end)
                        break
        by_struct = {}
        for sn, placed, end in self.new_structs:
            for off, ft in placed:
                by_struct.setdefault(sn, {}).setdefault(off, set()).add(ft)
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.StructRef) and id(n) in node_ft and isinstance(n.field, c_ast.ID):
                vn, off = meta[id(n)]
                sname = self.view_types[vn][0]
                fts = by_struct.get(sname, {}).get(off, {node_ft[id(n)]})
                n.field.name = field_member_name(off, node_ft[id(n)], fts)

    def emit_header_parts(self):
        self.render_vt_parts()
        parts = []
        fd = self.render_frame_def()
        if fd:
            parts.append(fd)
        parts.extend(self.vt_typedefs)
        parts.extend(self.vt_structs)
        return parts

    def emit(self):
        # Negative inferred field offsets are byte-before-object accesses.
        neg_sr = []
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.StructRef) and isinstance(n.field, c_ast.ID):
                m = re.match(r'^(u8|s8|u16|s16|u32|s32|voidptr|ptr)_-([0-9a-fA-F]+)$', n.field.name)
                if m:
                    neg_sr.append((n, m.group(1), -int(m.group(2), 16)))
        for n, pre, off in neg_sr:
            ty = {'u8': 'u8', 's8': 's8', 'u16': 'u16', 's16': 's16',
                  'u32': 'u32', 's32': 's32', 'voidptr': 'void *', 'ptr': 'void *'}[pre]
            base = c_ast.ArrayRef(c_ast.Cast(to_type=c_ast.Typename(name=None, quals=[], align=None,
                type=ctype_node(ty + ' *')), expr=n.name), c_ast.Constant('int', str(off)))
            replace_parent_of(self.fd.body, n, base)
        # Late passes can synthesize view accesses on extern pointer globals.
        for n in walk(self.fd.body):
            if isinstance(n, c_ast.StructRef) and isinstance(n.name, c_ast.ID):
                base_vn = n.name.name
                if base_vn in self.view_types and self.extern_type_for(base_vn)[0] is not None:
                    sname = self.view_types[base_vn][0]
                    tn = c_ast.Typename(name=None, quals=[], align=None,
                        type=c_ast.PtrDecl(quals=[], type=c_ast.TypeDecl(declname=None, quals=[], align=None,
                            type=c_ast.IdentifierType([sname]))))
                    n.name = c_ast.Cast(to_type=tn, expr=n.name)
        self.apply_field_aliases()
        self.render_vt_parts()
        gen = c_generator.CGenerator()
        cl = gen.visit(self.fd)
        # strict prototypes: zero-arg function definition must be (void)
        cl = re.sub(r'\b' + re.escape(self.name) + r'\s*\(\s*\)', self.name + '(void)', cl, count=1)
        cl = cl.replace('(unsigned long)', '')
        cl = re.sub(r'\bcode\s*\*\s*', 'GenCode ', cl)
        cl = re.sub(r'\b' + re.escape(self.name) + r'\s*\(\s*\)(\s*\{)', self.name + r'(void)\1', cl)
        footer = []
        m_tp = re.search(r'^\s*(?:void|u8|s8|char)\s*\*\s*\w+;', cl, flags=re.M)
        if m_tp:
            hname = 'GenNeedsDestroy'
            out_lines = []
            changed_footer = False
            for line in cl.splitlines():
                mm = re.match(r'^(\s*)if \((?P<cond>.*)\)$', line)
                if (mm and '_0035c804(' in mm.group('cond') and '!= gen_' in mm.group('cond')
                        and '0xffffffff' in mm.group('cond') and 'frame.slot_' in mm.group('cond')):
                    cond = mm.group('cond')
                    mb = re.search(r'(frame\.slot_[0-9a-f]+(?:\[\d+\])?) \+ \(-0xc\)', cond)
                    if not mb:
                        mb = re.search(r'(frame\.slot_[0-9a-f]+(?:\[\d+\])?) \+ \(-4\)', cond)
                    mg = re.search(r'(gen_(?:arr[us]\w+|ptr)_[0-9a-fA-F]+)', cond)
                    if mb and mg:
                        base = mb.group(1)
                        magic = mg.group(1)
                        if ('(%s + (-0xc))' % base in cond or ('(%s + (-4))' % base in cond)
                                or (base + ' + (-0xc)') in cond or (base + ' + (-4)') in cond):
                            slotnm = base.rsplit('.', 1)[-1].split('[', 1)[0]
                            sinfo = getattr(self, 'frame_fields', {}).get(slotnm) or {}
                            if '*' in (sinfo.get('ptype') or ''):
                                line = '%sif (%s(%s, %s))' % (mm.group(1), hname, base, magic)
                                changed_footer = True
                out_lines.append(line)
            cl = '\n'.join(out_lines)
            if changed_footer:
                helper = (
                    'extern s32 gt_gen_xadd_0035c804(void *ptr, s32 delta);\n'
                    'static __inline__ __attribute__((unused)) int %s(void *block, const void *magic)\n'
                    '{\n'
                    '    void *header = (void *) ((u8 *) block + (-0xc));\n'
                    '    if (header == magic) return 0;\n'
                    '    return gt_gen_xadd_0035c804((u8 *) block + (-4), 0xffffffff) < 1;\n'
                    '}' % hname)
                footer.append(helper)
        self._footer_parts = footer
        src = '/* GT PSP EBOOT 0x%s - %s */\n' % (self.a8, comment_for(self.row, self.name))
        src += '#include "%s.h"\n' % self.header_name
        # diagnostics are set once in the shared folder header (persist across #include)
        src += ''
        src += cl.strip() + '\n'
        src = add_float_suffix(src)
        if any(isinstance(n, c_ast.Switch) for n in walk(self.fd.body)):
            src += '/* gt-local-literal: compiler-generated switch jump table */\n'
        # header prototype from declaration
        pdecl = c_generator.CGenerator().visit(self.fd.decl)
        pdecl = re.sub(r'\b' + re.escape(self.name) + r'\s*\(\s*\)\s*;?\s*$', self.name + '(void)', pdecl, count=1)
        pdecl = re.sub(r'\bcode\s*\*\s*', 'GenCode ', pdecl)
        pdecl = pdecl.replace('(unsigned long)', '')
        self.proto = pdecl.strip() + ';'
        self.header_parts = self.emit_header_parts()
        return src

def type_size_str(ts):
    ts = ts.strip()
    if '*' in ts: return 4
    if ts in ('u8','s8','char'): return 1
    if ts in ('u16','s16'): return 2
    if ts in ('u32','s32','float','int'): return 4
    if ts in ('u64','s64','double'): return 8
    return 4

def type_member_tag(ts):
    ts = ts.strip()
    if ts == 'void *': return 'voidptr'
    if '*' in ts or ts in ('GenCode', 'code') or ts.startswith(('Vcall_', 'FnPtr_', 'GenVfn_', 'GenFp_')):
        return 'ptr'
    if ts == 'float': return 'f32'
    if ts == 'double': return 'f64'
    if ts in ('u8','s8','u16','s16','u32','s32','u64','s64'): return ts
    return re.sub(r'[^A-Za-z0-9]+', '_', ts).strip('_') or 'u32'

FIELD_MEMBER_RE = re.compile(r'^(?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|ptr|voidptr|f)_([0-9a-fA-F]+)(?:_[A-Za-z0-9]+)*$')
def parse_field_member(name):
    m = FIELD_MEMBER_RE.match(name or '')
    return int(m.group(1), 16) if m else None

def field_member_name(off, ft, types):
    tag = type_member_tag(ft)
    return '%s_%x' % (tag, off)

def field_group_types(placed):
    by = collections.OrderedDict()
    for off, ft in placed:
        by.setdefault(off, set()).add(ft)
    # Collapse multiple types sharing a member tag (e.g. concrete and void
    # pointers) to one canonical member; the C union cannot repeat a name.
    out = collections.OrderedDict()
    for off, fts in by.items():
        chosen = []
        seen = {}
        for ft in sorted(fts):
            tag = type_member_tag(ft)
            prev = seen.get(tag)
            if prev is None:
                seen[tag] = ft
                chosen.append(ft)
            elif tag == 'ptr' and ((prev == 'void *' and ft != 'void *') or (ft.startswith('Vtable_') and not prev.startswith('Vtable_'))):
                seen[tag] = ft
                chosen[chosen.index(prev)] = ft
        out[off] = set(chosen)
    return out

def comment_for(row, name):
    n = row.get('name') or name
    return 'leaf helper'

def set_typename_declname(t, name):
    if t is None: return
    if isinstance(t, c_ast.TypeDecl):
        t.declname = name
    elif hasattr(t, 'type'):
        set_typename_declname(t.type, name)

def decl_pointer_scale(decl):
    if decl is None:
        return 1
    if id(decl) in GHIDRA_BYTE_DECLS:
        return 1
    t = decl.type
    # find PtrDecl below TypeDecl/ArrayDecl? For param Decl type is PtrDecl
    while isinstance(t, (c_ast.TypeDecl, c_ast.ArrayDecl)):
        t = t.type
    if isinstance(t, c_ast.PtrDecl):
        txt = ctype_text(t.type).replace(' ', '')
        if txt in ('code', 'GenCode', 'u8', 's8', 'void', 'char', 'undefined', 'undefined1'):
            return 1
        return type_size(t.type)
    return 1

def expr_scale(expr, decls):
    if isinstance(expr, c_ast.ID):
        d = decls.get(expr.name)
        return decl_pointer_scale(d)
    if isinstance(expr, c_ast.Cast):
        t = expr.to_type.type if isinstance(expr.to_type, c_ast.Typename) else expr.to_type
        while isinstance(t, (c_ast.TypeDecl, c_ast.ArrayDecl)):
            t = t.type
        if isinstance(t, c_ast.PtrDecl):
            return type_size(t.type)
        return 1
    if isinstance(expr, c_ast.BinaryOp) and expr.op in ('+','-'):
        # result pointer scale: pointer operand side
        sl = expr_scale(expr.left, decls)
        if sl != 1:
            return sl
        return expr_scale(expr.right, decls)
    return 1

def decompose_addr(expr, decls=None):
    """Return (base_var_name, byte offset) or (None, None)."""
    if decls is None: decls = {}
    if isinstance(expr, c_ast.Cast):
        # pointer casts are transparent for addressing; scalar casts are the
        # Ghidra idiom (int)ptr + byte_offset, so keep the byte base.
        tt = expr.to_type.type if isinstance(expr.to_type, c_ast.Typename) else expr.to_type
        while isinstance(tt, (c_ast.TypeDecl,)): tt = tt.type
        if isinstance(tt, c_ast.PtrDecl):
            return decompose_addr(expr.expr, decls)
        v, o = decompose_addr(expr.expr, decls)
        if v is not None:
            return v, o
        return None, None
    if isinstance(expr, c_ast.ID):
        return expr.name, 0
    if isinstance(expr, c_ast.BinaryOp) and expr.op in ('+','-'):
        c = const_int(expr.right)
        if c is not None:
            v, o = decompose_addr(expr.left, decls)
            if v is not None:
                sc = expr_scale(expr.left, decls)
                return v, o + (c if expr.op == '+' else -c) * sc
        c = const_int(expr.left)
        if c is not None and expr.op == '+':
            v, o = decompose_addr(expr.right, decls)
            if v is not None:
                sc = expr_scale(expr.right, decls)
                return v, o + c * sc
    return None, None

def const_int(n):
    if isinstance(n, c_ast.Constant):
        s = n.value.rstrip('uUlL')
        try:
            if s.startswith('0x') or s.startswith('0X'):
                v = int(s, 16)
            elif s.startswith('0') and len(s) > 1:
                v = int(s, 8)
            else:
                v = int(s, 10)
            if v >= 0x80000000 and v <= 0xffffffff:
                v -= 0x100000000
            return v
        except ValueError:
            return None
    return None

def extract_base_id(expr):
    while isinstance(expr, c_ast.Cast):
        expr = expr.expr
    if isinstance(expr, c_ast.ID):
        return expr.name
    return None

def child_set(root, name, val):
    m = re.match(r'^(\w+)\[(\d+)\]$', name)
    if m:
        getattr(root, m.group(1))[int(m.group(2))] = val
    else:
        setattr(root, name, val)

def child_get(root, name):
    m = re.match(r'^(\w+)\[(\d+)\]$', name)
    if m:
        return getattr(root, m.group(1))[int(m.group(2))]
    return getattr(root, name)

def replace_parent_of(root, old_node, new_node):
    """Replace old_node with new_node in tree rooted at root."""
    for name, child in root.children():
        if isinstance(child, list):
            for i, x in enumerate(child):
                if x is old_node:
                    child[i] = new_node
                    return True
                if replace_parent_of(x, old_node, new_node):
                    return True
        elif child is not None:
            if child is old_node:
                child_set(root, name, new_node)
                return True
            if replace_parent_of(child, old_node, new_node):
                return True
    return False

def add_float_suffix(s):
    # apply only to decimal/exp literals not already followed by f/F or part of identifier
    pat = r'(?<![A-Za-z0-9_.])((?:[0-9]+\.[0-9]*|\.[0-9]+)(?:[eE][-+]?[0-9]+)?|[0-9]+[eE][-+]?[0-9]+)(?![A-Za-z0-9_.fF])'
    s = re.sub(pat, lambda m: m.group(1) + 'f', s)
    # C90 warns on decimal constants above INT_MAX; force unsigned suffix.
    def bigdec(m):
        txt = m.group(1)
        try:
            return txt + 'u' if int(txt) > 2147483647 else txt
        except Exception:
            return txt
    return re.sub(r'(?<![A-Za-z0-9_.])([0-9]{10,})(?![A-Za-z0-9_.uUlLfF])', bigdec, s)

def emit_header(topic, folder, struct_defs, extern_decls, protos, extra_parts=None, header_name=None, credit=True, comment=None, footer_parts=None):
    lines = []
    lines.append('/* GT PSP EBOOT (EU UCES01245 v2.00) - shared generator folder %s. */' % topic)
    if comment:
        lines.append('/* %s */' % comment)
    if credit:
        lines.append('/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */')
    hname = header_name or topic
    lines.append('#ifndef GT_GEN_%s_H' % re.sub(r'[^A-Za-z0-9]', '_', hname).upper())
    lines.append('#define GT_GEN_%s_H' % re.sub(r'[^A-Za-z0-9]', '_', hname).upper())
    lines.append('#include "../include/gt_types.h"')
    lines.append('#include "../include/gt_fpu.h"')
    lines.append('#pragma GCC diagnostic ignored "-Wuninitialized"')
    lines.append('#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"')
    lines.append('#pragma GCC diagnostic ignored "-Wtype-limits"')
    lines.append('#pragma GCC diagnostic ignored "-Wunused-but-set-variable"')
    lines.append('#pragma GCC diagnostic ignored "-Wunused-variable"')
    lines.append('#pragma GCC diagnostic ignored "-Waddress-of-packed-member"')
    lines.append('#pragma GCC diagnostic ignored "-Wcast-align"')
    lines.append('#pragma GCC diagnostic ignored "-Wsign-compare"')
    lines.append('#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"')
    lines.append('#pragma GCC diagnostic ignored "-Wreturn-type"')
    lines.append('#pragma GCC diagnostic ignored "-Wstrict-aliasing"')
    lines.append('#pragma GCC diagnostic ignored "-Wmisleading-indentation"')
    lines.append('#pragma GCC diagnostic ignored "-Warray-bounds"')
    lines.append('#pragma GCC diagnostic ignored "-Wstringop-overflow"')
    lines.append('#pragma GCC diagnostic ignored "-Woverflow"')
    lines.append('#pragma GCC diagnostic ignored "-Wdangling-pointer"')
    lines.append('#pragma GCC diagnostic ignored "-Wtautological-compare"')
    lines.append('#pragma GCC diagnostic ignored "-Wcompare-distinct-pointer-types"')
    lines.append('#pragma GCC diagnostic ignored "-Wpointer-sign"')
    lines.append('#pragma GCC diagnostic ignored "-Wint-conversion"')
    lines.append('#pragma GCC diagnostic ignored "-Wincompatible-pointer-types"')
    lines.append('#pragma GCC diagnostic ignored "-Wcast-function-type"')
    lines.append('')
    lines.append('typedef void (*GenCode)(void);')
    lines.append('')
    lines.append('#define GenSqrtF gt_fpu_sqrt')
    lines.append('#define GenAbsF gt_fpu_abs')
    lines.append('#define GenNegF gt_fpu_neg')
    lines.append('#define GenAddF gt_fpu_add')
    lines.append('#define GenSubF gt_fpu_sub')
    lines.append('#define GenMulF gt_fpu_mul')
    lines.append('#define GenDivF gt_fpu_div')
    lines.append('#define GenBitsF32 gt_fpu_from_bits')
    lines.append('static __inline__ __attribute__((unused)) u32 GenClz(u32 x)')
    lines.append('{')
    lines.append('    u32 n = 0;')
    lines.append('    if (x == 0) return 32u;')
    lines.append('    while ((x & 0x80000000u) == 0) { x <<= 1; ++n; }')
    lines.append('    return n;')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) u64 GenLoadLE(const void *p, u32 off, u32 n)')
    lines.append('{')
    lines.append('    const u8 *b = (const u8 *)p; u64 v = 0; u32 i;')
    lines.append('    for (i = 0; i < n; ++i) v |= (u64)b[off + i] << (i * 8);')
    lines.append('    return v;')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) void GenStoreLE(void *p, u32 off, u32 n, u64 v)')
    lines.append('{')
    lines.append('    u8 *b = (u8 *)p; u32 i;')
    lines.append('    for (i = 0; i < n; ++i) b[off + i] = (u8)(v >> (i * 8));')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) void GenCacheOp(u32 op, void *addr)')
    lines.append('{')
    lines.append('    (void)op; (void)addr;')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) void GenSync(u32 mode)')
    lines.append('{')
    lines.append('    (void)mode; __sync_synchronize();')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) s32 GenSrem(s32 a, s32 b)')
    lines.append('{')
    lines.append('    if (b == 0) return a;')
    lines.append('    if (b == -1) return 0;')
    lines.append('    return a % b;')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) void GenTrap(void)')
    lines.append('{')
    lines.append('#if defined(__mips__)')
    lines.append('    __asm__ volatile("break 0, 7");')
    lines.append('#else')
    lines.append('    __builtin_trap();')
    lines.append('#endif')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) void *GenPmfLookupPtr(const void *vt, const void *offp)')
    lines.append('{')
    lines.append('    union { const void *p; u32 off; } u;')
    lines.append('    void *fn;')
    lines.append('    u.p = offp;')
    lines.append('    __builtin_memcpy(&fn, ((const u8 *)vt) + u.off, sizeof(fn));')
    lines.append('    return fn;')
    lines.append('}')
    lines.append('static __inline__ __attribute__((unused)) void *GenPmfFromU32(u32 v)')
    lines.append('{')
    lines.append('    union { u32 u; void *p; } u;')
    lines.append('    u.p = 0;')
    lines.append('    u.u = v;')
    lines.append('    return u.p;')
    lines.append('}')
    lines.append('')
    fwd = []
    seen_fwd = set()
    for sname, placed, end, has_ptr in struct_defs:
        if sname not in seen_fwd:
            seen_fwd.add(sname); fwd.append(sname)
    if extra_parts:
        for part in extra_parts:
            if not part:
                continue
            for m in re.finditer(r'^struct\s+(?:__attribute__\(\([^)]*\)\)\s*)?(\w+)\s*\{', part, flags=re.M):
                nm = m.group(1)
                if nm not in seen_fwd:
                    seen_fwd.add(nm); fwd.append(nm)
    for nm in fwd:
        lines.append('typedef struct %s %s;' % (nm, nm))
    if fwd:
        lines.append('')
    if extra_parts:
        for part in extra_parts:
            if part:
                lines.append(part)
                lines.append('')
    seen = set()
    for sname, placed, end, has_ptr in struct_defs:
        if sname in seen: continue
        seen.add(sname)
        placed = [(off, ft) for off, ft in placed if off >= 0]
        if not placed:
            lines.append('struct __attribute__((may_alias)) %s {' % sname)
            lines.append('    u8 unused_0[1];')
            lines.append('};')
            lines.append('')
            continue
        groups = field_group_types(placed)
        packed = False
        for off, fts in groups.items():
            for ft in fts:
                al = 4 if '*' in ft else type_size_str(ft)
                if off % al != 0:
                    packed = True
        # Group overlapping fields (different offsets, e.g. a u32 word and byte
        # views of it) into anonymous unions with packed overlay structs.  GCC and
        # psp-gcc promote the field names so `object->f_8` / `object->f_9` work.
        ordered = sorted(groups.items())
        clusters = []
        i = 0
        while i < len(ordered):
            base = ordered[i][0]
            end_c = base + max((4 if '*' in ft else type_size_str(ft))
                               for ft in ordered[i][1])
            grp = [ordered[i]]
            j = i + 1
            while j < len(ordered) and ordered[j][0] < end_c:
                grp.append(ordered[j])
                end_c = max(end_c, ordered[j][0] + max(
                    (4 if '*' in ft else type_size_str(ft)) for ft in ordered[j][1]))
                j += 1
            clusters.append((base, end_c, grp))
            i = j
        for base, end_c, grp in clusters:
            if len(grp) > 1:
                for off, fts in grp:
                    for ft in fts:
                        al = 4 if '*' in ft else type_size_str(ft)
                        if al and base % al != 0:
                            packed = True
        lines.append('struct __attribute__((may_alias))%s %s {' % (' __attribute__((packed))' if packed else '', sname))
        cur = 0
        for base, end_c, grp in clusters:
            if base > cur:
                lines.append('    u8 unused_%x[%d];' % (cur, base - cur))
                cur = base
            if len(grp) == 1:
                off, fts = grp[0]
                fts = sorted(fts)
                if len(fts) == 1:
                    lines.append('    %s %s;' % (fts[0], field_member_name(off, fts[0], fts)))
                    sz = 4 if '*' in fts[0] else type_size_str(fts[0])
                else:
                    lines.append('    union __attribute__((packed)) {')
                    for ft in fts:
                        lines.append('        %s %s;' % (ft, field_member_name(off, ft, fts)))
                    lines.append('    };')
                    sz = max((4 if '*' in ft else type_size_str(ft)) for ft in fts)
                cur = off + sz
            else:
                lines.append('    union __attribute__((packed)) {')
                for off, fts in grp:
                    fts = sorted(fts)
                    fms = [field_member_name(off, ft, fts) for ft in fts]
                    if off == base:
                        if len(fts) == 1:
                            lines.append('        %s %s;' % (fts[0], fms[0]))
                        else:
                            lines.append('        union {')
                            for ft, fm in zip(fts, fms):
                                lines.append('            %s %s;' % (ft, fm))
                            lines.append('        };')
                    else:
                        padname = 'pad_alias_%x_%s' % (off, fms[0])
                        lines.append('        struct { u8 %s[%d];%s } __attribute__((packed));' % (
                            padname, off - base,
                            (' union { ' + ' '.join('%s %s;' % (ft, fm) for ft, fm in zip(fts, fms)) + ' };')
                            if len(fts) > 1 else
                            (' %s %s;' % (fts[0], fms[0]))))
                lines.append('    };')
                cur = max(cur, end_c)
        if end > cur:
            lines.append('    u8 pad_%x[%d];' % (cur, end - cur))
        lines.append('};')
        lines.append('')
        guard = has_ptr
        if guard: lines.append('#if __SIZEOF_POINTER__ == 4')
        for off, fts in sorted(groups.items()):
            lines.append('_Static_assert(offsetof(%s, %s) == 0x%x, "%s.%s");' % (
                sname, field_member_name(off, sorted(fts)[0], fts), off, sname,
                field_member_name(off, sorted(fts)[0], fts)))
        if guard: lines.append('#endif')
        lines.append('')
    for ex in sorted(set(extern_decls)):
        lines.append(ex)
    lines.append('')
    for pr in sorted(set(protos)):
        lines.append(pr)
    lines.append('')
    if footer_parts:
        for fp in sorted(set(footer_parts)):
            lines.append(fp)
            lines.append('')
    lines.append('#endif')
    txt = '\n'.join(lines) + '\n'
    txt = re.sub(r'\bcode\s*\*\s*', 'GenCode ', txt)
    open(os.path.join(folder, '%s.h' % hname), 'w').write(txt)

CALLEE_BY_ADDR = {}
ADDR_NAME_MAP = None

def direct_callee_symbol(target_addr, ret, params):
    global ADDR_NAME_MAP
    addr = '%08x' % target_addr
    if ADDR_NAME_MAP is None:
        ADDR_NAME_MAP = {}
        try:
            d = json.load(open(os.path.join(inp.DECOMP, 'names.json')))
            for k, v in d.items():
                if isinstance(v, dict):
                    nm = v.get('name')
                    ak = str(k)
                    if ak.startswith('0x'):
                        ADDR_NAME_MAP[ak[2:].lower()] = nm
        except Exception:
            pass
    bysig = CALLEE_BY_ADDR.setdefault(target_addr, {})
    sig = (ret, tuple(params))
    if sig in bysig:
        return bysig[sig]
    if not bysig:
        nm = ADDR_NAME_MAP.get(addr) if ADDR_NAME_MAP else None
        if not nm or not re.match(r'^[A-Za-z_][A-Za-z0-9_]*$', nm):
            nm = 'FUN_' + addr
        if not re.search(r'_[0-9a-fA-F]{8}$', nm):
            nm = nm + '_' + addr
        bysig[sig] = nm
        return nm
    base = None
    for nm in list(bysig.values()):
        m = re.match(r'^(.*)_([0-9a-fA-F]{8})$', nm)
        if m:
            base = m.group(1)
        else:
            base = nm
        break
    if not base:
        base = 'call'
    tag = hashlib.md5(('%s|%s' % (ret, ','.join(params))).encode()).hexdigest()[:4]
    cand = '%s_%s_%s' % (base, tag, addr)
    bysig[sig] = cand
    return cand

def init_globals(fns, imports, retmask=None, inputs=None):
    """Initialize module-level lookup tables used by FuncGen."""
    global FNS_BY_ADDR, IMPORT_NAMES, CALLEE_REG, RETMASK, CALL_FIX_MAP, INPUTS, U64_TAIL_CACHE, HIDDEN_U64_CACHE, CALLEE_BY_ADDR
    FNS_BY_ADDR = fns
    IMPORT_NAMES = set(x['name'] for x in imports)
    CALLEE_REG = {}
    CALLEE_BY_ADDR = {}
    RETMASK = retmask or {}
    CALL_FIX_MAP = {}
    INPUTS = inputs
    U64_TAIL_CACHE = {}
    HIDDEN_U64_CACHE = {}

def main():
    global FNS_BY_ADDR, IMPORT_NAMES, CALLEE_REG
    topic = sys.argv[1] if len(sys.argv) > 1 else 'std'
    limit = int(sys.argv[2]) if len(sys.argv) > 2 else 100000
    lo = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0
    hi = int(sys.argv[4], 16) if len(sys.argv) > 4 else 0xffffffff
    rows = json.load(open(ROOT + '/work/r4u/inventory_missing.json'))
    fns = {}
    for l in open(os.path.join(inp.DECOMP, 'functions.jsonl')):
        r = json.loads(l); fns[r['addr']] = r
    FNS_BY_ADDR = fns
    import json as _json
    imports = _json.load(open(ROOT + '/tools/trace/imports.json'))
    IMPORT_NAMES = set(x['name'] for x in imports)
    CALLEE_REG = {}
    SKIP_ADDRS = set()
    manifest_path = ROOT + '/work/r4u/skip_manifest.json'
    if os.path.exists(manifest_path):
        manifest = _json.load(open(manifest_path))
        for group in ('hand_maintained', 'failing_moved'):
            for entry in manifest.get(group, []):
                SKIP_ADDRS.add(int(entry['addr'], 16))
    cand = []
    for r in rows:
        a = int(r['addr'], 16)
        if not (lo <= a <= hi): continue
        if a in SKIP_ADDRS: continue
        cand.append((r, fns[r['addr']]))
    print('candidates', len(cand))
    outdir = ROOT + '/rewrite/gen_' + topic
    os.makedirs(outdir, exist_ok=True)
    # remove stale generated c files for this topic if range-limited? no, leave
    reasons = collections.Counter()
    done = []
    struct_defs = []
    protos = []
    extern_decls = []
    extra_parts = []
    for r, fm in cand:
        g = FuncGen(r, fm, topic)
        try:
            g.parse()
            reason = g.collect_unsupported()
            if reason:
                reasons[reason] += 1; continue
            g.setup_names()
            g.transform_globals2()
            g.transform_vtables()
            g.check_no_indirect()
            g.simplify_null_casts()
            reason = g.analyze_all()
            if reason:
                reasons[reason] += 1; continue
            g.build_views()
            g.build_nested_views()
            reason = g.check_unresolved_derefs()
            if reason:
                reasons[reason] += 1; continue
            g.fixup_pointer_arith()
            g.fixup_pointer_types()
            g.split_mixed_locals()
            g.split_mixed_view_locals()
            g.decls = g.collect_decls()
            g.fixup_bad_pointer_casts()
            g.promote_frame_fields()
            g.promote_locals()
            g.promote_data_decls()
            g.promote_pointer_targets()
            g.unify_view_structs()
            g.transform_calls()
            g.adapt_return_types()
            g.validate_conversions()
            g.fixup_comparisons()
            g.normalize_pointer_casts()
            g.wrap_pointer_assignments()
            g.check_known_ids()
            g.improve_local_names()
            src = g.emit()
        except Exception as e:
            reasons['exc:' + type(e).__name__ + ':' + str(e)[:70]] += 1; continue
        open(os.path.join(outdir, g.name + '.c'), 'w').write(src)
        done.append(g)
        protos.append(g.proto)
        extern_decls.extend(g.externs)
        for sname, placed, end in g.new_structs:
            has_ptr = any('*' in ft or ft.startswith(('Vcall_', 'FnPtr_', 'GenVfn_', 'GenFp_', 'GenCode')) for off, ft in placed)
            struct_defs.append((sname, placed, end, has_ptr))
        extra_parts.extend(getattr(g, 'header_parts', []))
        if len(done) >= limit: break
    emit_header(topic, outdir, struct_defs, extern_decls, protos, extra_parts)
    print('done', len(done))
    print(reasons.most_common(35))

if __name__ == '__main__':
    main()
