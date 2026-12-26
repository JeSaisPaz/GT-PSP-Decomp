#!/usr/bin/env python3
"""return_paths.py - EBOOT-side return-path classification for C return mismatches.

Scans every function in returns_auto.tsv (direct/possible candidate list), decodes its original
return paths (jr ra incl. delay slot, direct tail j, indirect tail jr t9 and slots), and classifies:
  (a) a value register v0/f0 is written and left untouched to jr ra (strong return), or an
      untouched call result whose callee returns a value;
  (b) ends in a tail call whose function/slot returns something (strong or medium);
  (c) only leftover/dead/unused values (void is right).
"""
import os, re, struct, sys, json, bisect
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
E = (ROOT / 'build/EBOOT.relocated.BIN').read_bytes()
def elf_segments(data):
    phoff = struct.unpack_from('<I', data, 28)[0]
    phent, phnum = struct.unpack_from('<HH', data, 42)
    out = []
    for i in range(phnum):
        p = struct.unpack_from('<8I', data, phoff + i * phent)
        if p[0] == 1 and p[4]: out.append((p[2], p[1], p[4], p[6]))
    return out
SEGS = elf_segments(E)
def rd(va, n):
    for v, o, sz, fl in SEGS:
        if v <= va and va + n <= v + sz: return E[o+va-v:o+va-v+n]
    return b''
def w32(va):
    b = rd(va, 4); return struct.unpack('<I', b)[0] if len(b)==4 else 0
FSIZE = {}
for line in (ROOT/'decomp/functions.jsonl').open():
    r=json.loads(line); FSIZE[int(r['addr'],16)] = r['size']
MANIFEST={}
_manifest = Path(os.environ['GT_MANIFEST']) if os.environ.get('GT_MANIFEST') else ROOT/'config/link_manifest.tsv'
for line in _manifest.open():
    if line.startswith('#') or not line.strip(): continue
    p=line.rstrip('\n').split('\t')
    if len(p)>=2: MANIFEST[int(p[0],16)] = p[1]
ADDRS=sorted(set(FSIZE)|set(MANIFEST)); ASET=set(ADDRS)
for i,a in enumerate(ADDRS):
    if a not in FSIZE:
        n=ADDRS[i+1] if i+1<len(ADDRS) else 0x4d8488
        FSIZE[a]=max(4,n-a)

# ---- C return type parsing (same rules as return_audit.py)
def strip_c(src):
    src = re.sub(r'/\*.*?\*/', lambda m:'\n'*m.group(0).count('\n'), src, flags=re.S)
    src = re.sub(r'//[^\n]*', '', src)
    src = re.sub(r'"(?:\\.|[^"\\])*"', lambda m:'""', src)
    return src
def top_defs(src):
    txt = re.sub(r'^[ \t]*#[^\n]*', '', src, flags=re.M)
    out=[]; n=len(txt)
    pat = re.compile(r'([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*\{', re.M)
    for m in pat.finditer(txt):
        depth = txt.count('{',0,m.start())-txt.count('}',0,m.start())
        if depth!=0: continue
        ret=m.group(1).strip(); name=m.group(2)
        if ret in ('if','for','while','switch','else','do'): continue
        d=1;p=m.end()
        while p<n and d:
            c=txt[p]
            if c=='{': d+=1
            elif c=='}': d-=1
            p+=1
        out.append((ret,name,m.end(),p-1,m.group(0)))
    return out
def classify_cret(t):
    t=re.sub(r'\b(const|volatile|static|inline|extern|register)\b','',t).strip()
    if t=='void': return 'void',0
    if '*' in t: return 'ptr',32
    low=re.sub(r'\s+',' ',t).strip().lower()
    if re.search(r'\b(float|double)\b',low): return ('f64' if 'double' in low else 'f32'),(64 if 'double' in low else 32)
    if re.search(r'\b(u?int64_t|uint64|int64|long\s+long|unsigned\s+long\s+long|u64|s64)\b',low): return 'u64',64
    if re.search(r'\b(u?int8_t|uint8|int8|u8|s8|char|bool|_Bool)\b',low): return 'u8',8
    if re.search(r'\b(u?int16_t|uint16|int16|u16|s16|short)\b',low): return 'u16',16
    if re.search(r'\b(u?int32_t|uint32|int32|u32|s32|int|unsigned|long|size_t|intptr_t)\b',low): return 'u32',32
    return 'unknown',0
C_CACHE={}
def c_kind(addr):
    if addr in C_CACHE: return C_CACHE[addr]
    path=MANIFEST.get(addr)
    if not path: C_CACHE[addr]=('unknown',0,None,None); return C_CACHE[addr]
    fp=ROOT/path
    try: raw=fp.read_text(errors='replace')
    except OSError:
        C_CACHE[addr]=('unknown',0,None,None); return C_CACHE[addr]
    src=strip_c(raw); defs=top_defs(src)
    hx='%08x'%addr
    cand=[d for d in defs if hx in d[1].lower()]
    if not cand:
        if len(defs)==1: cand=defs
        else:
            bn=fp.stem.lower(); cand=[d for d in defs if d[1].lower() in bn or bn in d[1].lower()] or ([defs[-1]] if defs else [])
    if not cand:
        C_CACHE[addr]=('unknown',0,None,None); return C_CACHE[addr]
    ret,name,bs,be,sig=cand[0]; ck,cw=classify_cret(ret)
    C_CACHE[addr]=(ck,cw,ret.strip(),str(path))
    return C_CACHE[addr]
def kind_returns_v0(ck): return ck in ('u32','u64','ptr','u8','u16')
def kind_returns_f0(ck): return ck in ('f32','f64')

# ---- instruction access (v0/v1/f0)
G0,G1=1<<2,1<<3; F0=1<<0
def acc(w):
    op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; rd_=(w>>11)&31; sa=(w>>6)&31; fn=w&63
    rg=wg=rf=wf=0
    if op==0:
        if fn in (0,2): rg|=1<<rt; wg|=1<<rd_
        elif fn in (3,4,6,7): rg|=(1<<rs)|(1<<rt); wg|=1<<rd_
        elif fn==8: rg|=1<<rs
        elif fn==9: rg|=1<<rs; wg|=1<<rd_
        elif fn in (0xa,0xb): rg|=(1<<rs)|(1<<rt); wg|=1<<rd_
        elif fn in (0x10,0x12): wg|=1<<rd_
        elif fn in (0x11,0x13): rg|=1<<rs
        elif fn in (0x16,0x17): rg|=1<<rs; wg|=1<<rd_
        elif fn in (0x18,0x19,0x1a,0x1b): rg|=(1<<rs)|(1<<rt)
        elif fn in (0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x2a,0x2b,0x2c,0x2d):
            rg|=(1<<rs)|(1<<rt); wg|=1<<rd_
        elif fn in (0x30,0x31,0x32,0x33,0x34,0x36): rg|=(1<<rs)|(1<<rt)
    elif op in (2,3): pass
    elif op==1:
        rg|=1<<rs
        if rt in (16,17): wg|=1<<31
    elif op in (4,5): rg|=(1<<rs)|(1<<rt)
    elif op in (6,7): rg|=1<<rs
    elif op in (8,9,0xa,0xb,0xc,0xd,0xe): rg|=1<<rs; wg|=1<<rt
    elif op==0xf: wg|=1<<rt
    elif op==0x1f:
        if rs==0: rg|=1<<rt; wg|=1<<rd_
        elif fn==4: rg|=(1<<rs)|(1<<rt); wg|=1<<rt
        else: rg|=1<<rs; wg|=1<<rt
    elif op==0x30: rg|=1<<rs; wg|=1<<rt
    elif op==0x38: rg|=(1<<rs)|(1<<rt); wg|=1<<rt
    elif op==0x12: pass
    elif op in (0x32,0x33,0x34,0x36,0x3a,0x3b,0x3c,0x3e): rg|=1<<rs
    elif op==0x10:
        if rs in (0,2): wg|=1<<rt
        else: rg|=1<<rt
    elif op==0x11:
        if rs in (0,2):
            if rs==0: rf|=1<<rd_
            wg|=1<<rt
        elif rs in (4,6):
            rg|=1<<rt
            if rs==4: wf|=1<<rd_
        elif rs==8: pass
        else:
            fs,ft,fd=rd_,rt,sa
            if fn>=0x30: rf|=(1<<fs)|(1<<ft)
            elif fn in (4,5,6,7,8,9,10,11,12,13,14,15,0x20,0x21,0x24,0x25): rf|=1<<fs; wf|=1<<fd
            else: rf|=(1<<fs)|(1<<ft); wf|=1<<fd
    elif op in (0x20,0x21,0x22,0x23,0x24,0x25,0x26): rg|=1<<rs; wg|=1<<rt
    elif op in (0x28,0x29,0x2a,0x2b,0x2e): rg|=(1<<rs)|(1<<rt)
    elif op==0x31: rg|=1<<rs; wf|=1<<rt
    elif op==0x39: rg|=1<<rs; rf|=1<<rt
    elif op==0x35: rg|=1<<rs; wf|=1<<rt
    elif op==0x3d: rg|=1<<rs; rf|=1<<rt
    elif op==0x2f: rg|=1<<rs
    else: rg|=(1<<rs)|(1<<rt)
    return rg,wg,rf,wf
def retvy(w):
    rg,wg,rf,wf=acc(w)
    r=(1 if rg&G0 else 0)|(2 if rg&G1 else 0)|(4 if rf&F0 else 0)
    wr=(1 if wg&G0 else 0)|(2 if wg&G1 else 0)|(4 if wf&F0 else 0)
    return r,wr
def is_branch(w):
    op=w>>26; rs=(w>>21)&31
    return op in (4,5,6,7) or op==1 or (op==0x11 and rs==8) or op in (0x14,0x15,0x16,0x17)
def is_j(w): return (w>>26)==2
def is_jal(w): return (w>>26)==3
def is_jr(w): return (w>>26)==0 and (w&63)==8
def is_jalr(w): return (w>>26)==0 and (w&63)==9
def jtarget(a,w): return ((a+4)&0xf0000000)|((w&0x3ffffff)<<2)
def btarget(a,w):
    off=w&0xffff
    if off&0x8000: off-=0x10000
    return (a+4+off*4)&0xffffffff
def call_target(a,w): return ((a+4)&0xf0000000)|((w&0x3ffffff)<<2)

# backtrace target register to lw slot offset for indirect call/tail
def back_slot(code, idx, reg):
    # scan previous up to 8 instructions; handle move/or/addu copy and addiu
    for j in range(idx-1, max(-1, idx-9), -1):
        pw=struct.unpack_from('<I',code,j*4)[0]; pop=pw>>26
        rs=(pw>>21)&31; rt=(pw>>16)&31; rd_=(pw>>11)&31; fn=pw&63
        # does this instruction write reg?
        writes=None
        if pop==0 and fn in (0,2,3,4,6,7,0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f):
            if rd_==reg:
                if fn in (0x20,0x21,0x22,0x23): # add/add/sub: copy if one src zero
                    if rs==0: writes=rt
                    elif rt==0: writes=rs
                elif fn in (0x24,0x25): # and/or copy
                    if rs==0: writes=rt
                    elif rt==0: writes=rs
                else: return None
        elif pop==0xf and rt==reg: return None
        elif pop==0x23 and rt==reg:
            # load into reg -> memory offset (before treating loads as unknown writers)
            imm=pw&0xffff
            if imm&0x8000: imm-=0x10000
            if imm>=0 and imm%4==0: return imm//4
            return None
        elif pop in (0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x30):
            if rt==reg: return None
        elif pop in (8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x11,0x10,0x1f,0x32,0x36,0x3a,0x3e):
            if rt==reg: return None
        if writes is not None:
            if writes==0: return None
            reg=writes; continue
        # call / branch stops
        if pop in (1,2,3,4,5,6,7) or (pop==0 and fn in (8,9)): return None
    return None

# table slots from data segment runs of >=2 function pointers
table_slots={}
for v,o,sz,fl in SEGS:
    data=E[o:o+sz-(sz%4)]; nw=len(data)//4; i=0
    while i<nw:
        val=struct.unpack_from('<I',data,i*4)[0]
        if val in ASET and val!=0:
            j=i
            while j<nw:
                vv=struct.unpack_from('<I',data,j*4)[0]
                if vv in ASET and vv!=0: j+=1
                else: break
            if j-i>=2:
                for k in range(i,j):
                    fa=struct.unpack_from('<I',data,k*4)[0]
                    table_slots.setdefault(fa,[]).append((v+i*4,k-i))
            i=j
        else: i+=1
# slot index -> every function pointer found at that slot offset in any table run
SLOT_BY_SLOT={}
for fa,ents in table_slots.items():
    for base,si in ents:
        SLOT_BY_SLOT.setdefault(si,set()).add(fa)
SLOT_BY_SLOT={si:sorted(fs) for si,fs in SLOT_BY_SLOT.items()}

# ---- decode return paths of one function
# state per reg: ('N',), ('D',cat), ('C',kind,detail,used)
# kind 'd' direct target, 'i' indirect slot, 'u' unknown
# Reading a register leaves its value in place; only a write replaces the state.
def analyze_paths(addr, end):
    code=rd(addr,max(0,end-addr))
    if len(code)<4: return [], False
    n=len(code)//4
    def mk_state(): return (('N',),('N',))
    # stack entries (pc, sv0, sf0)
    todo=[(addr,)+mk_state()]; seen=set(); terms=[]; steps=0
    def wcat(w, st):
        op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; fn=w&63
        if op==0xf: return 'addr'
        if op in (0xa,0xb): return 'cmp'
        if op in (8,9,0xc,0xd,0xe):
            if op==9 and rs==0: return 'const'
            if st[0]=='D' and st[1]=='addr' and rs==2: return 'addr'
            if st[0]=='D' and st[1]=='cmp': return 'cmp'
            return 'arith'
        if op==0:
            if fn in (0x2a,0x2b): return 'cmp'
            if fn in (0,2,3,4,6,7): return 'arith'
        if op in (0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x30,0x31): return 'load'
        if op==0x11: return 'float'
        return 'arith'
    def step_reg(st, wr, rd, cat='arith'):
        if wr: return ('D',cat)
        return st
    while todo and steps<3000:
        pc,sv0,sf0=todo.pop()
        local_seen=0
        while True:
            steps+=1
            if steps>6000 or local_seen>2000: break
            if not (addr <= pc < end) or pc in ASET and pc!=addr:
                terms.append(('outside',pc,sv0,sf0)); break
            idx=(pc-addr)//4
            if idx<0 or idx>=n: break
            key=(pc,sv0,sf0)
            if key in seen: break
            seen.add(key); local_seen+=1
            w=struct.unpack_from('<I',code,idx*4)[0]
            op=w>>26; fn=w&63; rs=(w>>21)&31; rt=(w>>16)&31; rd_=(w>>11)&31
            r,wr=retvy(w)
            rv0=1 if r&1 else 0; rv1=1 if r&2 else 0; rf0=1 if r&4 else 0
            wv0=1 if wr&1 else 0; wf0=1 if wr&4 else 0
            delay = struct.unpack_from('<I',code,(idx+1)*4)[0] if idx+1<n else 0
            # helper apply plain instruction to states
            def plain(sv0,sf0,dw):
                dr,dwr=retvy(dw); dr0=1 if dr&1 else 0; drf=1 if dr&4 else 0
                wr0=1 if dwr&1 else 0; wrf=1 if dwr&4 else 0
                cat=wcat(dw,sv0); ns0=step_reg(sv0,wr0,dr0,cat); nsf=step_reg(sf0,wrf,drf,cat)
                return ns0,nsf
            if is_jal(w):
                t=call_target(pc,w)
                sv0,sf0=plain(sv0,sf0,delay)
                ck=('C','d',t,False)
                sv0=ck; sf0=ck
                pc+=8; continue
            if is_jalr(w):
                slot=back_slot(code,idx,rs)
                sv0,sf0=plain(sv0,sf0,delay)
                ck=('C','i',slot,False) if slot is not None else ('C','u',None,False)
                sv0=ck; sf0=ck
                pc+=8; continue
            if is_jr(w):
                sv0,sf0=plain(sv0,sf0,delay)
                if rs==31:
                    terms.append(('ret',pc,sv0,sf0)); break
                # indirect tail call
                slot=back_slot(code,idx,rs)
                if rs==25 or slot is not None:
                    terms.append(('tail_slot' if slot is not None else 'tail_unknown',pc,slot,sv0,sf0)); break
                else:
                    terms.append(('tail_unknown',pc,None,sv0,sf0)); break
            if is_j(w):
                sv0,sf0=plain(sv0,sf0,delay)
                t=jtarget(pc,w)
                if addr <= t < end and t != addr:
                    pc=t; continue
                terms.append(('tail_direct',t,sv0,sf0)); break
            if is_branch(w):
                sv0,sf0=plain(sv0,sf0,w)
                likely = (op in (0x14,0x15,0x16,0x17)) or (op==1 and rt in (2,3,18,19)) or (op==0x11 and rs==8 and rt in (2,3))
                if likely:
                    # delay slot executes only on the taken path
                    d0,df=plain(sv0,sf0,delay)
                    t=btarget(pc,w)
                    if addr <= t < end and t != addr:
                        todo.append((t,d0,df))
                    else:
                        terms.append(('tail_direct',t,d0,df))
                    pc+=8; continue     # fallthrough: delay skipped, state keeps branch-read updates
                else:
                    sv0,sf0=plain(sv0,sf0,delay)
                    t=btarget(pc,w)
                    if addr <= t < end and t != addr:
                        todo.append((t,sv0,sf0))
                    else:
                        terms.append(('tail_direct',t,sv0,sf0))
                    pc+=8; continue
            if op==1 and rt in (16,17):
                sv0,sf0=plain(sv0,sf0,w)
                sv0,sf0=plain(sv0,sf0,delay)
                t=btarget(pc,w)
                if addr<=t<end: todo.append((t,sv0,sf0))
                pc+=8; continue
            if op==0 and fn==0xc: # syscall
                sv0,sf0=plain(sv0,sf0,delay)
                terms.append(('noreturn',pc,sv0,sf0)); break
            if op==0 and fn==0xd: # break
                terms.append(('trap',pc,None,None)); break
            # plain instruction
            cat=wcat(w,sv0); sv0=step_reg(sv0,wv0,rv0,cat); sf0=step_reg(sf0,wf0,rf0,cat)
            pc+=4
            if pc in ASET and pc!=addr:
                terms.append(('outside',pc,sv0,sf0)); break
    return terms, True

# ---- scope: returns_auto by default, or a list file given on the command line
import sys
scope_list=ROOT/'work/lanes/divisions/returns_auto.tsv'
OUT=ROOT/'work/lanes/divisions25/return_paths.tsv'
if len(sys.argv)>1:
    scope_list=Path(sys.argv[1])
    if len(sys.argv)>2: OUT=Path(sys.argv[2])
scope_addr=set()
for l in scope_list.open():
    if l.startswith('#') or not l.strip(): continue
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('0x'): scope_addr.add(int(p[0],16))

# pre-analyze scope plus every direct callee/tail target, so a callee's real return path
# comes from the bytes and not from its (possibly void or wrong) C declaration
TERMS={}
todo=sorted(scope_addr); queued=set(todo)
while todo:
    a=todo.pop()
    end=a+FSIZE.get(a,4)
    try: terms,ok=analyze_paths(a,end)
    except Exception as e: terms=[]; ok=False
    TERMS[a]=terms
    for t in terms:
        tg=[]
        if t[0]=='ret':
            for st in (t[2],t[3]):
                if st[0]=='C' and st[1]=='d': tg.append(st[2])
        elif t[0]=='tail_direct': tg.append(t[1])
        for x in tg:
            if x in ASET and x not in queued:
                queued.add(x); todo.append(x)

# orig_v0/f0: functions whose original leaves a value in v0/f0 on at least one path
# (direct write, call result, or tail call); fixed point over the bytes
orig_v0=set(); orig_f0=set()
def callee_kind(target, reg, ov0, ovf):
    ck,_,_,_=c_kind(target)
    if target in TERMS:
        return (target in ov0) if reg=='v0' else (target in ovf)
    return kind_returns_v0(ck) if reg=='v0' else kind_returns_f0(ck)
def reg_class(st, reg, ov0, ovf):
    """(kind, strong) with kind in 'val','med','c'; reading did not destroy a value."""
    if st[0]=='D': return 'val', True
    if st[0]=='C' and not st[3]:
        _,kind,detail,_=st
        if kind=='d':
            return ('val', True) if callee_kind(detail, reg, ov0, ovf) else ('c', False)
        if kind=='i' and detail is not None:
            funcs=slot_funcs(detail)
            if funcs:
                known=any(callee_kind(fa, reg, ov0, ovf) for fa in funcs)
                return ('med', True) if known else ('c', False)
    return 'c', False
def slot_funcs(slot):
    if slot is None: return []
    return SLOT_BY_SLOT.get(slot,[])
def path_eval(a,terms,ov0,ovf):
    """Per-path return register verdicts; mixed0/mixedf mark paths that disagree."""
    sa0=saf=ma0=maf=False; b0=bf=bm=False; trap=False
    nval0=nmed0=nc0=nvalf=nmedf=ncf=0; n_paths=0
    for t in terms:
        typ=t[0]
        if typ=='ret':
            _,pc,sv0,sf0=t; n_paths+=1
            for reg,st in (('v0',sv0),('f0',sf0)):
                k,strong=reg_class(st,reg,ov0,ovf)
                if k=='val':
                    if reg=='v0': sa0=True; nval0+=1
                    else: saf=True; nvalf+=1
                elif k=='med':
                    if reg=='v0': ma0=True; nmed0+=1
                    else: maf=True; nmedf+=1
                else:
                    if reg=='v0': nc0+=1
                    else: ncf+=1
        elif typ=='tail_direct':
            _,target,sv0,sf0=t; n_paths+=1
            k0=callee_kind(target,'v0',ov0,ovf); kf=callee_kind(target,'f0',ov0,ovf)
            if k0: b0=True; nval0+=1
            else: nc0+=1
            if kf: bf=True; nvalf+=1
            else: ncf+=1
        elif typ=='tail_slot':
            _,pc,slot,sv0,sf0=t; n_paths+=1
            funcs=slot_funcs(slot)
            if funcs:
                k0=any(callee_kind(fa,'v0',ov0,ovf) for fa in funcs)
                kf=any(callee_kind(fa,'f0',ov0,ovf) for fa in funcs)
                if k0: b0=True; nval0+=1
                else: nc0+=1
                if kf: bf=True; nvalf+=1
                else: ncf+=1
            else:
                bm=True; nc0+=1; ncf+=1
        elif typ=='tail_unknown':
            bm=True; nc0+=1; ncf+=1
        elif typ in ('trap','noreturn','outside'):
            trap=True
    c = nc0>0 or ncf>0 or bm
    mixed0 = nval0+nmed0>0 and nc0>0
    mixedf = nvalf+nmedf>0 and ncf>0
    return dict(a0=sa0,af=saf,ma0=ma0,maf=maf,bs=bool(b0 or bf),b0=b0,bf=bf,
                bm=bm,c=c,trap=trap,mixed0=mixed0,mixedf=mixedf,
                n_paths=n_paths,v0_val=nval0+nmed0,v0_c=nc0,f0_val=nvalf+nmedf,f0_c=ncf)

# fixed point for orig returns; a tail call also forwards its callee's return register
changed=True; it=0
while changed and it<20:
    changed=False; it+=1
    for a in TERMS:
        ev=path_eval(a,TERMS[a],orig_v0,orig_f0)
        if (ev['a0'] or ev['ma0'] or ev['b0']) and a not in orig_v0:
            orig_v0.add(a); changed=True
        if (ev['af'] or ev['maf'] or ev['bf']) and a not in orig_f0:
            orig_f0.add(a); changed=True

# classify each scope function and write TSV
rows=[]
for a in sorted(scope_addr):
    ev=path_eval(a,TERMS[a],orig_v0,orig_f0)
    ck,cw,cret,cfile=c_kind(a)
    cls=[]
    if ev['a0'] or ev['af']: cls.append('a_strong')
    if ev['ma0'] or ev['maf']: cls.append('a_medium')
    if ev['bs']: cls.append('b_strong')
    if ev['bm']: cls.append('b_medium')
    if not cls:
        cls=['c']
    # C mismatch category: a C kind that disagrees with a return register the bytes can
    # leave populated is a candidate; the caller-use mask then decides whether it is real.
    creason=''
    v0_val=ev['a0'] or ev['ma0'] or ev['b0']
    f0_val=ev['af'] or ev['maf'] or ev['bf']
    if ck=='void':
        if v0_val or f0_val: creason='void_C'
    elif ck in ('f32','f64'):
        if v0_val:
            creason='float_C_but_v0_return'
    elif ck in ('u32','s32','ptr','u8','u16','u64','s64'):
        if f0_val:
            creason='int_C_but_f0_return'
    if not creason and ck in ('u8','u16'):
        creason=f'narrow_{ck}'
    rows.append((a,ck,cw,cret,','.join(cls),creason,str(Path(cfile).relative_to(ROOT) if cfile and cfile.startswith(str(ROOT)) else (cfile or '')),ev))

OUT.parent.mkdir(parents=True,exist_ok=True)
with OUT.open('w') as f:
    f.write('# addr\tC_type\tC_width\tC_decl\tclasses\tC_mismatch\tfile\tevidence\n')
    for a,ck,cw,cret,cls,cr,fp,ev in rows:
        f.write(f'{a:#010x}\t{ck}\t{cw}\t{cret}\t{cls}\t{cr}\t{fp}\t{ev}\n')
from collections import Counter
print('scope',len(scope_addr),'analyzed',len(TERMS),'orig_v0',len(orig_v0),'orig_f0',len(orig_f0))
print('classes',Counter(c for r in rows for c in r[4].split(',')))
print('void_C',sum(1 for r in rows if r[5]=='void_C'),Counter(r[4] for r in rows if r[5]=='void_C'))
print('other',Counter(r[5] for r in rows if r[5] and r[5]!='void_C'))
excl=Counter(); void_excl=Counter()
for r in rows:
    cls=r[4].split(','); a=any(x.startswith('a_') for x in cls); b=any(x.startswith('b_') for x in cls); k='a' if a else ('b' if b else 'c'); excl[k]+=1
    if r[1]=='void': void_excl[k]+=1
print('EXCLUSIVE',dict(excl),'VOID_EXCLUSIVE',dict(void_excl))
for a in (0x3a1eec,0xca734,0xca770,0xca7b0,0xb03a8):
    r=next((x for x in rows if x[0]==a),None)
    print('SELF',hex(a),r and (r[1],r[2],r[4],r[5],r[6]))
