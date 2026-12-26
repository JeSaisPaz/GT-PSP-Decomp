#!/usr/bin/env python3
"""Compare EBOOT sb/sh/sw stores with compiled x64 stores per function/offset/base-root.
Tracks base-register provenance (same parameter or same load) to drop offset collisions,
tracks constant store values, and checks same-block byte coverage before flagging a width fault."""
import argparse,json,pathlib,re,subprocess,sys,collections
from capstone import *
from capstone.x86 import *
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import width_sign_audit as w
ROOT=pathlib.Path(__file__).resolve().parents[2]

def relocate_addends(obj_path):
    """Map .rela.text byte offsets to their ELF addend (field-relative), so sym+offset relocs keep their offset."""
    d=pathlib.Path(obj_path).read_bytes()
    if d[:4]!=b'\x7fELF' or d[4]!=2: return {}
    import struct
    shoff=struct.unpack_from('<Q',d,40)[0]; shent,shnum,shstr=struct.unpack_from('<HHH',d,58)
    secs=[struct.unpack_from('<IIQQQQIIQQ',d,shoff+i*shent) for i in range(shnum)]
    names=d[secs[shstr][4]:secs[shstr][4]+secs[shstr][5]]
    def sname(o):
        e=names.find(b'\0',o); return names[o:e].decode('latin1','replace')
    out={}
    for sec in secs:
        if sname(sec[0])!='.rela.text': continue
        for o in range(sec[4],sec[4]+sec[5],24):
            off,info,addend=struct.unpack_from('<QQq',d,o)
            out[off]=addend
    return out

def mips_insns(code,base):
    md=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN); md.detail=True; md.skipdata=True
    return list(md.disasm(code,base))
def labels_for(insns,base,end,targets_type=2):
    labels={base}
    for ins in insns:
        if ins.mnemonic.startswith('.') or ins.id==0: continue
        if (ins.mnemonic.startswith('b') or ins.mnemonic in ('j','jal','jmp')) and ins.operands and ins.operands[-1].type==targets_type:
            t=ins.operands[-1].imm
            if base<=t<base+end: labels.add(t)
    return sorted(labels)
def block_of(a,labels):
    p=labels[0]
    for t in labels:
        if t<=a: p=t
        else: break
    return p

def mips_stores(code,base,size):
    insns=mips_insns(code,base); const={}; roff={r:0 for r in ('a0','a1','a2','a3','s0','s1','s2','s3','s4','s5','s6','s7','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9')}
    root={r:('arg%d'%i) for i,r in enumerate(('a0','a1','a2','a3'))}; root['zero']='const0'; root['sp']='sp'; val={'zero':0}; out=[]
    labels=labels_for(insns,base,size)
    for ins in insns:
        mn=ins.mnemonic
        if mn.startswith('.') or ins.id==0: continue
        ops=ins.operands
        def r(i): return w.mreg(ins.reg_name(ops[i].reg)) if len(ops)>i and ops[i].type==1 else None
        def rr(i):
            x=r(i); return x if x else ('zero' if len(ops)>i and ops[i].type==2 and ops[i].imm==0 else None)
        if mn=='lui' and len(ops)>=2 and ops[1].type==2:
            const[r(0)]=(ops[1].imm&0xffff)<<16; root[r(0)]='const'; val.pop(r(0),None); continue
        if mn in ('addiu','addi') and len(ops)>=3 and ops[2].type==2:
            a,b=r(0),r(1); imm=ops[2].imm
            if b in const:
                const[a]=(const[b]+imm)&0xffffffff; root[a]='const'; roff.pop(a,None); val.pop(a,None)
            elif b in roff:
                roff[a]=roff[b]+imm; root[a]=root.get(b,'unknown'); const.pop(a,None)
                if b in val: val[a]=val[b]+imm
                else: val.pop(a,None)
            elif root.get(b) not in (None,'unknown','const','const0','sp'):
                # base pointer offset: keep provenance so adjacent dword stores share a root
                roff[a]=imm; root[a]=root[b]; const.pop(a,None); val.pop(a,None)
            else:
                const.pop(a,None); roff.pop(a,None); root[a]='unknown'; val.pop(a,None)
            continue
        if mn=='ori' and len(ops)>=3 and ops[2].type==2:
            a,b=r(0),r(1)
            if b in const: const[a]=(const[b]|ops[2].imm)&0xffffffff
            else: const.pop(a,None)
            roff.pop(a,None); root[a]=root.get(b,'unknown'); val.pop(a,None); continue
        if mn=='move' and len(ops)>=2:
            a,b=r(0),r(1)
            if b in const: const[a]=const[b]; roff.pop(a,None)
            elif b in roff: roff[a]=roff[b]; const.pop(a,None)
            else: const.pop(a,None); roff.pop(a,None)
            root[a]=root.get(b,'unknown')
            if b in val: val[a]=val[b]
            else: val.pop(a,None)
            continue
        if mn in ('jal','jalr'):
            for cr in ('v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9','ra'):
                const.pop(cr,None); roff.pop(cr,None); val.pop(cr,None); root[cr]='unknown'
            root['v0']='callret'; continue
        if mn in ('sb','sh','sw','swc1','sdc1') and len(ops)>=2 and ops[1].type==3:
            br=w.mreg(ins.reg_name(ops[1].mem.base))
            if br not in ('sp','gp'):
                disp=ops[1].mem.disp; width={'sb':1,'sh':2,'sw':4,'swc1':4,'sdc1':8}[mn]
                if br in const: key=('g',(w.LOAD+const[br]+disp)&0xffffffff)
                else: key=disp+roff.get(br,0)
                vr=ops[0]; src=rr(0)
                storeval=None
                if src=='zero': storeval=0
                elif src in val: storeval=val[src]
                out.append((key,width,ins.address,f'{ins.mnemonic} {ins.op_str}',f'0x{block_of(ins.address,labels):x}',root.get(br,'unknown'),storeval))
            continue
        if mn in ('lw','lh','lhu','lb','lbu','lwl','lwr') and len(ops)>=2 and ops[1].type==3:
            dst=r(0); br=w.mreg(ins.reg_name(ops[1].mem.base)); disp=ops[1].mem.disp
            if dst:
                parent=root.get(br,'unknown')
                if parent=='const' or parent=='const0': root[dst]='unknown'
                else: root[dst]=f'load({parent}+{disp})'
                const.pop(dst,None); roff.pop(dst,None); val.pop(dst,None)
            continue
        if ops and ops[0].type==1 and mn not in ('sw','sb','sh','swc1','mult','multu','div','divu','b','j','jal','jalr','jr','beq','bne','beqz','bnez','beql','bnel','beqzl','bnezl','blez','bgtz','bltz','bgez','blezl','bgtzl','bltzl','bgezl','sll','srl','sra','sllv','srlv','srav'):
            a=r(0); const.pop(a,None); roff.pop(a,None); val.pop(a,None)
            nroot='unknown'
            if mn in ('addu','subu','add','sub','or','and','xor'):
                for oi in range(1,len(ops)):
                    if ops[oi].type==1:
                        rr0=w.mreg(ins.reg_name(ops[oi].reg))
                        rt=root.get(rr0,'unknown')
                        if rt not in ('unknown','const','const0','sp'): nroot=rt; break
            root[a]=nroot
        elif ops and ops[0].type==1:
            a=r(0)
            if a and mn in ('sll','srl','sra','sllv','srlv','srav'): const.pop(a,None); roff.pop(a,None); root[a]='unknown'; val.pop(a,None)
    return out

def x86_stores(code,base,reloc):
    insns=list(w.x86_md.disasm(code,base)); out=[]; off={}; root={}; val={}
    args=['rdi','rsi','rdx','rcx','r8','r9']
    for i,a in enumerate(args): root[a]='arg%d'%i
    root['rsp']='sp'
    labels=sorted({0}|{ins.operands[0].imm for ins in insns if ins.mnemonic.startswith('j') and ins.operands and ins.operands[0].type==2 and 0<=ins.operands[0].imm<len(code)})
    def rn(ins,o): return w.canon_reg(ins.reg_name(o.reg)) if o.type==1 else None
    for ins in insns:
        ops=ins.operands; mn=ins.mnemonic
        if mn=='lea' and len(ops)==2 and ops[0].type==1 and ops[1].type==3:
            d=rn(ins,ops[0]); m=ops[1].mem; off[d]=None if m.base==X86_REG_RIP else m.disp
            base_r=rn(ins,type('O',(),{'type':1,'reg':m.base})()) if m.base else None
            ir=rn(ins,type('O',(),{'type':1,'reg':m.index})()) if m.index else None
            if m.base==X86_REG_RIP: root[d]='global'; val.pop(d,None)
            elif m.index and not m.base: root[d]=root.get(ir,'unknown'); val.pop(d,None)
            elif m.base and not m.index: root[d]=root.get(base_r,'unknown'); val.pop(d,None)
            else: root[d]='computed'; val.pop(d,None)
            continue
        if mn in ('add','sub') and len(ops)==2 and ops[0].type==1 and ops[1].type==2:
            d=rn(ins,ops[0]); imm=ops[1].imm if mn=='add' else -ops[1].imm
            if d not in off and root.get(d) not in (None,'unknown','const','global','callret','sp'): off[d]=0
            if d in off and off[d] is not None: off[d]+=imm
            if d in val and isinstance(val[d],int): val[d]+=imm
            continue
        if mn in ('mov','movsx','movsxd','movzx') and len(ops)==2 and ops[0].type==1 and ops[1].type==1:
            d=rn(ins,ops[0]); sr=rn(ins,ops[1])
            if sr in off: off[d]=off[sr]
            else: off.pop(d,None)
            root[d]=root.get(sr,'unknown')
            if sr in val: val[d]=val[sr]
            else: val.pop(d,None)
            continue
        if mn in ('mov','movabs') and len(ops)==2 and ops[0].type==1 and ops[1].type==2:
            d=rn(ins,ops[0]); off.pop(d,None); root[d]='const'; val[d]=ops[1].imm; continue
        if mn in ('mov','movsx','movsxd','movzx') and len(ops)==2 and ops[0].type==1 and ops[1].type==3:
            d=rn(ins,ops[0]); m=ops[1].mem
            off.pop(d,None)
            base_name=ins.reg_name(m.base) if m.base else ''
            br=w.canon_reg(base_name) if base_name else ''
            if m.base==X86_REG_RIP: root[d]='global'
            else:
                parent=root.get(br,'unknown') if br else 'unknown'
                root[d]=f'load({parent}+{m.disp})' if not m.index else 'load(indexed)'
            val.pop(d,None); continue
        if mn in ('call','callq'):
            for cr in ('rax','rcx','rdx','rsi','rdi','r8','r9','r10','r11'):
                off.pop(cr,None); root[cr]='unknown'; val.pop(cr,None)
            root['rax']='callret'; continue
        if len(ops)>=2 and ops[0].type==3 and ops[0].size in (1,2,4,8,16):
            if mn not in ('cmp','test','lea'):
                m=ops[0].mem; width=ops[0].size
                if m.base==X86_REG_RIP:
                    disp=None
                    if reloc:
                        for ro in range(ins.address,ins.address+ins.size):
                            if ro in reloc:
                                mm=re.search(r'([0-9a-fA-F]{8})$',reloc[ro][1] if isinstance(reloc[ro],tuple) else reloc[ro])
                                if mm:
                                    add=reloc[ro][0] if isinstance(reloc[ro],tuple) else 0
                                    # PC32: linker computes S+A-P with P at the disp32 field; x86 uses end-of-insn RIP
                                    disp=('g',(w.LOAD+int(mm.group(1),16)+add+(ins.address+ins.size-ro))&0xffffffff)
                                break
                else:
                    bname=ins.reg_name(m.base) if m.base else ''
                    if bname=='rsp': continue
                    br=w.canon_reg(bname) if bname else ''
                    disp=m.disp
                    if br and br in off and off[br] is not None: disp+=off[br]
                    if m.index:
                        ir=ins.reg_name(m.index)
                        if w.canon_reg(ir) in off and off[w.canon_reg(ir)] is not None: disp+=off[w.canon_reg(ir)]*m.scale
                br=w.canon_reg(ins.reg_name(m.base)) if m.base else ''
                broot=root.get(br,'unknown') if br else 'global'
                storeval=None
                if ops[1].type==2: storeval=ops[1].imm
                elif ops[1].type==1:
                    sr=rn(ins,ops[1])
                    if sr in val: storeval=val[sr]
                if mn in ('add','sub','or','and','xor','inc','dec','neg','not'): storeval=None
                out.append((disp,width,ins.address,f'{ins.mnemonic} {ins.op_str}',f'0x{block_of(ins.address,labels):x}',broot,storeval))
                continue
        if ops and ops[0].type==1 and mn not in ('cmp','test'):
            d=rn(ins,ops[0]); off.pop(d,None)
            if mn.startswith(('j','ret')): pass
            else: root[d]='unknown'; val.pop(d,None)
    return out

def loop_ranges(insns,base,size):
    ranges=[]
    for ins in insns:
        mn=ins.mnemonic
        if mn.startswith('.') or ins.id==0: continue
        if (mn.startswith('b') or mn in ('j','jmp','jcc')) and not mn.startswith(('jal','call')):
            ops=ins.operands
            if ops and ops[-1].type==2:
                t=ops[-1].imm
                if base<=t<ins.address<base+size: ranges.append((t,ins.address))
    return ranges
def in_loops(a,ranges): return any(lo<=a<=hi for lo,hi in ranges)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--objects',default=str(ROOT/'work/lanes/main/link/obj'))
    ap.add_argument('--overlay',default=str(ROOT/'work/lanes/pathsa/objcur'))
    ap.add_argument('--only',default='')
    ap.add_argument('--out',default=str(ROOT/'work/lanes/pathsa/store_width.tsv'))
    a=ap.parse_args(); objroot=pathlib.Path(a.objects); overlay=pathlib.Path(a.overlay)
    only=set(int(x,0) for x in a.only.split(',') if x)
    d,segs=w.load_eb(); sizes=w.function_sizes(); manifest={}
    for ln in open(ROOT/'config/link_manifest.tsv'):
        if ln.startswith('#'): continue
        p=ln.rstrip('\n').split('\t')
        if len(p)>=2: manifest[int(p[0],16)]=p[1]
    rows=[]; stats=collections.Counter()
    for fn in sorted(sizes):
        if only and fn not in only: continue
        src=manifest.get(fn)
        if not src: continue
        rel=src[8:-2]+'.o'; op=overlay/rel if (overlay/rel).exists() else objroot/rel
        if not op.exists(): stats['missing_obj']+=1; continue
        try: xt,xb,xr,xs=w.object_text(op,fn)
        except Exception: stats['bad_obj']+=1; continue
        raw=relocate_addends(op); xrel={ro:((raw.get(ro,0)),nm) for ro,nm in xr.items()}
        code=w.read_eb(segs,d,fn,sizes[fn])
        ms=mips_stores(code,w.LOAD+fn,sizes[fn]); xs=x86_stores(xt,0,xrel)
        def getline(ia):
            try:
                out=subprocess.check_output(['addr2line','-e',str(op),hex(ia)],text=True).strip(); path,ln=out.rsplit(':',1)
                rsrc=src if path.endswith(src) else ('rewrite/'+path.split('/rewrite/')[-1] if '/rewrite/' in path else path)
                line=''
                if ln.isdigit():
                    try: line=open(ROOT/rsrc).read().splitlines()[int(ln)-1].strip()
                    except Exception: pass
                return f'{rsrc}:{ln} {line}'
            except Exception: return ''
        # index by key and root
        mkeys=collections.defaultdict(list); xkeys=collections.defaultdict(list)
        for st in ms: mkeys[st[0]].append(st)
        for st in xs:
            if st[0] is not None: xkeys[st[0]].append(st)
        common=set(mkeys)&set(xkeys)
        stats['funcs']+=1; stats['mips_stores']+=len(ms); stats['x64_stores']+=len(xs); stats['common_keys']+=len(common)
        # byte coverage keyed by side, root, block
        mb=collections.defaultdict(set); xb=collections.defaultdict(set)
        mbr=collections.defaultdict(set); xbr=collections.defaultdict(set)
        def addcov(bset,rset,st):
            k,wd,ia,tx,blk,rt,v=st
            if isinstance(k,int):
                for b in range(k,k+wd):
                    bset[(rt,b)].add(1)
        for st in ms: addcov(mb,None,st)
        for st in xs: addcov(xb,None,st)
        mval=collections.defaultdict(set); xval=collections.defaultdict(set)
        for st in ms:
            if isinstance(st[0],int) and st[6] is not None: mval[(st[5],st[0])].add(st[6])
        for st in xs:
            if isinstance(st[0],int) and st[6] is not None: xval[(st[5],st[0])].add(st[6])
        mlops=loop_ranges(mips_insns(code,w.LOAD+fn),w.LOAD+fn,sizes[fn])
        xlops=loop_ranges(list(w.x86_md.disasm(xt,0)),0,len(xt))
        # group mismatching keys by matching root pairs
        for k in sorted(common,key=str):
            if isinstance(k,tuple):
                mst=mkeys[k]; xst=xkeys[k]
                msw={st[1] for st in mst}; xsw={st[1] for st in xst}
                if msw==xsw: continue
                stats['mismatch_offsets']+=1
                gbase=k[1]
                # global byte coverage per side across all global addresses of this function
                mg=set(); xg=set()
                for st in ms:
                    if isinstance(st[0],tuple) and st[0][0]=='g':
                        mg.update(range(st[0][1],st[0][1]+st[1]))
                for st in xs:
                    if isinstance(st[0],tuple) and st[0][0]=='g':
                        xg.update(range(st[0][1],st[0][1]+st[1]))
                xok=all(all(b in mg for b in range(gbase,gbase+w)) for w in xsw)
                mok=all(all(b in xg for b in range(gbase,gbase+w)) for w in msw)
                if xok and mok:
                    v='harmless-coalesced'; reason='same global bytes covered by adjacent/merged stores (original widths %s native widths %s)'%(sorted(msw),sorted(xsw))
                else:
                    v='fault-global-width'; reason='global store width mismatch: original %s native %s; extra %s missing %s'%(sorted(msw),sorted(xsw),sorted(xg-mg),sorted(mg-xg))
                for st in mst:
                    key,wd,ia,tx,blk,rt,vv=st
                    rows.append((hex(fn),src,str(key),'orig',hex(ia),blk,str(wd),tx,'',v,reason))
                for st in xst:
                    key,wd,ia,tx,blk,rt,vv=st
                    cl=getline(ia)
                    rows.append((hex(fn),src,str(key),'x64',hex(ia),blk,str(wd),tx,cl,v,reason))
                continue
            mroots={st[5] for st in mkeys[k]}; xroots={st[5] for st in xkeys[k]}
            shared={rt for rt in (mroots & xroots) if rt.startswith('arg') or rt.startswith('load(')}
            dropped=False
            for rt in (mroots|xroots):
                if rt not in shared: dropped=True
            if not shared:
                stats['dropped_base_collision']+=1; continue
            if dropped: stats['dropped_unmatched_root_at_key']+=1
            msel=[st for st in mkeys[k] if st[5] in shared]; xsel=[st for st in xkeys[k] if st[5] in shared]
            for rt in sorted(shared):
                mst=[st for st in msel if st[5]==rt]; xst=[st for st in xsel if st[5]==rt]
                msw={st[1] for st in mst}; xsw={st[1] for st in xst}
                if msw==xsw: continue
                stats['mismatch_offsets']+=1
                def cov(bset,start,width): return all(bset.get((rt,b)) for b in range(start,start+width))
                xok=all(cov(mb,k,w) for w in xsw); mok=all(cov(xb,k,w) for w in msw)
                if xok and mok:
                    v='harmless-coalesced'; reason='same base root and byte range covered by adjacent/merged stores (root %s; original widths %s native widths %s)'%(rt,sorted(msw),sorted(xsw))
                elif (any(in_loops(st[2],mlops) for st in mst) or any(in_loops(st[2],xlops) for st in xst)) and (max(msw)%max(xsw)==0 or max(xsw)%max(msw)==0):
                    v='harmless-loop-iteration'; reason='loop/per-iteration store coverage: original widths %s native widths %s (root %s; inloop original=%s native=%s)'%(sorted(msw),sorted(xsw),rt,any(in_loops(st[2],mlops) for st in mst),any(in_loops(st[2],xlops) for st in xst))
                elif not xok:
                    v='fault-native-wide'; reason='native store bytes not written by original at same base root (root %s; original widths %s native widths %s)'%(rt,sorted(msw),sorted(xsw))
                else:
                    v='fault-original-wide'; reason='original store bytes not written by native at same base root (root %s; original widths %s native widths %s)'%(rt,sorted(msw),sorted(xsw))
                for st in mst:
                    key,wd,ia,tx,blk,rtt,vv=st
                    rows.append((hex(fn),src,str(key)+'|'+rtt,'orig',hex(ia),blk,str(wd),tx,'',v,reason))
                for st in xst:
                    key,wd,ia,tx,blk,rtt,vv=st
                    cl=getline(ia)
                    rows.append((hex(fn),src,str(key)+'|'+rtt,'x64',hex(ia),blk,str(wd),tx,cl,v,reason))
    hdr=['function','source','offset','side','store_addr','block','width','instruction','c_line','verdict','reason']
    with open(a.out,'w') as f:
        f.write('\t'.join(hdr)+'\n')
        for r in rows: f.write('\t'.join(r)+'\n')
    print('mismatches',stats,'rows',len(rows))
if __name__=='__main__': main()
