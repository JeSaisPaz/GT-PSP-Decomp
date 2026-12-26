"""Shared generator: Ghidra decomp -> typed C, staging, class recovery."""
import glob
import hashlib
import json
import os
import re
import shutil

from . import fieldtypes
from . import inputs as inp
from . import special
from . import translate


RANGE_BOUNDS = {
    'r2': (0x0a1cc0, 0x1366bc),
    'c2r3': (0x184000, 0x1d17ac),
    'r4u': (0x240000, 0x260f10),
    'r6': (0x2cc7b8, 0x33cb48),
    'r7u': (0x389000, 0x3d687c),
    'r8u': (0x426000, 0x476688),
}

BAND_BOUNDS = {
    'b%02d' % i: (i * 0x40000, (i + 1) * 0x40000 - 1)
    for i in range(18)
}

MECH = 'tier: mechanical'


def addr_from_text(t, path=None):
    m = re.search(r'EBOOT\s+0x([0-9a-fA-F]{8})', t)
    if m:
        return int(m.group(1), 16)
    m = re.search(r'^\s*/\*\s*0x([0-9a-fA-F]{8})\b', t[:200])
    if m:
        return int(m.group(1), 16)
    if path:
        m = re.search(r'(?:^|_)([0-9a-fA-F]{8})(?:\.c|_)', os.path.basename(path))
        if m:
            return int(m.group(1), 16)
    return None


class Coverage:
    def __init__(self, inputs=None):
        self.inputs = inputs or inp.Inputs()
        self.by_addr = {}
        for p in glob.glob(os.path.join(inp.ROOT, 'rewrite', '*', '*.c')):
            if os.sep + 'include' + os.sep in p:
                continue
            try:
                with open(p, errors='ignore') as f:
                    head = f.read(3000)
            except Exception:
                continue
            a = addr_from_text(head, p)
            if a is None:
                continue
            self.by_addr.setdefault(a, []).append((p, MECH in head))

    def readable(self, addr):
        return [p for p, mech in self.by_addr.get(addr, []) if not mech]

    def mechanical(self, addr):
        return [p for p, mech in self.by_addr.get(addr, []) if mech]

    def status(self, addr):
        if self.readable(addr):
            return 'readable'
        if self.mechanical(addr):
            return 'mechanical'
        return 'unwritten'


def _strip_ghidra_names(src):
    return re.sub(r'\b(?:param_[0-9]+|arg[0-9]+|[a-z]*Var[0-9]+|local_[0-9a-f]+|LAB_[0-9a-f]+)\b', '', src)


class Result:
    def __init__(self, addr, status, name=None, src=None, proto=None, externs=None,
                 structs=None, header_parts=None, reason=None, special_kind=None):
        self.addr = addr
        self.status = status
        self.name = name
        self.src = src
        self.proto = proto
        self.externs = externs or []
        self.structs = structs or []          # (name, [(off, type)], end)
        self.header_parts = header_parts or []
        self.reason = reason
        self.special = special_kind
        self.compile = None
        self.landed = None
        self.path = None

    def to_dict(self):
        return {
            'addr': '0x%08x' % self.addr,
            'name': self.name,
            'status': self.status,
            'reason': self.reason,
            'special': self.special,
            'compile_clean': self.compile,
            'landed': self.landed,
            'path': self.path,
        }


def _struct_overlaps(placed):
    spans = []
    for off, ft in placed:
        sz = 4 if '*' in ft else translate.type_size_str(ft)
        spans.append((off, off + sz))
    spans.sort()
    for i in range(1, len(spans)):
        if spans[i][0] < spans[i - 1][1]:
            return True
    return False


def _norm_ft(t):
    t = t.strip()
    t = re.sub(r'\bstruct\s+', '', t)
    return t.replace(' ', '')


def _struct_fields(g, sname):
    for sn, placed, end in getattr(g, 'new_structs', []):
        if sn == sname:
            return placed, end
    return None, None


def _root_index(g, sname):
    for var, (sn, _fields) in getattr(g, 'view_types', {}).items():
        if sn != sname:
            continue
        for idx, nv in enumerate(getattr(g, 'param_names', {}).values()):
            if nv == var:
                return idx
    return None


def _vtable_hint(g, sname):
    text = g.fmeta.get('_raw_decomp') or ''
    m = re.search(r'PTR_LAB_([0-9a-fA-F]{8})', text)
    if not m:
        m = re.search(r'PTR_LAB_([0-9a-fA-F]{8})', g.fmeta.get('_amt911_body') or '')
    if m:
        return m.group(1).lower()
    m = re.search(r'_\s*=\s*&?(?:PTR_FUN|PTR_LAB|PTR_DAT)_([0-9a-fA-F]{8})', text)
    if m:
        return m.group(1).lower()
    return None


class ClassRegistry:
    """Merge per-function one-off object views into one named struct per object.

    Union rules, strongest first:
      * same vtable address and root argument index;
      * identical field offset/type signature and root argument index.
    """
    def __init__(self, topic):
        self.topic = topic
        self.parent = {}
        self.members = {}
        self.info = {}   # old struct -> (root, vtable, fields)
        self._first = {}

    def _add(self, name):
        if name not in self.parent:
            self.parent[name] = name
            self.members[name] = [name]

    def find(self, x):
        self._add(x)
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a, b):
        ra, rb = self.find(a), self.find(b)
        if ra == rb:
            return ra
        self.parent[rb] = ra
        self.members[ra].extend(self.members.pop(rb, []))
        return ra

    def record(self, g):
        for sname, placed, end in getattr(g, 'new_structs', []):
            if sname in self.info:
                continue
            root = _root_index(g, sname)
            vt = _vtable_hint(g, sname)
            sig = tuple(sorted((off, _norm_ft(ft)) for off, ft in placed))
            self.info[sname] = (root, vt, sig, placed, end)
            self._add(sname)
            for other, (oroot, ovt, osig, oplaced, _end) in list(self.info.items()):
                if other == sname or oroot != root:
                    continue
                same_vt = vt is not None and ovt is not None and vt == ovt
                same_sig = sig == osig and root is not None
                if not (same_vt or same_sig):
                    continue
                # A shared view must not contain fields whose spans overlap at different offsets.
                ok = True
                # At shared offsets the type sets must agree exactly, otherwise
                # union-member names in already-emitted source would change.
                pmap = {o: set() for o, _ in placed}
                for o, t in placed:
                    pmap.setdefault(o, set()).add(t)
                omap = {o: set() for o, _ in oplaced}
                for o, t in oplaced:
                    omap.setdefault(o, set()).add(t)
                for o in set(pmap) & set(omap):
                    if pmap[o] != omap[o]:
                        ok = False
                        break
                if ok:
                    for o1, t1 in placed:
                        s1 = 4 if '*' in t1 else translate.type_size_str(t1)
                        for o2, t2 in oplaced:
                            if o1 == o2:
                                continue
                            s2 = 4 if '*' in t2 else translate.type_size_str(t2)
                            if o1 < o2 + s2 and o2 < o1 + s1:
                                ok = False
                                break
                        if not ok:
                            break
                if ok:
                    self.union(other, sname)

    def canonical(self, sname):
        if sname not in self.info:
            return sname
        root = self.find(sname)
        if root in self._first:
            return self._first[root]
        mem = sorted(self.members.get(root, [sname]), key=lambda s: self.info[s][4], reverse=True)
        vt = next((self.info[m][1] for m in mem if self.info[m][1]), None)
        root_idx = self.info[root][0]
        if vt:
            name = 'VtableObject_%s_%s' % (self.topic, vt)
        elif root_idx is not None:
            sig = tuple(sorted(self.info[root][2]))
            name = 'Arg%dObject_%s' % (root_idx, hashlib.md5(repr(sig).encode()).hexdigest()[:6])
        else:
            # Rootless locals must stay distinct inside one function; keep the old suffix.
            m = re.match(r'(?:LocalView|GenObj)_([0-9a-fA-F]{8})_(.*)$', sname)
            if m:
                name = 'LocalView_%s_%s_%s' % (self.topic, m.group(1), m.group(2))
            else:
                name = 'LocalView_%s_%s' % (self.topic, re.sub(r'[^A-Za-z0-9_]', '_', sname))
        self._first[root] = name
        return name

    def merged(self):
        """Return canonical struct defs (name, placed, end, has_ptr)."""
        out = {}
        for sname, (root, vt, sig, placed, end) in self.info.items():
            cname = self.canonical(sname)
            rec = out.setdefault(cname, {'fields': {}, 'end': 0})
            for off, ft in placed:
                rec['fields'].setdefault(off, set()).add(ft)
            rec['end'] = max(rec['end'], end)
        res = []
        for name, rec in out.items():
            placed = []
            for off, fts in rec['fields'].items():
                # Prefer pointers and wider types; emit_header merges conflicts into a union.
                for ft in sorted(fts, key=lambda t: (('*' not in t), -translate.type_size_str(t))):
                    placed.append((off, ft))
            placed.sort(key=lambda x: (x[0], x[1]))
            end = max([off + (4 if '*' in ft else translate.type_size_str(ft)) for off, ft in placed] + [rec['end']])
            has_ptr = any('*' in ft or ft.startswith(('Vcall_', 'FnPtr_', 'GenVfn_', 'GenFp_', 'GenCode')) for _, ft in placed)
            res.append((name, placed, end, has_ptr))
        return res


class Generator:
    def __init__(self, inputs=None, stage_root=None):
        self.inputs = inputs or inp.Inputs()
        self.stage_root = stage_root or os.path.join(inp.ROOT, 'work', 'gen', 'out')
        from . import subword_args          # lazy: `python3 -m tools.gen.subword_args` imports this package first
        self.subword = subword_args
        self.original = subword_args.Original(self.inputs)
        translate.init_globals(self.inputs.funcs, self.inputs.imports, self.inputs.retmask, self.inputs)
        self.fm_by_addr = {}
        for rec in self.inputs.field_records:
            try:
                a = int(rec.get('addr', '0x0'), 16)
            except Exception:
                continue
            if str(rec.get('addr', '')).startswith('0x'):
                self.fm_by_addr.setdefault(a, []).append(rec)

    def _fieldmap_hints(self, g, addr):
        """Use work/fieldmap typed field records as field-type evidence when available."""
        recs = self.fm_by_addr.get(addr) or []
        hints = {}
        params = list(g.param_names.values())
        for rec in recs:
            if not rec.get('field') or rec.get('status') == 'placeholder':
                continue
            b = rec.get('base') or ''
            m = re.match(r'^arg(\d+)$', b)
            if not m:
                continue
            idx = int(m.group(1))
            if idx >= len(params):
                continue
            if rec.get('float'):
                ft = 'float' if rec.get('width') == 4 else 'double'
            else:
                w = rec.get('width')
                sg = rec.get('signed')
                ft = {1: 's8' if sg else 'u8', 2: 's16' if sg else 'u16',
                      4: 's32' if sg else 'u32', 8: 'u64'}.get(w)
            if not ft:
                continue
            off = rec.get('offset', 0)
            if isinstance(off, str):
                try:
                    off = int(off, 0)
                except Exception:
                    continue
            hints.setdefault(params[idx], {})[off] = ft
        return hints

    def _try_special(self, addr, row, fmeta, topic, prefix, header_name):
        try:
            s = special.gen_amt911_simple(self.inputs, row, fmeta, addr, prefix, header_name)
            if s:
                return s, None
        except Exception:
            pass
        t = special.tail_thunk(self.inputs, addr)
        if t:
            try:
                return special.gen_tail(self.inputs, row, fmeta, addr, t[0], t[1], prefix, header_name, t[2]), None
            except Exception as e:
                return None, 'tail:' + type(e).__name__ + ':' + str(e)[:60]
        if 'UNRECOVERED_JUMPTABLE' in (self.inputs.decomp_text(addr) or '') or '>> 1' in (self.inputs.decomp_text(addr) or ''):
            try:
                s = special.gen_pmf(self.inputs, row, fmeta, addr, prefix, header_name)
                if s:
                    return s, None
            except Exception:
                pass
        return None, None

    def generate_one(self, addr, topic, prefix='gen', header_name=None):
        header_name = header_name or (prefix + '_' + topic)
        row = self.inputs.row(addr)
        fmeta = self.inputs.fmeta(addr)
        if not fmeta.get('c_file'):
            return Result(addr, 'skipped', reason='no decomp')
        raw = self.inputs.decomp_text(addr)
        fmeta['_raw_decomp'] = raw or ''
        ab = self.inputs.amt911_body(addr)
        if ab:
            fmeta['_amt911_body'] = ab[0]
        s, serr = self._try_special(addr, row, fmeta, topic, prefix, header_name)
        if s:
            return Result(addr, 'generated', name=s['name'], src=s['src'], proto=s['proto'],
                          externs=s['externs'], structs=s.get('structs', []),
                          header_parts=s.get('header_parts', []), special_kind=s.get('special'))
        if serr:
            return Result(addr, 'skipped', reason=serr)
        g = translate.FuncGen(row, fmeta, topic, prefix, header_name)
        try:
            g.parse()
            g.transform_concat()
            reason = g.collect_unsupported()
            if reason:
                return Result(addr, 'skipped', reason=reason)
            g.setup_names()
            fmh = self._fieldmap_hints(g, addr)
            if fmh:
                g.forced_view_fields = fmh
            g.transform_globals2()
            g.transform_vtables()
            g.check_no_indirect()
            g.simplify_null_casts()
            reason = g.analyze_all()
            if reason:
                return Result(addr, 'skipped', reason=reason)
            g.build_views()
            g.build_nested_views()
            try:
                ff = fieldtypes.scan_float_fields(self.inputs, addr, deep=True)
                if ff and (ff.get('direct') or ff.get('nested')):
                    g.apply_float_field_hints(ff)
                    g.sync_nested_view_fields()
            except Exception:
                pass
            try:
                uf = fieldtypes.scan_unsigned_fields(self.inputs, addr)
                if uf and (uf.get('direct') or uf.get('nested')):
                    g.apply_unsigned_field_hints(uf)
                    g.sync_nested_view_fields()
            except Exception:
                pass
            try:
                rf = fieldtypes.function_returns_float(self.inputs, addr)
            except Exception:
                rf = False
            try:
                g.apply_argmask(self.inputs.argmask_for(addr))
            except Exception:
                pass
            try:
                g.apply_retmask(self.inputs.retmask_for(addr), force_float=rf)
            except Exception:
                pass
            reason = g.check_unresolved_derefs()
            if reason:
                return Result(addr, 'skipped', reason=reason)
            g.promote_pointer_usage()
            g.fixup_pointer_arith()
            g.fixup_byte_pointer_arith()
            g.fixup_pointer_types()
            g.split_mixed_locals()
            g.split_mixed_view_locals()
            g.decls = g.collect_decls()
            g.fixup_bad_pointer_casts()
            g.promote_frame_fields()
            g.promote_locals()
            g.promote_data_decls()
            g.split_mixed_view_locals(allow_demote=False)
            g.promote_locals()
            g.promote_pointer_targets()
            g.unify_view_structs()
            if getattr(g, 'new_structs', None):
                cleaned = []
                for _sn, _placed, _end in g.new_structs:
                    if any(off < 0 for off, _ft in _placed):
                        _placed = [(off, ft) for off, ft in _placed if off >= 0]
                    cleaned.append((_sn, _placed, _end))
                g.new_structs = cleaned
            g.transform_calls()
            g.tail_u64_calls()
            g.promote_hidden_u64_returns()
            g.propagate_float_types()
            g.sync_nested_view_fields()
            g.reinterpret_float_assignments()
            g.lower_srem()
            g.adapt_return_types()
            g.sync_struct_fields()
            g.validate_conversions()
            g.fixup_comparisons()
            g.wrap_float_ops()
            g.normalize_pointer_casts()
            g.wrap_pointer_assignments()
            g.sync_struct_fields()
            g.fix_call_arg_types()
            g.fix_pointer_lvalues()
            g.fixup_post_pointer_arith()
            g.check_pointer_assignments()
            g.promote_data_decls()
            g.fixup_post_pointer_arith()
            g.check_known_ids()
            g.improve_local_names()
            g.fix_view_local_decls()
            g.fix_pointer_subscripts()
            g.fixup_post_pointer_arith()
            g.check_pointer_assignments()
            g.promote_data_decls()
            g.fixup_post_pointer_arith()
            g.fix_post_void_derefs()
            g.fixup_comparisons()
            g.simplify_redundant_casts()
            g.wrap_pointer_assignments()
            g.guard_pointer_width_casts()
            g.fix_residual_conversions()
            if getattr(g, 'new_structs', None):
                for _i, (_sn, _placed, _end) in enumerate(g.new_structs):
                    if any(off < 0 for off, _ft in _placed):
                        g.new_structs[_i] = (_sn, [(off, ft) for off, ft in _placed if off >= 0], _end)
            src = g.emit()
            if re.search(r'\bf_-|offsetof\([^)]*f_-', src + '\n'.join(getattr(g, 'header_parts', []))):
                return Result(addr, 'skipped', reason='negative field offset')
            # the EBOOT narrows sub-word parameters in the callee; psp-gcc trusts the caller
            src, g.proto = self.subword.narrow_generated(self.original, addr, g.name, src, g.proto)
        except Exception as e:
            if os.environ.get('GT_GEN_DEBUG'):
                import traceback; traceback.print_exc()
            return Result(addr, 'skipped', reason='exc:' + type(e).__name__ + ':' + str(e)[:80])
        # Keep the AST object for class recovery and header merger.
        r = Result(addr, 'generated', name=g.name, src=src, proto=g.proto,
                   externs=list(g.externs), structs=list(getattr(g, 'new_structs', [])),
                   header_parts=list(getattr(g, 'header_parts', [])))
        r._g = g
        return r

    def folder(self, folder, addrs, topic=None, prefix='gen', limit=None):
        topic = topic or folder
        outdir = os.path.join(self.stage_root, folder)
        os.makedirs(outdir, exist_ok=True)
        for old in glob.glob(os.path.join(outdir, '*.c')):
            os.remove(old)
        hpath = os.path.join(outdir, folder + '.h')
        if os.path.exists(hpath):
            os.remove(hpath)
        os.makedirs(self.stage_root, exist_ok=True)
        inc = os.path.join(self.stage_root, 'include')
        if not os.path.exists(inc):
            os.symlink(os.path.join('..', '..', '..', 'rewrite', 'include'), inc)
            # The relative link above is correct from work/gen/out/include's parent; also make
            # the compiler-visible path robust for callers using an absolute include path.
        reg = ClassRegistry(topic)
        results = []
        for i, a in enumerate(addrs):
            if limit is not None and i >= limit:
                break
            r = self.generate_one(a, topic, prefix, folder)
            if r.status == 'generated' and hasattr(r, '_g'):
                reg.record(r._g)
            results.append(r)
        # canonicalise every generated struct name and propagate the rename into
        # source, prototypes, externs, header parts and merged field types.
        all_repl = {}
        for r in results:
            if not hasattr(r, '_g'):
                continue
            for sname, _p, _e in getattr(r._g, 'new_structs', []):
                cname = reg.canonical(sname)
                if cname != sname:
                    all_repl[sname] = cname
        final_defs = {name: placed for name, placed, _end, _hp in reg.merged()}
        for r in results:
            g = getattr(r, '_g', None)
            if g is None or r.status != 'generated':
                continue
            changed = False
            g.build_parent_map()
            parent = g.parent_map
            for n in translate.walk(g.fd.body):
                if not (isinstance(n, translate.c_ast.StructRef) and isinstance(n.field, translate.c_ast.ID)):
                    continue
                fname = n.field.name
                off = translate.parse_field_member(fname)
                if off is None:
                    continue
                sname = g._struct_of_expr(n.name)
                if not sname:
                    continue
                cname = reg.canonical(sname)
                placed = final_defs.get(cname)
                if not placed:
                    continue
                fts = sorted({ft for o, ft in placed if o == off})
                if not fts:
                    continue
                et = getattr(g, 'expr_types', {}).get(id(n))
                par = parent.get(id(n))
                if et is None and isinstance(par, translate.c_ast.Assignment):
                    if par.lvalue is n and g.expr_ptr(par.rvalue):
                        et = g.ptr_key(par.rvalue) or 'void *'
                    elif par.rvalue is n:
                        et = g.expr_types.get(id(par.lvalue)) or g._decl_type_text(par.lvalue.name if isinstance(par.lvalue, translate.c_ast.ID) else '')
                if et in fts:
                    ft_use = et
                elif len(fts) == 1:
                    ft_use = fts[0]
                elif g.expr_ptr(n):
                    ptrs = [t for t in fts if '*' in t]
                    ft_use = ptrs[0] if ptrs else fts[0]
                else:
                    ft_use = fts[0]
                want = translate.field_member_name(off, ft_use, fts)
                if n.field.name != want:
                    n.field.name = want
                    changed = True
                if et is None:
                    g.expr_types[id(n)] = ft_use
            if changed:
                r.src, r.proto = self.subword.narrow_generated(self.original, r.addr, g.name, g.emit(), g.proto)
        def rewrite_text(t):
            if t is None:
                return t
            for old, new in sorted(all_repl.items(), key=lambda kv: -len(kv[0])):
                t = re.sub(r'\b%s\b' % re.escape(old), new, t)
            return t
        for r in results:
            r.src = rewrite_text(r.src)
            r.proto = rewrite_text(r.proto)
            r.externs = [rewrite_text(x) for x in r.externs]
            r.header_parts = [rewrite_text(x) for x in r.header_parts]
        struct_defs = []
        for name, placed, end, has_ptr in reg.merged():
            placed = [(off, rewrite_text(ft)) for off, ft in placed]
            struct_defs.append((name, placed, end, has_ptr))
        # Resolve conflicting extern prototypes for the same callee name by
        # giving later files a signature-tagged symbol (still ending in _<addr>).
        # Pre-seed with folder-defined prototypes so externs never clash with protos.
        seen_extern = {}
        defined_protos = set()
        for r in results:
            if r.status != 'generated' or not r.proto:
                continue
            mp = re.search(r'\b([A-Za-z_]\w+)\s*\(', r.proto)
            if mp:
                pnm = mp.group(1)
                seen_extern[pnm] = 'extern ' + r.proto.strip()
                defined_protos.add(pnm)
        for r in results:
            if r.status != 'generated':
                continue
            new_ex = []
            for ex in r.externs:
                mm = re.search(r'\b([A-Za-z_]\w+)\s*\(', ex)
                if not mm:
                    new_ex.append(ex)
                    continue
                nm = mm.group(1)
                if nm not in seen_extern:
                    seen_extern[nm] = ex
                    new_ex.append(ex)
                elif seen_extern[nm] == ex:
                    if nm not in defined_protos:
                        new_ex.append(ex)
                else:
                    tag = __import__('hashlib').md5(ex.encode()).hexdigest()[:4]
                    m2 = re.match(r'^(.*)_([0-9a-fA-F]{8})$', nm)
                    if m2:
                        newnm = '%s_%s_%s' % (m2.group(1), tag, m2.group(2))
                    else:
                        newnm = '%s_%s' % (nm, tag)
                    r.src = re.sub(r'\b%s\b' % re.escape(nm), newnm, r.src)
                    ex2 = re.sub(r'\b%s\b' % re.escape(nm), newnm, ex)
                    seen_extern[newnm] = ex2
                    new_ex.append(ex2)
            r.externs = new_ex
        externs = []
        protos = []
        extra = []
        footers = []
        seen_extra = set()
        for r in results:
            if r.status != 'generated':
                continue
            externs.extend(r.externs)
            protos.append(r.proto)
            for s in r.structs:
                # PMF special structs are plain declaration strings, not (name, placed, end).
                if isinstance(s, str) and s not in seen_extra:
                    seen_extra.add(s)
                    extra.append(s)
            for p in r.header_parts:
                if p and p not in seen_extra:
                    seen_extra.add(p)
                    extra.append(p)
            for fp in getattr(getattr(r, '_g', None), '_footer_parts', []):
                if fp and fp not in seen_extra:
                    seen_extra.add(fp)
                    footers.append(fp)
        translate.emit_header(topic, outdir, struct_defs, externs, protos, extra,
                              header_name=folder, credit=True,
                              comment='generated by tools/gen from Ghidra decomp; one function per file',
                              footer_parts=footers)
        manifest = {
            'folder': folder,
            'topic': topic,
            'prefix': prefix,
            'header': folder + '.h',
            'functions': [r.to_dict() for r in results],
        }
        mpath = os.path.join(self.stage_root, folder + '.manifest.json')
        os.makedirs(os.path.dirname(mpath), exist_ok=True)
        json.dump(manifest, open(mpath, 'w'), indent=1)
        # write generated sources
        for r in results:
            if r.status == 'generated':
                p = os.path.join(outdir, r.name + '.c')
                open(p, 'w').write(r.src)
                r.path = p
        return results

    def register_coverage(self, cov, range_key):
        pass
