"""Parse existing typed class headers and provide guest-32 layout lookup."""
import re
from pathlib import Path

SCALAR_SIZE = {
    'u8': 1, 's8': 1, 'char': 1, 'bool': 1, 'undefined1': 1,
    'u16': 2, 's16': 2, 'short': 2, 'undefined2': 2,
    'u32': 4, 's32': 4, 'int': 4, 'float': 4, 'undefined4': 4,
    'u64': 8, 's64': 8, 'double': 8, 'undefined8': 8,
}
SIGNED_SCALARS = {'s8', 's16', 's32', 's64', 'char', 'short', 'int', 'long'}
UNSIGNED_SCALARS = {'u8', 'u16', 'u32', 'u64'}
FLOAT_SCALARS = {'float', 'double'}


class Field:
    def __init__(self, name, ctype, off, size, ptr_target=None, elem_size=None,
                 arrlen=1, kind='scalar', base_ctype=None):
        self.name = name
        self.ctype = ctype                  # canonical type text
        self.off = off
        self.size = size                    # total field span in bytes
        self.ptr_target = ptr_target        # struct name if pointer to known struct
        self.elem_size = elem_size          # element size for arrays
        self.arrlen = arrlen
        self.kind = kind                    # scalar, ptr, array, struct
        self.base_ctype = base_ctype        # scalar/struct element type name
        self.is_padding = bool(re.match(r'^(pad_|tail_pad)', name)) and kind == 'array' and base_ctype == 'u8'

    @property
    def end(self):
        return self.off + self.size


class Struct:
    def __init__(self, name, source):
        self.name = name
        self.source = source
        self.raw_fields = []    # Field with provisional sizes
        self.fields = []        # sorted resolved
        self.by_off = {}
        self.size = 0
        self.declared_size = None

    def field_at(self, off):
        for f in self.fields:
            if f.off == off:
                return f
        return None

    def locate(self, off, width=1):
        """Return (field, sub_index_info) for an access at off.

        Supports exact field, one scalar array element, or nested array of struct.
        Returns None when the access is in padding / outside.
        """
        cands = [f for f in self.fields if f.off == off]
        if cands:
            for f in cands:
                if f.size == width:
                    return f, None
            return cands[0], None
        for f in self.fields:
            if f.off == off:
                return f, None
            if f.off < off < f.end:
                if f.kind == 'array' and f.elem_size:
                    rel = off - f.off
                    if rel % f.elem_size == 0:
                        idx = rel // f.elem_size
                        return f, {'kind': 'array_scalar' if f.base_ctype in SCALAR_SIZE else 'array_struct',
                                   'base_ctype': f.base_ctype, 'elem_size': f.elem_size,
                                   'index': idx, 'field': f}
                    return f, {'kind': 'array_byte', 'base_ctype': f.base_ctype,
                               'elem_size': f.elem_size, 'index': rel, 'field': f}
                if f.kind == 'struct' and f.ptr_target:
                    # nested struct field: hand back sub-offset in target struct
                    return f, {'kind': 'nested_struct', 'target': f.ptr_target,
                               'sub_off': off - f.off, 'field': f}
        return None


def _strip_comments(line):
    m = re.search(r'/\*(.*?)\*/', line)
    comment = m.group(1) if m else ''
    code = re.sub(r'/\*.*?\*/', '', line)
    return code.strip(), comment


def _eval_expr(s, defines=None):
    defines = defines or {}
    s = re.sub(r'\b(0x[0-9a-fA-F]+|\d+)[uUlL]+\b', r'\1', s)
    for k, v in defines.items():
        s = re.sub(r'\b%s\b' % re.escape(k), str(v), s)
    if not re.fullmatch(r'[0-9a-fA-FxX\s+\-*/()]+', s):
        raise ValueError('bad array expr ' + s)
    return int(eval(s, {'__builtins__': {}}, {}))


FIELD_RE = re.compile(
    r'^(?P<typ>(?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*)'
    r'\s+(?P<decls>.+?)\s*;$'
)


def _clean_comments(text):
    """Replace comments/string-safe? Keep comments out but preserve offsets and newlines."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            end = n if j < 0 else j + 2
            out.append(''.join('\n' if c == '\n' else ' ' for c in text[i:end]))
            i = end
        elif text.startswith('//', i):
            j = text.find('\n', i + 2)
            end = n if j < 0 else j
            out.append(' ' * (end - i))
            i = end
        elif text[i] in ('"', "'"):
            q = text[i]
            j = i + 1
            while j < n:
                if text[j] == '\\':
                    j += 2
                    continue
                if text[j] == q:
                    j += 1
                    break
                j += 1
            out.append(text[i:j])
            i = j
        else:
            out.append(text[i])
            i += 1
    return ''.join(out)


def _scan_struct_blocks(text):
    """Yield (name, body, whole_text_slice, kind) for each named struct/union definition."""
    clean = _clean_comments(text)
    # only scan top-level definitions (not function-local unions inside inline helpers)
    segments = []
    depth = 0
    seg_start = 0
    for i, ch in enumerate(clean):
        if ch == '{':
            if depth == 0:
                segments.append((seg_start, i))
            depth += 1
        elif ch == '}':
            depth -= 1
            if depth == 0:
                seg_start = i + 1
    if depth == 0:
        segments.append((seg_start, len(clean)))
    matches = []
    for a, b in segments:
        for m in re.finditer(r'\b(struct|union)\b', clean[a:b]):
            matches.append((m.start() + a, m.end() + a, m.group(1)))
    for mstart, mend, kind in sorted(matches):
        i = mend
        tag = None
        while i < len(clean):
            while i < len(clean) and clean[i].isspace():
                i += 1
            if clean.startswith('__attribute__', i):
                j = clean.find('(', i)
                if j < 0:
                    break
                depth_p = 0
                k = j
                while k < len(clean):
                    if clean[k] == '(':
                        depth_p += 1
                    elif clean[k] == ')':
                        depth_p -= 1
                        if depth_p == 0:
                            k += 1
                            break
                    k += 1
                i = k
                continue
            mtag = re.match(r'([A-Za-z_]\w*)', clean[i:])
            if mtag and tag is None:
                tag = mtag.group(1)
                i += len(tag)
                continue
            break
        if i >= len(clean) or clean[i] != '{':
            continue
        depth = 0
        j = i
        while j < len(clean):
            if clean[j] == '{':
                depth += 1
            elif clean[j] == '}':
                depth -= 1
                if depth == 0:
                    break
            j += 1
        if depth != 0:
            continue
        body = text[i + 1:j]
        k = j + 1
        while k < len(clean) and clean[k].isspace():
            k += 1
        trail = None
        mt = re.match(r'([A-Za-z_]\w*)', clean[k:])
        if mt:
            trail = mt.group(1)
            k += len(trail)
            while k < len(clean) and clean[k].isspace():
                k += 1
        if k >= len(clean) or clean[k] != ';':
            continue
        name = trail or tag
        if not name:
            continue
        yield name, body, text[mstart:k + 1], kind


def _stmt_offset(orig, clean):
    m = re.search(r'(?<![\w])(?:\+?0x([0-9a-fA-F]+))', orig)
    if m:
        return int(m.group(1), 16)
    return None


def _parse_struct_body(body, path, defines, is_union=False):
    clean = _clean_comments(body)
    fields = []
    cursor = 0
    start = 0
    depth = 0

    def parse_stmt(stmt_orig, stmt_clean):
        nonlocal cursor
        stmt = ' '.join(stmt_clean.split())
        stmt = stmt.rstrip(';').strip()
        if not stmt:
            return
        comment_orig = ''.join(re.findall(r'/\*.*?\*/|//[^\n]*', stmt_orig, re.S))
        off = _stmt_offset(comment_orig, stmt_clean)
        explicit_off = off is not None
        # inline anonymous union/struct member (optionally with __attribute__)
        m_kw = re.match(r'^(union|struct)\b', stmt)
        if m_kw:
            p = m_kw.end()
            while p < len(stmt) and stmt[p] != '{':
                if stmt.startswith('__attribute__', p):
                    q = stmt.find('(', p)
                    if q < 0:
                        break
                    dp = 0
                    k = q
                    while k < len(stmt):
                        if stmt[k] == '(':
                            dp += 1
                        elif stmt[k] == ')':
                            dp -= 1
                            if dp == 0:
                                k += 1
                                break
                        k += 1
                    p = k
                else:
                    p += 1
            if p < len(stmt) and stmt[p] == '{':
                dp = 0
                q = p
                while q < len(stmt):
                    if stmt[q] == '{':
                        dp += 1
                    elif stmt[q] == '}':
                        dp -= 1
                        if dp == 0:
                            break
                    q += 1
                if dp == 0:
                    inner = stmt[p + 1:q]
                    rest = stmt[q + 1:].strip()
                    _inner_fields, inner_span = _parse_struct_body(inner, path, defines, is_union=(m_kw.group(1) == 'union'))
                    if not _inner_fields:
                        inner_span = inner_span or 4
                    else:
                        inner_span = max([f.off + (f.size or SCALAR_SIZE.get(f.base_ctype, 4) * max(1, f.arrlen)) for f in _inner_fields] + [inner_span])
                    mn = re.match(r'^([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*$', rest)
                    if not mn:
                        # anonymous member: inside a struct its fields are promoted at this offset
                        span = inner_span or 4
                        if is_union:
                            cursor = max(cursor, span)
                        else:
                            base_off = cursor
                            for inf in _inner_fields:
                                inf.off += base_off
                                inf.explicit_off = True
                                fields.append(inf)
                            cursor = base_off + span
                        return
                    name = mn.group(1)
                    arrs = re.findall(r'\[([^\]]+)\]', mn.group(2) or '')
                    arrlen = 1
                    for a in arrs:
                        arrlen *= _eval_expr(a, defines)
                    size = (inner_span or 4) * arrlen
                    typ = {1: 'u8', 2: 'u16', 4: 'u32', 8: 'u64'}.get(inner_span, 'u32')
                    if off is None:
                        off = 0 if is_union else cursor
                    if typ == 'u32' and inner_span not in (1, 2, 4, 8):
                        f = Field(name, 'u8', off, size, base_ctype='u8', arrlen=size, elem_size=1, kind='array')
                    elif arrlen > 1:
                        f = Field(name, typ, off, size, base_ctype=typ, arrlen=arrlen, kind='array')
                        f.elem_size = inner_span
                    else:
                        f = Field(name, typ, off, size, kind='scalar', base_ctype=typ, arrlen=1)
                    f.explicit_off = explicit_off
                    fields.append(f)
                    cursor = max(cursor, off + size)
                    return
        fpm = re.match(r'^.*?\(\s*\*\s*(?P<name>[A-Za-z_]\w*)(?P<arrays>(?:\[[^\]]+\])*)\s*\)\s*\([^)]*\)\s*$', stmt)
        if fpm:
            if off is None:
                off = 0 if is_union else cursor
            arrs = re.findall(r'\[([^\]]+)\]', fpm.group('arrays') or '')
            arrlen = 1
            for a in arrs:
                arrlen *= _eval_expr(a, defines)
            f = Field(fpm.group('name'), 'void*', off, 4 * arrlen, kind='ptr', ptr_target=None,
                      base_ctype='void', arrlen=arrlen)
            if arrlen > 1:
                f.kind = 'array'
                f.elem_size = 4
            f.explicit_off = explicit_off
            fields.append(f)
            cursor = max(cursor, off + 4 * arrlen)
            return
        fm = re.match(r'^(?P<typ>(?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*)'
                      r'\s*(?P<stars>\**)\s*(?P<name>[A-Za-z_]\w*)\s*'
                      r'(?P<arrays>(?:\[[^\]]+\])*)\s*$', stmt)
        if not fm:
            raise ValueError('field parse %s: %r' % (path, stmt))
        typ = fm.group('typ').strip()
        stars = len(fm.group('stars'))
        base = typ.replace('*', '').strip()
        base = re.sub(r'^struct\s+', '', base)
        base = re.sub(r'^const\s+', '', base)
        name = fm.group('name')
        if stars:
            typ = typ + (' ' if not typ.endswith('*') else '') + ('*' * stars)
        arrays = re.findall(r'\[([^\]]+)\]', fm.group('arrays') or '')
        if off is None:
            off = 0 if is_union else cursor
        if stars:
            kind = 'ptr'
        elif arrays:
            kind = 'array'
        elif base in SCALAR_SIZE or base in ('const',):
            kind = 'scalar'
        else:
            kind = 'struct'
        arrlen = 1
        for a in arrays:
            arrlen *= _eval_expr(a, defines)
        f = Field(name, typ.replace(' ', ''), off, 0, elem_size=None,
                  arrlen=arrlen, kind=kind, base_ctype=base)
        if stars:
            f.ptr_target = base if base not in SCALAR_SIZE and base != 'void' else None
            f.size = 4 * stars * max(1, arrlen)
        # provisional advance for layout cursor (later resolution refines unknown sizes)
        step = f.size if f.size else (SCALAR_SIZE.get(base, 0) * max(1, arrlen))
        if step:
            cursor = max(cursor, off + step)
        else:
            cursor = max(cursor, off)
        f.explicit_off = explicit_off
        fields.append(f)

    i = 0
    n = len(clean)
    while i < n:
        ch = clean[i]
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
        elif ch == ';' and depth == 0:
            end_line = clean.find('\n', i + 1)
            if end_line < 0:
                end_line = n
            tail_orig = body[i + 1:end_line]
            if '/*' in tail_orig or '//' in tail_orig:
                # same-line trailing offset comment belongs to this field
                stmt_orig = body[start:end_line]
                parse_stmt(stmt_orig, clean[start:i])
                start = end_line + 1
                i = end_line + 1
                continue
            parse_stmt(body[start:i + 1], clean[start:i])
            start = i + 1
        i += 1
    return fields, cursor


def _parse_struct_union(inner, path, defines, is_union=True):
    fields, cursor = _parse_struct_body(inner, path, defines, is_union=is_union)
    span = cursor
    for f in fields:
        sz = f.size
        if not sz:
            sz = SCALAR_SIZE.get(f.base_ctype, 4) * max(1, f.arrlen)
        span = max(span, f.off + sz)
    return fields, max(span, cursor)


def _parse_structs_from_text(path, defines=None):
    text = Path(path).read_text()
    out = []
    for name, body, _whole, kind in _scan_struct_blocks(text):
        st = Struct(name, str(path))
        st.is_union = (kind == 'union')
        st.raw_fields, _cursor = _parse_struct_body(body, path, defines, is_union=(kind == 'union'))
        out.append(st)
    return out

def _find_size_asserts(text):
    res = {}
    for m in re.finditer(r'_Static_assert\s*\(\s*sizeof\s*\(\s*([A-Za-z_]\w*)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)', text):
        n = m.group(1)
        v = m.group(2)
        val = int(v, 16) if v.lower().startswith('0x') else int(v, 10)
        res.setdefault(n, []).append(val)
    return res


class HeaderDB:
    def __init__(self, include_dir='rewrite/include/types', extra_files=None):
        self.include_dir = Path(include_dir)
        core_files = sorted(self.include_dir.glob('*.h'))
        extra_paths = []
        if extra_files:
            for p in extra_files:
                q = Path(p)
                if q.exists() and q not in core_files and q not in extra_paths:
                    extra_paths.append(q)
        files = core_files + extra_paths
        self.structs = {}
        self.aliases = {}
        self.ptr_aliases = set()
        self.field_owner = {}
        texts = {}
        defines = {}
        for p in files:
            text = p.read_text()
            texts[p] = text
            for m in re.finditer(r'^\s*#define\s+([A-Za-z_]\w*)\s+(0x[0-9a-fA-F]+|\d+)', text, re.M):
                defines[m.group(1)] = int(m.group(2), 16) if m.group(2).lower().startswith('0x') else int(m.group(2), 10)
        prim = {'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'float', 'double', 'char', 'short', 'int', 'long', 'void', 'bool', 'const'}
        # aliases across all loaded headers (shared types first, then extra)
        for _ in range(4):
            before = dict(self.aliases)
            for p in files:
                text = texts[p]
                for m in re.finditer(r'typedef\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*;', text):
                    base, alias = m.group(1), m.group(2)
                    if base in ('struct', 'union'):
                        continue
                    if base in prim or base in self.aliases:
                        self.aliases[alias] = self.aliases.get(base, base)
                for m in re.finditer(r'typedef\s+struct\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*;', text):
                    a, b = m.group(1), m.group(2)
                    if a != b:
                        self.aliases[b] = a
                for m in re.finditer(r'typedef\s+[^;]*?\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\([^;]*\)\s*;', text):
                    self.ptr_aliases.add(m.group(1))
                for m in re.finditer(r'typedef\s+[A-Za-z_]\w*\s+\*\s*([A-Za-z_]\w*)\s*;', text):
                    self.ptr_aliases.add(m.group(1))
            if self.aliases == before:
                break
        # core headers own the canonical shared definitions; extra headers only add new types
        for p in core_files:
            for st in _parse_structs_from_text(p, defines):
                self.structs[st.name] = st
                self.field_owner[st.name] = str(p)
        for p in extra_paths:
            for st in _parse_structs_from_text(p, defines):
                if st.name in self.structs or self.canonical_name(st.name) in self.structs:
                    continue
                self.structs[st.name] = st
                self.field_owner[st.name] = str(p)
        self.size_asserts = {}
        field_offsets = {}
        for p, text in texts.items():
            for k, vs in _find_size_asserts(text).items():
                self.size_asserts.setdefault(k, set()).update(vs)
            for m in re.finditer(r'_Static_assert\s*\(\s*offsetof\s*\(\s*([A-Za-z_]\w*)\s*,\s*([A-Za-z_]\w*)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)', text):
                v = m.group(3)
                field_offsets[(m.group(1), m.group(2))] = int(v, 16) if v.lower().startswith('0x') else int(v, 10)
        for st in self.structs.values():
            for f in st.raw_fields:
                key = (st.name, f.name)
                if key in field_offsets:
                    f.off = field_offsets[key]
                    f.explicit_off = True
        self._resolve()

    def canonical_name(self, name):
        return self.aliases.get(name, name)

    def canonical_name(self, name):
        return self.aliases.get(name, name)

    def _resolve(self):
        # resolve field sizes; structs may reference each other (iterative)
        for _ in range(8):
            changed = False
            for st in self.structs.values():
                for f in st.raw_fields:
                    if f.size:
                        continue
                    base = self.canonical_name(f.base_ctype)
                    if base in self.ptr_aliases or f.base_ctype in self.ptr_aliases:
                        if f.kind == 'array' or f.arrlen > 1:
                            f.kind = 'array'
                            f.elem_size = 4
                            f.size = 4 * max(1, f.arrlen)
                            f.base_ctype = 'void'
                            f.ctype = 'void*'
                            f.ptr_target = None
                        else:
                            f.kind = 'ptr'
                            f.size = 4
                            f.base_ctype = 'void'
                            f.ctype = 'void*'
                            f.ptr_target = None
                        changed = True
                    elif f.kind == 'scalar' or (f.kind == 'struct' and base in SCALAR_SIZE):
                        if base in SCALAR_SIZE:
                            f.size = SCALAR_SIZE[base] * f.arrlen
                            f.elem_size = SCALAR_SIZE[base]
                            f.base_ctype = base
                            if f.arrlen > 1:
                                f.kind = 'array'
                            else:
                                f.kind = 'scalar'
                            changed = True
                    elif f.kind == 'array':
                        if base in SCALAR_SIZE:
                            es = SCALAR_SIZE[base]
                            f.elem_size = es
                            f.size = es * f.arrlen
                            f.base_ctype = base
                            changed = True
                        elif base in self.structs and self.structs[base].size:
                            es = self.structs[base].size
                            f.elem_size = es
                            f.size = es * f.arrlen
                            f.ptr_target = base
                            f.base_ctype = base
                            f.kind = 'array'
                            changed = True
                    elif f.kind == 'struct':
                        if base in self.structs and self.structs[base].size:
                            f.size = self.structs[base].size
                            f.ptr_target = base
                            f.base_ctype = base
                            f.elem_size = f.size
                            changed = True
                    if f.kind == 'ptr':
                        # size already 4 (or stars*4); resolve pointer target alias
                        tgt = f.ptr_target
                        if tgt is not None:
                            tgt = self.canonical_name(tgt)
                            if tgt in self.structs:
                                f.ptr_target = tgt
                                f.ctype = f.ptr_target + '*' * max(1, f.ctype.count('*'))
                            else:
                                f.ptr_target = None
                        changed = True
            # struct sizes known from asserts or max end; keep provisional for forward refs
            for st in self.structs.values():
                known = set(self.size_asserts.get(st.name, set()))
                if len(known) == 1:
                    st.size = next(iter(known))
                elif not st.size:
                    ends = [f.off + (f.size or 0) for f in st.raw_fields]
                    st.size = max(ends) if ends else 0
            if not changed:
                break
        # recompute offsets of fields that had no explicit offset/comment/assert
        for st in self.structs.values():
            cursor = 0
            is_union = bool(getattr(st, 'is_union', False))
            for f in st.raw_fields:
                if not getattr(f, 'explicit_off', False):
                    f.off = 0 if is_union else cursor
                sz = f.size or (SCALAR_SIZE.get(f.base_ctype, 0) * max(1, f.arrlen))
                if is_union:
                    cursor = max(cursor, f.off + sz)
                else:
                    cursor = f.off + sz
        # finalize fields and validate
        for st in self.structs.values():
            known = set(self.size_asserts.get(st.name, set()))
            if len(known) == 1:
                st.size = next(iter(known))
            for f in st.raw_fields:
                if not f.size:
                    raise ValueError('unresolved field %s.%s type %s' % (st.name, f.name, f.ctype))
                if f.kind == 'scalar' and f.arrlen > 1:
                    f.kind = 'array'
                    f.elem_size = SCALAR_SIZE.get(f.base_ctype, f.size // f.arrlen)
                if f.arrlen > 1 and f.kind == 'ptr':
                    f.kind = 'array'
                    f.size = 4 * f.arrlen
                    f.elem_size = 4
                    f.ptr_target = None
            st.fields = sorted(st.raw_fields, key=lambda x: (x.off, x.name))
            st.by_off = {}
            maxend = 0
            for f in st.fields:
                st.by_off.setdefault(f.off, f)
                maxend = max(maxend, f.off + f.size)
            if maxend > st.size:
                # allow explicit field extending beyond asserted size? flag in caller later
                st.size = maxend
            st.fields_span = maxend

    def get(self, name):
        return self.structs.get(self.canonical_name(name))

    def struct_names(self):
        return list(self.structs.keys())

    def field_at(self, sname, off):
        st = self.get(sname)
        if not st:
            return None
        return st.field_at(off)

    def locate(self, sname, off, width=1):
        st = self.get(sname)
        if not st:
            return None
        return st.locate(off, width)

    def describe_field(self, f):
        if f.kind == 'ptr':
            return '%s *' % (f.ptr_target or f.base_ctype if f.base_ctype not in SCALAR_SIZE else f.ctype)
        if f.kind == 'array':
            return '%s[%d]' % (f.base_ctype, f.arrlen)
        return f.ctype
