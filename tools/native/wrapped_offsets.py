#!/usr/bin/env python3
"""Finds pointer offsets that wrap at 32 bits on the PSP but not on x64: pointer +, - or [] with an unsigned
32-bit value that comes from a subtraction or negation (also through a local). x64 zero-extends it and
lands 4 GiB off; the fix is an (s32) cast. Needs the clang Python package (.venv/bin/python).

  wrapped_offsets.py [--apply] FILE.c... | LIST.lst
        prints file:line and the offset; --apply inserts the casts
"""
import sys, os, re
from multiprocessing import Pool
import clang.cindex as ci
K=ci.CursorKind; T=ci.TypeKind
ROOT=os.getcwd()
ARGS=['-std=gnu11','-m64','-Iinclude','-w','-D__CLANG_SCAN__']
inc=os.popen('gcc -print-file-name=include').read().strip()
ARGS+=['-isystem',inc]
from ctypes import byref,c_uint,c_void_p
def sp(loc):
    """file name, offset where the token is spelled (a macro argument's own text)."""
    f=ci.c_object_p(); l=c_uint(); c=c_uint(); o=c_uint()
    ci.conf.lib.clang_getSpellingLocation(loc,byref(f),byref(l),byref(c),byref(o))
    return (ci.File(f).name if f else None),o.value,l.value
PASS=(K.UNEXPOSED_EXPR,K.PAREN_EXPR)
def strip(c):
    while c.kind in PASS:
        k=list(c.get_children())
        if len(k)!=1: break
        c=k[0]
    return c
def isu32(t): return t.get_canonical().kind==T.UINT
def isptr(t): return t.get_canonical().kind in (T.POINTER,T.CONSTANTARRAY,T.INCOMPLETEARRAY,T.VARIABLEARRAY)
def binop(c,src):
    a,b=list(c.get_children())
    s=src[sp(a.extent.end)[1]:sp(b.extent.start)[1]].decode('latin1')
    s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
    return a,b,s.strip().strip('()').strip()
def key(c):
    c=strip(c)
    if c.kind in(K.DECL_REF_EXPR,K.MEMBER_REF_EXPR) and c.referenced: return c.referenced.get_usr() or c.spelling
def neg(c,src,taint):
    c=strip(c)
    if c.kind==K.UNARY_OPERATOR:
        s=src[sp(c.extent.start)[1]:sp(c.extent.start)[1]+1]
        return s==b'-' or s==b'~'
    if c.kind==K.CSTYLE_CAST_EXPR:
        kids=[k for k in c.get_children() if k.kind.is_expression()]
        if not kids: return False
        k=kids[-1]
        if strip(k).type.get_canonical().kind in (T.UCHAR,T.USHORT): return False
        if isptr(k.type): return False
        if strip(k).type.get_canonical().get_size()==4 or strip(k).kind==K.INTEGER_LITERAL: return neg(k,src,taint)
        return neg(k,src,taint)
    if c.kind==K.BINARY_OPERATOR:
        a,b,op=binop(c,src)
        if op=='-':
            return not isptr(a.type)
        if op in('+','*','|','<<'): return neg(a,src,taint) or (op!='<<' and neg(b,src,taint))
        return False
    if c.kind==K.CONDITIONAL_OPERATOR:
        k=list(c.get_children()); return any(neg(x,src,taint) for x in k[1:])
    if c.kind==K.INTEGER_LITERAL:
        t=src[sp(c.extent.start)[1]:sp(c.extent.end)[1]].decode('latin1').rstrip('uUlL')
        try: return 0x80000000<=int(t,0)<=0xffffffff
        except ValueError: return False
    k=key(c)
    return k is not None and k in taint
def scan(path):
    src=open(path,'rb').read()
    try: tu=ci.Index.create().parse(path,args=ARGS)
    except Exception as e: return path,[],str(e)
    err=[d.spelling for d in tu.diagnostics if d.severity>=3]
    out=[]
    for fn in tu.cursor.get_children():
        if fn.kind!=K.FUNCTION_DECL or not fn.is_definition() or fn.location.file is None or fn.location.file.name!=path: continue
        nodes=[n for n in fn.walk_preorder()]
        assigns=[]; taint=set()
        for n in nodes:
            if n.location.file is None or n.location.file.name!=path: continue
            if n.kind==K.BINARY_OPERATOR:
                kids=list(n.get_children())
                if len(kids)!=2: continue
                a,b,op=binop(n,src)
                if op=='=': assigns.append((key(a),b))
            elif n.kind==K.COMPOUND_ASSIGNMENT_OPERATOR:
                a,b,op=binop(n,src)
                if op=='-=': taint.add(key(a))
                elif op=='+=': assigns.append((key(a),b))
            elif n.kind==K.UNARY_OPERATOR:
                s=src[sp(n.extent.start)[1]:sp(n.extent.end)[1]]
                if s.startswith(b'--') or s.endswith(b'--'): taint.add(key(list(n.get_children())[0]))
            elif n.kind==K.VAR_DECL:
                k=[x for x in n.get_children() if x.kind.is_expression()]
                if k: assigns.append((n.get_usr() or n.spelling,k[-1]))
        taint.discard(None)
        while True:
            m=len(taint)
            for k,e in assigns:
                if k and k not in taint and neg(e,src,taint): taint.add(k)
            if len(taint)==m: break
        for n in nodes:
            if n.location.file is None or n.location.file.name!=path: continue
            idx=None
            if n.kind==K.ARRAY_SUBSCRIPT_EXPR:
                k=list(n.get_children()); 
                if len(k)==2: idx=k[1]
            elif n.kind==K.BINARY_OPERATOR and isptr(n.type):
                k=list(n.get_children())
                if len(k)==2:
                    a,b,op=binop(n,src)
                    if op in '+-' and op: idx=b if isptr(a.type) else a
            elif n.kind==K.COMPOUND_ASSIGNMENT_OPERATOR and isptr(n.type):
                idx=list(n.get_children())[1]
            if idx is None: continue
            core=strip(idx)
            if not isu32(core.type): continue
            (f1,s1,l1),(f2,e1,_)=sp(core.extent.start),sp(core.extent.end)
            if f1!=path or f2!=path or not s1<e1: continue
            if core.kind==K.CSTYLE_CAST_EXPR and src[s1:e1].startswith(b'(s32)'): continue
            if neg(core,src,taint):
                out.append((s1,e1,l1))
    out=sorted(set(out))
    return path,[(s,e,l,src[s:e].decode('latin1')) for s,e,l in out],err[0] if err else ''
APPLY='--apply' in sys.argv
if __name__=='__main__':
    files=[a for a in sys.argv[1:] if not a.startswith('--')]
    if len(files)==1 and files[0].endswith('.lst'): files=open(files[0]).read().split()
    n=0; bad=0
    with Pool(int(os.environ.get('JOBS','6'))) as p:
        for path,hits,err in p.imap_unordered(scan,files,chunksize=16):
            if err: bad+=1; print('ERR',path,err,file=sys.stderr)
            if not hits: continue
            n+=len(hits)
            if APPLY:
                b=bytearray(open(path,'rb').read())
                for s,e,l,t in sorted(hits,reverse=True):
                    assert not any(s2<=s and e<=e2 and (s2,e2)!=(s,e) for s2,e2,_,_ in hits), path
                    t=bytes(b[s:e]); b[s:e]=b'(s32) '+t if t.decode("latin1").isidentifier() else b'(s32) ('+t+b')'
                open(path,'wb').write(b)
            for s,e,l,t in hits: print(f"{path}:{l}\t{' '.join(t.split())[:150]}")
    print(n,'sites',bad,'parse errors',file=sys.stderr)
