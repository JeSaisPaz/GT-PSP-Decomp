"""Small C expression/statement parser for mechanical rewrite files (GNU89 subset)."""
import re

TYPE_WORDS = {
    'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64',
    'float', 'double', 'void', 'uintptr_t', 'intptr_t', 'int', 'char',
    'short', 'long', 'unsigned', 'signed', 'const', 'struct', 'bool',
    'undefined1', 'undefined2', 'undefined4', 'undefined8', 'undefined',
}

TOKEN_RE = re.compile(r"""
    (?P<ws>\s+)
  | (?P<num>0[xX][0-9a-fA-F]+[uUlL]*|\d+\.\d+(?:[eE][+-]?\d+)?[fF]?|\d+[eE][+-]?\d+[fF]?|\d+[uUlL]*)
  | (?P<id>[A-Za-z_][A-Za-z0-9_]*)
  | (?P<str>"(?:\\.|[^"\\])*")
  | (?P<chr>'(?:\\.|[^'\\])*')
  | (?P<op><<=|>>=|->|\+\+|--|&&|\|\||<=|>=|==|!=|\+=|-=|\*=|/=|%=|&=|\|=|\^=|<<|>>|[{}()\[\];,?:.+\-*/%&|^~!<>=])
""", re.X)


def tokenize(s):
    toks = []
    pos = 0
    while pos < len(s):
        m = TOKEN_RE.match(s, pos)
        if not m:
            raise SyntaxError("bad token at %d: %r" % (pos, s[pos:pos + 40]))
        pos = m.end()
        k = m.lastgroup
        if k == 'ws':
            continue
        toks.append((k, m.group(k)))
    toks.append(('eof', ''))
    return toks


class Parser:
    PREC = {'||': 1, '&&': 2, '|': 3, '^': 4, '&': 5, '==': 6, '!=': 6,
            '<': 7, '>': 7, '<=': 7, '>=': 7, '<<': 8, '>>': 8,
            '+': 9, '-': 9, '*': 10, '/': 10, '%': 10}
    ASSIGN_OPS = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}

    def __init__(self, toks):
        self.t = toks
        self.i = 0

    def peek(self, k=0):
        return self.t[min(self.i + k, len(self.t) - 1)]

    def next(self):
        v = self.t[self.i]
        self.i += 1
        return v

    def accept(self, v):
        if self.peek()[1] == v:
            self.i += 1
            return True
        return False

    def expect(self, v):
        tok = self.next()
        if tok[1] != v:
            raise SyntaxError("expected %r got %r near %r" % (v, tok, self.t[max(0, self.i - 5):self.i + 5]))
        return tok

    def is_type_start(self):
        k, v = self.peek()
        return v in TYPE_WORDS

    def parse_type(self):
        parts = []
        while True:
            k, v = self.peek()
            if v in TYPE_WORDS or v == '*':
                parts.append(self.next()[1])
            else:
                break
        if not parts:
            raise SyntaxError('no type')
        return ' '.join(parts).replace(' *', '*').replace('* ', '*')

    def parse_decl(self):
        typ = self.parse_type()
        decls = []
        while True:
            stars = ''
            while self.peek()[1] == '*':
                self.next()
                stars += '*'
            name = self.next()
            if name[0] != 'id':
                raise SyntaxError("bad decl name %r" % (name,))
            fulltyp = typ
            if stars:
                fulltyp = (typ if typ.endswith('*') else typ + ' ') + stars
            arr = []
            while self.peek()[1] == '[':
                self.next()
                if self.peek()[1] == ']':
                    self.next()
                    arr.append(None)
                else:
                    e = self.parse_expr()
                    self.expect(']')
                    arr.append(e)
            init = None
            if self.accept('='):
                init = self.parse_expr()
            decls.append((fulltyp, name[1], arr, init))
            if self.accept(','):
                continue
            self.expect(';')
            break
        return {'k': 'decl', 'type': typ, 'decls': decls}

    def parse_function_body(self):
        stmts = []
        while self.peek()[0] != 'eof':
            stmts.append(self.parse_stmt())
        return stmts

    def parse_stmt(self):
        k, v = self.peek()
        if v == '{':
            self.next()
            stmts = []
            while self.peek()[1] != '}':
                stmts.append(self.parse_stmt())
            self.expect('}')
            return {'k': 'block', 'stmts': stmts}
        if v == 'if':
            self.next(); self.expect('('); c = self.parse_expr(); self.expect(')')
            a = self.parse_stmt(); b = None
            if self.accept('else'):
                b = self.parse_stmt()
            return {'k': 'if', 'c': c, 'a': a, 'b': b}
        if v == 'while':
            self.next(); self.expect('('); c = self.parse_expr(); self.expect(')')
            return {'k': 'while', 'c': c, 'a': self.parse_stmt()}
        if v == 'do':
            self.next(); a = self.parse_stmt(); self.expect('while'); self.expect('(')
            c = self.parse_expr(); self.expect(')'); self.expect(';')
            return {'k': 'do', 'c': c, 'a': a}
        if v == 'for':
            self.next(); self.expect('(')
            if self.accept(';'):
                init = None
            else:
                init = self.parse_decl() if self.is_type_start() else self.parse_expr_stmt(delim=';')
            if self.accept(';'):
                cond = None
            else:
                cond = self.parse_expr(); self.expect(';')
            if self.accept(')'):
                inc = None
            else:
                inc = self.parse_expr(); self.expect(')')
            body = self.parse_stmt()
            return {'k': 'for', 'init': init, 'c': cond, 'inc': inc, 'a': body}
        if v == 'return':
            self.next()
            e = None if self.peek()[1] == ';' else self.parse_expr()
            self.expect(';')
            return {'k': 'return', 'e': e}
        if v == 'break':
            self.next(); self.expect(';'); return {'k': 'break'}
        if v == 'continue':
            self.next(); self.expect(';'); return {'k': 'continue'}
        if self.is_type_start():
            return self.parse_decl()
        if v == ';':
            self.next(); return {'k': 'empty'}
        expr = self.parse_expr()
        self.expect(';')
        return {'k': 'expr', 'e': expr}

    def parse_expr_stmt(self, delim=';'):
        e = self.parse_expr(); self.expect(delim)
        return {'k': 'expr', 'e': e}

    def parse_expr(self):
        return self.parse_comma()

    def parse_comma(self):
        e = self.parse_assign()
        if self.peek()[1] == ',':
            es = [e]
            while self.accept(','):
                es.append(self.parse_assign())
            return {'k': 'comma', 'es': es}
        return e

    def parse_assign(self):
        l = self.parse_ternary()
        if self.peek()[1] in self.ASSIGN_OPS:
            op = self.next()[1]; r = self.parse_assign()
            return {'k': 'assign', 'op': op, 'l': l, 'r': r}
        return l

    def parse_ternary(self):
        c = self.parse_bin(1)
        if self.accept('?'):
            a = self.parse_expr(); self.expect(':'); b = self.parse_ternary()
            return {'k': 'cond', 'c': c, 'a': a, 'b': b}
        return c

    def parse_bin(self, minp):
        l = self.parse_unary()
        while True:
            op = self.peek()[1]
            p = self.PREC.get(op, 0)
            if p < minp:
                break
            self.next()
            r = self.parse_bin(p + 1)
            l = {'k': 'bin', 'op': op, 'l': l, 'r': r}
        return l

    def try_cast(self):
        if self.peek()[1] != '(':
            return None
        j = self.i + 1
        parts = []
        while j < len(self.t) and self.t[j][1] != ')':
            v = self.t[j][1]
            if v in TYPE_WORDS or v == '*':
                parts.append(v); j += 1
            else:
                return None
        if j >= len(self.t) or self.t[j][1] != ')' or not parts:
            return None
        if not any(p in TYPE_WORDS for p in parts):
            return None
        nxt = self.t[j + 1][1] if j + 1 < len(self.t) else ''
        if nxt in (';', ')', ',', ']', '}'):
            return None
        self.i = j + 1
        typ = ' '.join(parts).replace(' *', '*').replace('* ', '*')
        e = self.parse_unary()
        return {'k': 'cast', 'type': typ, 'e': e}

    def parse_unary(self):
        k, v = self.peek()
        if v == '(':
            c = self.try_cast()
            if c is not None:
                return c
        if v in ('*', '&', '-', '+', '~', '!', '++', '--'):
            op = self.next()[1]
            return {'k': 'unary', 'op': op, 'e': self.parse_unary()}
        return self.parse_postfix()

    def parse_postfix(self):
        e = self.parse_primary()
        while True:
            v = self.peek()[1]
            if v == '[':
                self.next(); i = self.parse_expr(); self.expect(']'); e = {'k': 'index', 'base': e, 'idx': i}
            elif v == '(':
                self.next(); args = []
                if self.peek()[1] != ')':
                    args.append(self.parse_assign())
                    while self.accept(','):
                        args.append(self.parse_assign())
                self.expect(')'); e = {'k': 'call', 'fn': e, 'args': args}
            elif v in ('->', '.'):
                op = self.next()[1]; f = self.next()
                if f[0] != 'id':
                    raise SyntaxError('member name')
                e = {'k': 'member', 'base': e, 'field': f[1], 'arrow': op == '->'}
            elif v in ('++', '--'):
                op = self.next()[1]; e = {'k': 'post', 'op': op, 'e': e}
            else:
                break
        return e

    def parse_primary(self):
        k, v = self.next()
        if k == 'num':
            return {'k': 'num', 'v': v}
        if k == 'id':
            return {'k': 'id', 'name': v}
        if k == 'str':
            return {'k': 'str', 'v': v}
        if k == 'chr':
            return {'k': 'chr', 'v': v}
        if v == '(':
            e = self.parse_expr(); self.expect(')'); return {'k': 'paren', 'e': e}
        raise SyntaxError("unexpected token %s %r near %r" % (k, v, self.t[max(0, self.i - 8):self.i + 8]))


def unwrap_paren(e):
    while e.get('k') == 'paren':
        e = e['e']
    return e


def norm_type(t):
    return re.sub(r'\s+', '', t)


def const_value(e):
    e = unwrap_paren(e)
    if e.get('k') == 'unary' and e['op'] in ('+', '-'):
        v = const_value(e['e'])
        if v is None:
            return None
        return -v if e['op'] == '-' else v
    if e.get('k') == 'num':
        s = e['v'].rstrip('uUlL')
        try:
            if s.lower().startswith('0x'):
                return int(s, 16)
            if '.' in s or 'e' in s.lower():
                return None
            return int(s, 10)
        except ValueError:
            return None
    return None


PREC = Parser.PREC


def fmt_expr(e, parent=0, right=False):
    k = e['k']
    if k == 'num':
        return e['v']
    if k == 'id':
        return e['name']
    if k == 'str':
        return e['v']
    if k == 'chr':
        return e['v']
    if k == 'raw':
        return e['v']
    if k == 'paren':
        return '(' + fmt_expr(e['e']) + ')'
    if k == 'comma':
        return ', '.join(fmt_expr(x) for x in e['es'])
    if k == 'assign':
        return "%s %s %s" % (fmt_expr(e['l']), e['op'], fmt_expr(e['r']))
    if k == 'cond':
        return "(%s ? %s : %s)" % (fmt_expr(e['c']), fmt_expr(e['a']), fmt_expr(e['b']))
    if k == 'bin':
        op = e['op']; p = PREC[op]
        s = "%s %s %s" % (fmt_expr(e['l'], p), op, fmt_expr(e['r'], p, True))
        if p < parent or (p == parent and right):
            s = '(' + s + ')'
        return s
    if k == 'unary':
        op = e['op']; inner = fmt_expr(e['e'], 11)
        if op in ('++', '--'):
            return op + inner
        return op + (inner if inner[:1] in '([+-~!' or not inner[:1].isalnum() else ' ' + inner)
    if k == 'post':
        return fmt_expr(e['e'], 11) + e['op']
    if k == 'cast':
        t = norm_type(e['type'])
        if t.endswith('*'):
            t = t[:-1] + ' *'
        return '(' + t + ')' + fmt_expr(e['e'], 11)
    if k == 'call':
        return "%s(%s)" % (fmt_expr(e['fn']), ', '.join(fmt_expr(a) for a in e['args']))
    if k == 'index':
        return "%s[%s]" % (fmt_expr(e['base'], 11), fmt_expr(e['idx']))
    if k == 'member':
        return "%s%s%s" % (fmt_expr(e['base'], 11), '->' if e.get('arrow') else '.', e['field'])
    raise ValueError(e)


def fmt_decl_item(fulltyp, name, arr, init):
    t = norm_type(fulltyp)
    if t.endswith('*'):
        s = "%s *%s" % (t[:-1].rstrip(), name)
    else:
        s = "%s %s" % (t, name)
    for a in arr:
        s += '[' + (fmt_expr(a) if a else '') + ']'
    if init is not None:
        s += ' = ' + fmt_expr(init)
    return s


def fmt_stmt(s, ind=0):
    pad = '    ' * ind
    k = s['k']
    if k == 'block':
        if not s['stmts']:
            return pad + '{}'
        return pad + '{\n' + '\n'.join(fmt_stmt(x, ind + 1) for x in s['stmts']) + '\n' + pad + '}'
    if k == 'decl':
        parts = [fmt_decl_item(ft, nm, arr, init) for (ft, nm, arr, init) in s['decls']]
        return pad + ';\n'.join([pad + x for x in parts[:-1]] + [parts[-1]]) if False else pad + (';\n' + pad).join(parts) + ';'
    if k == 'decls':
        return '\n'.join(pad + x for x in s['decls'])
    if k == 'expr':
        return pad + fmt_expr(s['e']) + ';'
    if k == 'return':
        return pad + 'return' + ((' ' + fmt_expr(s['e'])) if s.get('e') is not None else '') + ';'
    if k == 'break':
        return pad + 'break;'
    if k == 'continue':
        return pad + 'continue;'
    if k == 'empty':
        return pad + ';'
    if k == 'if':
        out = pad + 'if (' + fmt_expr(s['c']) + ') ' + fmt_stmt(s['a'], ind).lstrip()
        if s.get('b') is not None:
            out += ' else ' + fmt_stmt(s['b'], ind).lstrip()
        return out
    if k == 'while':
        return pad + 'while (' + fmt_expr(s['c']) + ') ' + fmt_stmt(s['a'], ind).lstrip()
    if k == 'do':
        return pad + 'do ' + fmt_stmt(s['a'], ind).lstrip() + ' while (' + fmt_expr(s['c']) + ');'
    if k == 'for':
        ini = s.get('init')
        if ini and ini['k'] == 'decl':
            ini_s = '; '.join(fmt_decl_item(ft, nm, arr, init) for (ft, nm, arr, init) in ini['decls'])
        elif ini and ini['k'] == 'expr':
            ini_s = fmt_expr(ini['e'])
        else:
            ini_s = ''
        cond = fmt_expr(s['c']) if s.get('c') else ''
        inc = fmt_expr(s['inc']) if s.get('inc') else ''
        return pad + "for (%s; %s; %s) " % (ini_s, cond, inc) + fmt_stmt(s['a'], ind).lstrip()
    raise ValueError(k)


def parse_function_source(src):
    """Return (prologue_lines, sig_ret, name, params, body_stmts, trailing)."""
    m = re.search(r'\n([^\n]+?)\s+([A-Za-z_]\w*)\s*\(([^)]*)\)\s*\{\s*\n(.*)\n\}\s*(?:\n|$)', src, re.S)
    if not m:
        # one-line body style e.g. existing hand files not mechanical; skip
        m = re.search(r'\n([^\n]+?)\s+([A-Za-z_]\w*)\s*\(([^)]*)\)\s*\{\s*(.*?)\s*\}\s*$', src, re.S)
    if not m:
        raise SyntaxError('signature parse')
    cut = src.find(m.group(0))
    prologue = src[:cut].splitlines()
    if not prologue or not prologue[-1].startswith('\n'):
        pass
    ret = m.group(1).strip()
    name = m.group(2).strip()
    params_str = m.group(3).strip()
    params = []
    if params_str and params_str != 'void':
        # split commas at top level (no nested parens in mechanical params)
        for p in params_str.split(','):
            p = p.strip()
            mm = re.match(r'^(.*?)([A-Za-z_]\w*)$', p)
            if not mm:
                raise SyntaxError('param ' + p)
            ctype = norm_type(mm.group(1))
            params.append((ctype, mm.group(2)))
    body = m.group(4)
    stmts = Parser(tokenize(body)).parse_function_body()
    return prologue, ret, name, params, stmts
