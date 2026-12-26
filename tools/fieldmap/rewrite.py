"""Re-emit mechanical rewrite files with typed class field access.

Only class-rooted memory accesses are rewritten; anything unsupported keeps the
original mechanical file unchanged (still tagged mechanical).
"""
import json
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cparse
from cparse import norm_type, fmt_expr, fmt_stmt, unwrap_paren, const_value
from headers import HeaderDB, SCALAR_SIZE, SIGNED_SCALARS, UNSIGNED_SCALARS, FLOAT_SCALARS
from analysis import engine_arg0, function_class, load_functions, load_amt_map, BUILTIN_ENGINE


class Unsupported(Exception):
    pass


def id_(name):
    return {'k': 'id', 'name': name}


def num(v):
    return {'k': 'num', 'v': str(v)}


def bin_(op, l, r):
    return {'k': 'bin', 'op': op, 'l': l, 'r': r}


def un_(op, e):
    return {'k': 'unary', 'op': op, 'e': e}


def cast_(t, e):
    return {'k': 'cast', 'type': t, 'e': e}


def member(base, field, arrow):
    return {'k': 'member', 'base': base, 'field': field, 'arrow': arrow}


def index(base, idx):
    return {'k': 'index', 'base': base, 'idx': idx}


def call(fn, args):
    return {'k': 'call', 'fn': fn, 'args': args}


class Loc:
    def __init__(self, ast, field=None, elem_ctype=None, is_array=False, elem_size=None,
                 ptr_target=None, field_kind='scalar'):
        self.ast = ast
        self.field = field
        self.elem_ctype = elem_ctype
        self.is_array = is_array
        self.elem_size = elem_size
        self.ptr_target = ptr_target
        self.field_kind = field_kind


class Sem:
    def __init__(self, kind, **kw):
        self.kind = kind
        for k, v in kw.items():
            setattr(self, k, v)
        if not hasattr(self, 'expr'):
            self.expr = None
        if not hasattr(self, 'linear'):
            self.linear = None
        if not hasattr(self, 'typ'):
            self.typ = None
        if not hasattr(self, 'arrow'):
            self.arrow = True
        if not hasattr(self, 'off'):
            self.off = 0
        if not hasattr(self, 'idx'):
            self.idx = []
        if not hasattr(self, 'cscale'):
            self.cscale = None
        if not hasattr(self, 'ctype'):
            self.ctype = None

    def clone(self, **kw):
        s = Sem(self.kind, expr=self.expr, linear=self.linear, typ=self.typ,
                arrow=self.arrow, off=self.off, idx=list(self.idx), cscale=self.cscale,
                ctype=self.ctype)
        for k, v in kw.items():
            setattr(s, k, v)
        return s


def scalar(expr, linear=None, ctype=None):
    return Sem('scalar', expr=expr, linear=linear, ctype=ctype)


def ptr_sem(typ, expr, arrow=True, off=0, idx=None, cscale=None):
    return Sem('ptr', typ=typ, expr=expr, arrow=arrow, off=off, idx=idx or [], cscale=cscale)


class Linear:
    def __init__(self, const=0, terms=None):
        self.const = const
        self.terms = terms or []   # list of (ast, stride)

    def clone(self):
        return Linear(self.const, list(self.terms))


def linear_mul(l, c):
    return Linear(l.const * c, [(a, s * c) for a, s in l.terms])


def linear_add(a, b, sign=1):
    terms = list(a.terms) + [(e, sign * s) for e, s in b.terms]
    return Linear(a.const + sign * b.const, terms)


def linear_from_sem(sem):
    if sem.kind == 'scalar' and sem.linear is not None:
        return sem.linear
    if sem.kind == 'scalar':
        # unknown scalar expr can act as a byte offset term when added to a pointer
        return Linear(0, [(sem.expr, 1)])
    if sem.kind == 'ptr':
        return Linear(sem.off, list(sem.idx))
    return None


def type_size(t):
    t = norm_type(t)
    while t.startswith('const'):
        t = t[5:]
    if t in SCALAR_SIZE:
        return SCALAR_SIZE[t]
    return None


def ctype_fmt(t):
    t = norm_type(t)
    if t.endswith('*'):
        return t[:-1].rstrip() + ' *'
    return t


def param_fmt(t, name):
    t = norm_type(t)
    if t.endswith('*'):
        return "%s *%s" % (t[:-1].rstrip(), name)
    return "%s %s" % (t, name)


class FuncRewriter:
    def __init__(self, db, fname, cls, old_ret, old_params, stmts, env_names):
        self.db = db
        self.fname = fname
        self.cls = cls
        self.old_ret = old_ret
        self.old_params = old_params
        self.stmts = stmts
        self.env = {}
        self.param_names = env_names
        self.new_ret = old_ret
        self.unused = set()

    def st_of(self, sname):
        st = self.db.get(sname)
        if st is None:
            raise Unsupported('unknown struct ' + str(sname))
        return st

    def normalize_ptr(self, sem):
        """Consume struct-sized index terms into index expressions."""
        s = sem.clone(idx=list(sem.idx))
        st = self.st_of(s.typ)
        sz = st.size
        j = 0
        while j < len(s.idx):
            idx_ast, stride = s.idx[j]
            if stride == sz:
                s.expr = index(s.expr, idx_ast)
                s.arrow = False
                s.idx.pop(j)
            elif stride == -sz:
                s.expr = index(s.expr, un_('-', idx_ast))
                s.arrow = False
                s.idx.pop(j)
            else:
                j += 1
        return s

    def field_member(self, sem, f):
        return member(sem.expr, f.name, arrow=sem.arrow)

    def resolve_loc(self, sem, width_hint=None):
        """Resolve a location at sem.off inside sem.typ; returns Loc."""
        if sem.kind != 'ptr':
            raise Unsupported('resolve_loc non-ptr')
        s = self.normalize_ptr(sem)
        st = self.st_of(s.typ)
        off = s.off
        # If indexed into a struct lvalue, s.arrow is False and we still resolve fields.
        # find field covering off
        f = st.field_at(off)
        sub = None
        if f is None:
            for cand in st.fields:
                if cand.off < off < cand.end:
                    f = cand
                    sub = (off - cand.off, cand)
                    break
        if f is None:
            raise Unsupported('offset 0x%x not in %s' % (off, s.typ))
        if sub is not None:
            rel, f0 = sub
            if f0.kind == 'array' and f0.elem_size and rel % f0.elem_size == 0:
                idxv = rel // f0.elem_size
                base = index(self.field_member(s, f0), num(idxv))
                if rel % f0.elem_size:
                    raise Unsupported('unaligned array offset')
                elem_ctype = f0.base_ctype
                if elem_ctype in self.db.structs:
                    # nested struct element: recurse into it if requested offset is within element
                    raise Unsupported('nested array struct element access')
                return Loc(base, field=f0, elem_ctype=elem_ctype, is_array=True,
                           elem_size=f0.elem_size, field_kind='array')
            if f0.kind == 'struct' and f0.ptr_target:
                sub_sem = ptr_sem(f0.ptr_target, self.field_member(s, f0), arrow=False, off=rel)
                return self.resolve_loc(sub_sem, width_hint)
            raise Unsupported('offset inside field %s' % f0.name)
        base = self.field_member(s, f)
        # consume remaining idx terms against an array field
        if s.idx:
            if f.kind != 'array':
                raise Unsupported('index terms on non-array field %s' % f.name)
            for idx_ast, stride in s.idx:
                es = f.elem_size if f.elem_size else (SCALAR_SIZE.get(f.base_ctype) or 1)
                if stride == es or (es == 1 and stride == 1):
                    base = index(base, idx_ast)
                    f = f  # keep field, element ctype below
                else:
                    raise Unsupported('array stride mismatch %s stride %s' % (f.name, stride))
            elem_ctype = f.base_ctype
            if elem_ctype in self.db.structs:
                raise Unsupported('array struct element read')
            return Loc(base, field=f, elem_ctype=elem_ctype, is_array=True,
                       elem_size=f.elem_size, field_kind='array')
        if f.kind == 'ptr':
            if f.ptr_target:
                return Loc(base, field=f, ptr_target=f.ptr_target, field_kind='ptr')
            return Loc(base, field=f, field_kind='ptr_none')
        if f.kind == 'array':
            # reading width matching element size: treat as element 0
            if width_hint:
                w = type_size(width_hint)
                if w == f.elem_size and f.base_ctype in SCALAR_SIZE:
                    base0 = index(base, num(0))
                    return Loc(base0, field=f, elem_ctype=f.base_ctype, is_array=True,
                               elem_size=f.elem_size, field_kind='array')
            return Loc(base, field=f, is_array=True, elem_size=f.elem_size,
                       elem_ctype=f.base_ctype, field_kind='array')
        if f.kind == 'struct':
            return Loc(base, field=f, elem_ctype=f.base_ctype, field_kind='struct',
                       ptr_target=f.ptr_target)
        return Loc(base, field=f, elem_ctype=f.ctype, field_kind='scalar')

    def read_ptr(self, sem, width_hint=None):
        """Dereference/read location at sem; return Sem result."""
        if sem.kind != 'ptr':
            raise Unsupported('read non-ptr')
        # Special: read 8 bytes spanning two adjacent u32 scalar fields.
        s = self.normalize_ptr(sem)
        st = self.st_of(s.typ)
        w = type_size(width_hint) if width_hint else None
        if w == 8 and not s.idx:
            f1 = st.field_at(s.off)
            f2 = st.field_at(s.off + 4)
            if f1 and f2 and f1.kind == 'scalar' and f2.kind == 'scalar' and f1.size == 4 and f2.size == 4:
                low_e = self.field_member(s, f1)
                high_e = self.field_member(s, f2)
                low = cast_('u64', low_e)
                high = cast_('u64', high_e)
                comb = bin_('|', low, bin_('<<', high, num(32)))
                return scalar(comb, None, 'u64')
        loc = self.resolve_loc(sem, width_hint)
        f = loc.field
        if loc.field_kind == 'ptr':
            return ptr_sem(loc.ptr_target, loc.ast, arrow=True, off=0)
        if loc.field_kind == 'ptr_none':
            if w is not None and not norm_type(width_hint).endswith('*') and norm_type(width_hint) != 'void':
                raise Unsupported('integer read of untyped pointer field %s' % (f.name if f else '?'))
            return scalar(loc.ast, None, f.ctype if f else 'void *')
        if loc.field_kind == 'array':
            if w is not None and loc.elem_size is not None and w == loc.elem_size and loc.elem_ctype in SCALAR_SIZE:
                return scalar(loc.ast, None, loc.elem_ctype)
            if loc.is_array and loc.ast.get('k') != 'index':
                # array used in value context would decay; reading through cast expects scalar
                raise Unsupported('array read width mismatch')
            return scalar(loc.ast, None, loc.elem_ctype)
        if loc.field_kind == 'struct':
            raise Unsupported('struct value read')
        # scalar
        if w is not None and f and w != f.size:
            raise Unsupported('scalar width mismatch %s %d vs %d' % (f.name, w, f.size))
        return scalar(loc.ast, None, f.ctype if f else None)

    def address_of(self, sem):
        """Return (ast, ctype_str) for pointer value/address denoted by sem."""
        s = self.normalize_ptr(sem)
        if s.arrow is True and s.off == 0 and not s.idx:
            return s.expr, s.typ + ' *'
        loc = self.resolve_loc(sem)
        f = loc.field
        if loc.field_kind == 'array' and loc.ast.get('k') == 'member':
            elem = loc.elem_ctype
            if elem in SCALAR_SIZE or elem in self.db.structs:
                return loc.ast, elem + ' *'
            return loc.ast, 'void *'
        if loc.field_kind == 'struct' and loc.ast.get('k') == 'member':
            return un_('&', loc.ast), (f.base_ctype if f else loc.elem_ctype) + ' *'
        ctype = None
        if loc.field_kind == 'ptr':
            ctype = f.ctype if f else 'void *'
        elif loc.field_kind == 'ptr_none':
            ctype = f.ctype if f else 'void *'
        elif loc.elem_ctype:
            ctype = loc.elem_ctype
        elif f:
            ctype = f.ctype
        ast = un_('&', loc.ast)
        if loc.field_kind == 'ptr':
            return ast, (ctype or 'void *') + '*'
        return ast, (ctype or 'void') + ' *'

    # ---------- expression evaluation ----------
    def eval(self, e, env):
        k = e['k']
        if k == 'id':
            if e['name'] in env:
                return env[e['name']].clone()
            # unknown identifier (parameter or call symbol not class): scalar identity
            return scalar(id_(e['name']), Linear(0, [(id_(e['name']), 1)]))
        if k == 'num':
            v = const_value(e)
            return scalar(e, Linear(v if v is not None else 0, []), 'u32')
        if k in ('chr', 'str'):
            return scalar(e, None)
        if k == 'paren':
            return self.eval(e['e'], env)
        if k == 'cast':
            return self.eval_cast(e, env)
        if k == 'unary':
            op = e['op']
            if op == '*':
                return self.eval_deref(e, env)
            if op == '&':
                inner = self.eval(e['e'], env)
                if inner.kind == 'ptr':
                    # address of a struct lvalue
                    ast = un_('&', inner.expr) if inner.off == 0 else None
                    if ast is None:
                        raise Unsupported('address unary')
                    return scalar(ast, None)
                raise Unsupported('address of scalar')
            if op in ('+', '-', '~', '!'):
                inner = self.eval(e['e'], env)
                if inner.kind == 'ptr':
                    raise Unsupported('unary ptr arithmetic')
                lin = None
                if inner.linear is not None and op in ('+', '-'):
                    lin = inner.linear.clone()
                    if op == '-':
                        lin.const = -lin.const
                        lin.terms = [(a, -s) for a, s in lin.terms]
                return scalar(un_(op, inner.expr), lin)
            if op in ('++', '--', 'post'):
                raise Unsupported('incdec')
            raise Unsupported('unary ' + op)
        if k == 'post':
            raise Unsupported('post inc')
        if k == 'bin':
            return self.eval_bin(e, env)
        if k == 'cond':
            raise Unsupported('ternary')
        if k == 'call':
            return self.eval_call_value(e, env)
        if k == 'member':
            # not present in mechanical, but support parse roundtrip if any
            raise Unsupported('member expr')
        if k == 'index':
            return self.eval_index(e, env)
        if k == 'comma':
            raise Unsupported('comma')
        if k == 'assign':
            raise Unsupported('assign expr')
        raise Unsupported('expr kind ' + k)

    def eval_cast(self, e, env):
        target = norm_type(e['type'])
        child = self.eval(e['e'], env)
        if target in ('uintptr_t', 'intptr_t'):
            if child.kind == 'ptr':
                return child
            if child.kind == 'scalar':
                # preserve casting for scalar values; linear unchanged if width small
                return scalar(cast_(target, child.expr), child.linear)
            raise Unsupported('cast uintptr of ' + child.kind)
        if target.endswith('*'):
            if child.kind == 'ptr':
                # raw pointer cast; keep semantic pointer but pending offset byte semantics
                return child
            raise Unsupported('cast pointer of ' + child.kind)
        if target in SCALAR_SIZE or target in ('int', 'char', 'short', 'long'):
            if child.kind == 'ptr':
                # pointer-to-integer cast in value expression: preserve as scalar pointer value
                ast, ct = self.address_of(child)
                return scalar(cast_(target, ast), None, target)
            if child.kind == 'scalar':
                lin = child.linear if (target in ('u32', 's32', 'int', 'u8', 's8', 'u16', 's16')) else None
                return scalar(cast_(target, child.expr), lin, target)
            raise Unsupported('cast scalar of ' + child.kind)
        if target == 'void':
            return child
        raise Unsupported('cast type ' + target)

    def eval_deref(self, e, env):
        child = e['e']
        # raw deref shape *(T *)(uintptr_t)(addr)
        if child.get('k') == 'cast' and norm_type(child['type']).endswith('*'):
            pointee = norm_type(child['type'])[:-1].strip()
            inner = child['e']
            if inner.get('k') == 'cast' and norm_type(inner['type']) in ('uintptr_t', 'intptr_t'):
                inner = inner['e']
            else:
                # allow cast T* of addr directly
                pass
            sem = self.eval(inner, env)
            if sem.kind == 'ptr':
                return self.read_ptr(sem, pointee)
            if sem.kind == 'scalar':
                raise Unsupported('raw deref scalar base')
            raise Unsupported('raw deref base kind ' + sem.kind)
        sem = self.eval(child, env)
        if sem.kind == 'ptr':
            return self.read_ptr(sem)
        raise Unsupported('deref of ' + sem.kind)

    def eval_bin(self, e, env):
        op = e['op']
        a = self.eval(e['l'], env)
        b = self.eval(e['r'], env)
        if op in ('+', '-'):
            sign = 1 if op == '+' else -1
            if a.kind == 'ptr' or b.kind == 'ptr':
                if a.kind == 'ptr' and b.kind == 'ptr':
                    raise Unsupported('ptr+ptr')
                if a.kind == 'ptr':
                    base, other, side = a.clone(), b, 'right'
                else:
                    base, other, side = b.clone(), a, 'left'
                lin = linear_from_sem(other)
                if lin is None:
                    raise Unsupported('ptr+nonlinear')
                # cscale: raw parameter pointer arithmetic uses old pointee size
                if base.cscale:
                    const_delta = lin.const * base.cscale
                    terms = [(ast, stride * base.cscale) for ast, stride in lin.terms]
                else:
                    const_delta = lin.const
                    terms = lin.terms
                if op == '-':
                    if side == 'right':
                        const_delta = -const_delta
                        terms = [(ast, -stride) for ast, stride in terms]
                    else:
                        raise Unsupported('nonptr - ptr')
                base.off += const_delta
                base.idx.extend(terms)
                return base
            # both scalar
            lin = None
            if a.linear is not None and b.linear is not None:
                if op == '+':
                    lin = linear_add(a.linear, b.linear, 1)
                else:
                    lin = linear_add(a.linear, b.linear, -1)
            return scalar(bin_(op, a.expr, b.expr), lin)
        if op == '*':
            lin = None
            if a.kind == 'ptr' or b.kind == 'ptr':
                raise Unsupported('ptr multiply')
            if a.linear is not None and b.linear is not None:
                if not a.linear.terms and len(b.linear.terms) <= 1:
                    lin = linear_mul(b.linear, a.linear.const)
                elif not b.linear.terms and len(a.linear.terms) <= 1:
                    lin = linear_mul(a.linear, b.linear.const)
                elif not a.linear.terms and not b.linear.terms:
                    lin = Linear(a.linear.const * b.linear.const, [])
            return scalar(bin_(op, a.expr, b.expr), lin)
        if op in ('/','%','<<','>>','&','|','^','==','!=','<','>','<=','>=','&&','||'):
            if a.kind == 'ptr' or b.kind == 'ptr':
                # pointer comparisons with zero: emit pointer expression
                ax = self.to_value_ast(a)
                bx = self.to_value_ast(b)
            else:
                ax, bx = a.expr, b.expr
            return scalar(bin_(op, ax, bx), None)
        raise Unsupported('bin op ' + op)

    def eval_index(self, e, env):
        base = self.eval(e['base'], env)
        idx = self.eval(e['idx'], env)
        lin = linear_from_sem(idx)
        if base.kind != 'ptr':
            raise Unsupported('index non-ptr')
        if lin is None:
            raise Unsupported('index non-linear')
        s = base.clone()
        scale = s.cscale if s.cscale else None
        if scale:
            const_delta = lin.const * scale
            terms = [(ast, stride * scale) for ast, stride in lin.terms]
            s.off += const_delta
            s.idx.extend(terms)
            return s
        # typed pointer indexing by struct size
        st = self.st_of(s.typ)
        if not lin.terms and lin.const == 0:
            return s
        if lin.const:
            if lin.const % st.size == 0:
                s.off += lin.const
            else:
                s.off += lin.const
        for ast, stride in lin.terms:
            if stride == st.size:
                s.expr = index(s.expr, ast)
                s.arrow = False
            else:
                s.idx.append((ast, stride))
        return s

    def eval_call_value(self, e, env):
        fn = e['fn']
        if fn.get('k') == 'id':
            fn_ast = fn
        else:
            fn_ast = self.to_value_ast(self.eval(fn, env))
        args = [self.transform_arg(a, env) for a in e['args']]
        return scalar(call(fn_ast, args), None)

    def transform_arg(self, arg, env):
        # preserve uintptr_t casts around class-rooted address expressions
        if arg.get('k') == 'cast' and norm_type(arg['type']) in ('uintptr_t', 'intptr_t'):
            inner_ast = self.transform_value_expr(arg['e'], env)
            return cast_(norm_type(arg['type']), inner_ast)
        return self.transform_value_expr(arg, env)

    def transform_value_expr(self, e, env):
        # evaluate; for scalar fall back to recursively rewriting through eval
        sem = self.eval(e, env)
        return self.to_value_ast(sem)

    def to_value_ast(self, sem):
        if sem.kind == 'ptr':
            ast, _ct = self.address_of(sem)
            return ast
        if sem.kind == 'scalar':
            return sem.expr
        raise Unsupported('to_value ' + sem.kind)

    # ---------- statements ----------
    def transform_stmt(self, st, env):
        k = st['k']
        if k == 'block':
            return {'k': 'block', 'stmts': [self.transform_stmt(x, env) for x in st['stmts']]}
        if k == 'empty':
            return st
        if k == 'return':
            if st['e'] is None:
                return {'k': 'return', 'e': None}
            sem = self.eval(st['e'], env)
            if sem.kind == 'ptr':
                ast, ct = self.address_of(sem)
                if not self.old_ret.endswith('*'):
                    self.new_ret = ct
                return {'k': 'return', 'e': ast}
            if sem.kind == 'scalar':
                return {'k': 'return', 'e': sem.expr}
            raise Unsupported('return ' + sem.kind)
        if k == 'if':
            c = self.eval(st['c'], env)
            if c.kind == 'ptr':
                ca, _ = self.address_of(c)
            else:
                ca = self.to_value_ast(c)
            a = self.transform_stmt(st['a'], env) if st['a'] else {'k': 'empty'}
            b = self.transform_stmt(st['b'], env) if st.get('b') else None
            return {'k': 'if', 'c': ca, 'a': a, 'b': b}
        if k == 'expr':
            e = st['e']
            if e.get('k') == 'assign':
                return {'k': 'expr', 'e': self.transform_assign(e, env)}
            if e.get('k') == 'call':
                return {'k': 'expr', 'e': self.transform_call(e, env)}
            sem = self.eval(e, env)
            ast = self.to_value_ast(sem)
            return {'k': 'expr', 'e': ast}
        if k == 'decl':
            raise Unsupported('local decl')
        raise Unsupported('stmt ' + k)

    def eval_lvalue(self, e, env):
        """Return (ast, Loc) for an assignable location."""
        k = e['k']
        if k == 'unary' and e['op'] == '*':
            child = e['e']
            if child.get('k') == 'cast' and norm_type(child['type']).endswith('*'):
                pointee = norm_type(child['type'])[:-1].strip()
                inner = child['e']
                if inner.get('k') == 'cast' and norm_type(inner['type']) in ('uintptr_t', 'intptr_t'):
                    inner = inner['e']
                sem = self.eval(inner, env)
                if sem.kind != 'ptr':
                    raise Unsupported('lvalue deref base')
                s = self.normalize_ptr(sem)
                loc = self.resolve_loc(s, pointee)
                return loc.ast, loc
            sem = self.eval(child, env)
            if sem.kind != 'ptr':
                raise Unsupported('lvalue deref base')
            loc = self.resolve_loc(sem)
            return loc.ast, loc
        if k == 'index':
            sem = self.eval(e, env)
            if sem.kind != 'ptr':
                raise Unsupported('lvalue index base')
            loc = self.resolve_loc(sem)
            return loc.ast, loc
        if k == 'id':
            raise Unsupported('lvalue id')
        raise Unsupported('lvalue kind ' + k)

    def transform_assign(self, e, env):
        op = e['op']
        lhs_ast, loc = self.eval_lvalue(e['l'], env)
        rval = self.eval(e['r'], env)
        rhs = self.to_value_ast(rval)
        f = loc.field
        if f and loc.field_kind == 'ptr' and rval.kind == 'scalar':
            # assign raw guest pointer value into a typed pointer field
            if f.ptr_target:
                rhs = cast_(f.ptr_target + ' *', cast_('uintptr_t', rhs))
            else:
                rhs = cast_('void *', cast_('uintptr_t', rhs))
        return {'k': 'assign', 'op': op, 'l': lhs_ast, 'r': rhs}

    def transform_call(self, e, env):
        fn = e['fn']
        if fn.get('k') == 'id':
            fn_ast = fn
        else:
            raise Unsupported('indirect call fn')
        args = [self.transform_arg(a, env) for a in e['args']]
        return call(fn_ast, args)


def choose_param_names(fname, params):
    names = []
    for i, (ctype, old) in enumerate(params):
        if i == 0:
            names.append(old)
            continue
        if 'set_replay_mode' in fname and i == 1:
            names.append('mode')
        elif 'set_organizer' in fname and i == 1:
            names.append('organizer')
        elif 'set_race_parameter' in fname and i == 1:
            names.append('index')
        elif fname.endswith('check_valid_driver') and i == 1:
            names.append('slot')
        elif fname.endswith('check_valid_driver') and i == 2:
            names.append('driver')
        elif fname.startswith('race_operator_get_account') and 'driver_parameter' in fname and i == 1:
            names.append('slot')
        elif fname.startswith('race_operator_get_account') and 'driver_parameter' in fname and i == 2:
            names.append('driver')
        elif 'get_account' in fname and i == 1:
            names.append('slot')
        elif fname.startswith('race_operator_set_account') and i == 1:
            names.append('slot')
        elif fname.startswith('race_operator_set_account') and i == 2:
            names.append('value')
        elif fname.startswith('race_operator_set_account') and i == 3:
            names.append('value_high')
        elif fname.startswith('race_operator_set_') or 'set_window_max' in fname or 'set_expand_memory' in fname or 'set_with_ghost' in fname:
            names.append('value')
        elif i == 1:
            names.append('index')
        else:
            names.append('value%d' % (i - 1))
    return names


def strip_prologue(text):
    lines = text.splitlines()
    # prologue ends at the line before function signature; find line containing '{' after signature
    # cparse.parse_function_source gives prologue lines already; caller handles.
    return lines


def rewrite_file(db, path):
    src = path.read_text(errors='ignore')
    m = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]+)', src)
    if not m:
        raise Unsupported('no addr')
    addr = int(m.group(1), 16)
    mapent = load_amt_map().get(addr)
    infos = load_functions()
    fmeta = infos.get(addr)
    cls = function_class(mapent, str(path))
    eng = engine_arg0(cls, db)
    prologue, ret, name, params, stmts = cparse.parse_function_source(src)
    if not params or not norm_type(params[0][0]).endswith('*'):
        raise Unsupported('param0 not pointer')
    if not eng:
        base = norm_type(params[0][0])[:-1].strip()
        while base.startswith('const'):
            base = base[5:]
        if db.get(base):
            eng = (base, params[0][1])
        else:
            raise Unsupported('not an engine class')
    base_type, param0_name = eng
    if any(s['k'] == 'decl' for s in stmts):
        raise Unsupported('locals')
    old_elem = norm_type(params[0][0])[:-1].strip()
    esize = type_size(old_elem)
    if esize is None:
        raise Unsupported('unknown old param size ' + old_elem)
    pnames = choose_param_names(name, params)
    new_pnames = list(pnames)
    new_pnames[0] = param0_name
    # env
    env = {}
    env[params[0][1]] = ptr_sem(base_type, id_(param0_name), arrow=True, off=0, cscale=esize)
    for i in range(1, len(params)):
        nm = params[i][1]
        ctype = norm_type(params[i][0])
        # EBOOT char params are used as zero-extended bytes (e.g. 0x57e34 masks with andi 0xff);
        # psp-gcc treats char args as already canonical, so mask explicitly for bit-exact fuzz inputs.
        if ctype == 'char':
            pid = id_(new_pnames[i])
            val = bin_('&', cast_('u32', pid), num('0xff'))
            env[nm] = scalar(val, None, 'u8')
        else:
            env[nm] = scalar(id_(new_pnames[i]), Linear(0, [(id_(new_pnames[i]), 1)]))
    rw = FuncRewriter(db, name, cls, ret, params, stmts, new_pnames)
    new_stmts = [rw.transform_stmt(s, env) for s in stmts]
    # signature
    new_params = []
    new_ctype0 = base_type + ' *' + param0_name
    new_params.append(new_ctype0)
    for i in range(1, len(params)):
        new_params.append(param_fmt(params[i][0], new_pnames[i]))
    sig = "%s %s(%s)" % (rw.new_ret, name, ', '.join(new_params))
    # select prologue lines
    lines = prologue
    # preserve leading comments; drop tag if code is clean enough
    body_text = '\n'.join(fmt_stmt(s, 1) for s in new_stmts)
    # include line: keep includes/pragmas/comments from original prologue, update tag later
    clean_prologue = []
    for ln in lines:
        if 'tier: mechanical' in ln:
            continue
        clean_prologue.append(ln)
    code_without_header = sig + '\n{\n' + body_text + '\n}\n'
    # check whether it can be untagged per rewrite/check.sh rules
    forbid_names = re.compile(r'\b(param_[0-9]+|arg[0-9]+|[a-zA-Z]*Var[0-9]+|local_[0-9a-fA-F]+|LAB_[0-9a-fA-F]+)\b')
    raw_deref = re.compile(r'\*\s*\(\s*(const\s+)?[A-Za-z0-9_]+\s*\*+\s*\)\s*\(\s*uintptr_t\s*\)')
    can_untag = not forbid_names.search(code_without_header) and not raw_deref.search(code_without_header) \
        and 'uintptr_t' not in code_without_header and 'intptr_t' not in code_without_header \
        and not re.search(r'\(\s*(unsigned\s+)?long(\s+long)?\s*\)|\(\s*(size_t|ptrdiff_t)\s*\)', code_without_header)
    # also helper load/store regex
    if can_untag and re.search(r'\b[A-Za-z0-9]+_(ld|st|load|store|rd|wr|read|write)_?(8|16|32|u8|u16|u32|s8|s16|s32|ptr)\s*\(', code_without_header):
        can_untag = False
    out_lines = []
    inserted_tag = False
    inserted_include = False
    for ln in clean_prologue:
        if ln.strip().startswith('#include') and inserted_tag is False and can_untag:
            # tag removed, just include
            pass
        out_lines.append(ln)
    # Ensure tag line placement after first comment if needed
    if not can_untag:
        # insert tag after first line
        if out_lines:
            out_lines.insert(1, '/* tier: mechanical */')
        else:
            out_lines = ['/* tier: mechanical */']
    # prologue may end with blank line / pragmas; code
    result = '\n'.join(out_lines).rstrip('\n') + '\n'
    result += code_without_header
    return result, {
        'name': name, 'addr': '0x%08x' % addr, 'class': cls,
        'return_type': rw.new_ret, 'params': [new_ctype0] + [param_fmt(params[i][0], new_pnames[i]) for i in range(1, len(params))],
        'untagged': can_untag, 'old_return': ret,
    }


def patch_header(header_text, transformed, db=None):
    """Return candidate header text using shared headers and updated prototypes."""
    if db is not None:
        needed = set()
        for info in transformed.values():
            sig = ' '.join([info.get('return_type', '')] + list(info.get('params', [])))
            for tok in re.findall(r'[A-Za-z_]\w*', sig):
                st = db.get(tok)
                if not st:
                    continue
                owner = db.field_owner.get(db.canonical_name(tok)) or db.field_owner.get(tok)
                if owner and '/include/types/' in str(owner):
                    needed.add(Path(owner).name)
        for fname in sorted(needed):
            inc = '#include "../include/types/%s"' % fname
            if inc not in header_text and fname not in header_text:
                m = re.search(r'^(#define\s+[A-Za-z0-9_]+\s*)$', header_text, re.M)
                if m:
                    header_text = header_text[:m.end()] + '\n' + inc + header_text[m.end():]
                else:
                    header_text = inc + '\n' + header_text
    # replace duplicated class definitions with includes of shared headers
    if 'types/organizer.h' not in header_text and 'types/mraceoperator.h' not in header_text:
        start = header_text.find('/* ------------------------------------------------------------------------------ */\n/* RaceParameter:')
        if start < 0:
            start = header_text.find('typedef struct RaceParameter')
        end = header_text.find('/* RaceParameter engine accessors')
        if start >= 0 and end > start:
            includes = (
                '/* Shared class types live in rewrite/include/types (owner: Race4). */\n'
                '#include "../include/types/calendar.h"\n'
                '#include "../include/types/mraceparameter.h"\n'
                '#include "../include/types/mraceoperator.h"\n'
                '#include "../include/types/organizer.h"\n\n'
            )
            header_text = header_text[:start] + includes + header_text[end:]
    # replace prototypes for transformed functions
    for name, info in transformed.items():
        decl = "%s %s(%s);" % (info['return_type'], name, ', '.join(info['params']))
        pat = re.compile(r'^[^\n;]*\b' + re.escape(name) + r'\s*\([^;]*\)\s*;', re.M)
        if pat.search(header_text):
            header_text = pat.sub(decl, header_text, count=1)
        else:
            # append before trailing #endif? simpler append at end before final externs? just append
            header_text = header_text.rstrip() + '\n' + decl + '\n'
    return header_text


def run_rewrite(folder='race', out_root=ROOT / 'work/fieldmap/out', source_dir=None):
    src_dir = Path(source_dir) if source_dir else ROOT / 'rewrite' / folder
    extra = []
    hdr_path = src_dir / (folder + '.h')
    if hdr_path.exists():
        extra.append(hdr_path)
    db = HeaderDB(extra_files=extra)
    out_root = Path(out_root)
    out_dir = out_root / folder
    out_dir.mkdir(parents=True, exist_ok=True)
    transformed = {}
    files = sorted(src_dir.glob('*.c'))
    counts = {'files': 0, 'transformed': 0, 'fallback': 0, 'untagged': 0}
    fallbacks = {}
    for f in files:
        text = f.read_text(errors='ignore')
        if 'tier: mechanical' not in text:
            continue
        counts['files'] += 1
        try:
            new_text, info = rewrite_file(db, f)
            (out_dir / f.name).write_text(new_text)
            transformed[f.stem] = info
            counts['transformed'] += 1
            if info['untagged']:
                counts['untagged'] += 1
        except Exception as e:
            (out_dir / f.name).write_text(text)
            fallbacks[f.name] = str(e)
            counts['fallback'] += 1
    # folder header candidate
    hdr = src_dir / (folder + '.h')
    hdr_candidate = None
    if hdr.exists():
        new_hdr = patch_header(hdr.read_text(errors='ignore'), transformed, db)
        hdr_candidate = out_dir / hdr.name
        hdr_candidate.write_text(new_hdr)
    # check staging: copy check.sh and include symlink at out_root
    check_src = ROOT / 'rewrite/check.sh'
    check_copy = out_root / 'check.sh'
    if check_src.exists():
        shutil.copy2(check_src, check_copy)
    inc_link = out_root / 'include'
    if not inc_link.exists():
        try:
            inc_link.symlink_to(ROOT / 'rewrite/include')
        except FileExistsError:
            pass
    report = {
        'folder': folder, 'counts': counts, 'fallbacks': fallbacks,
        'transformed': {k: {'untagged': v['untagged'], 'return_type': v['return_type']}
                        for k, v in sorted(transformed.items())},
        'out_dir': str(out_dir), 'header_candidate': str(hdr_candidate) if hdr_candidate else None,
    }
    (out_root / (folder + '.rewrite.json')).write_text(json.dumps(report, indent=2) + '\n')
    return report


if __name__ == '__main__':
    folder = sys.argv[1] if len(sys.argv) > 1 else 'race'
    report = run_rewrite(folder)
    print(json.dumps({'folder': folder, 'counts': report['counts'],
                      'fallback_reasons': sorted(set(report['fallbacks'].values()))}))
