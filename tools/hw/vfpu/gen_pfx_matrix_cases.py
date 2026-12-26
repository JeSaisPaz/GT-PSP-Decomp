#!/usr/bin/env python3
"""Generate isolated prefix/matrix/conversion VFPU hardware cases."""
import os, struct, subprocess, tempfile
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
PSPDIR=os.environ.get('RELEAN_PSPDEV',os.path.expanduser('~/pspdev'))
PSPGCC=PSPDIR+'/bin/psp-gcc'; PSPOBJCOPY=PSPDIR+'/bin/psp-objcopy'
OUT=os.path.join(ROOT,'tools/hw/vfpu/cases/prefix_matrix.txt')
def fbytes(vals):
    b=b''.join(struct.pack('<f',v) for v in vals)
    return b.hex()
# 80 bytes of floats: matrix cols C100..C130 = rows? just 1..16; vector at 64 = 1,2,3,4
mat_mem=fbytes([float(i) for i in range(1,17)]+[1.0,2.0,3.0,4.0])
conv_mem=fbytes([1.0,-1.0,0.5,0.0, 2.5,-2.5,65504.0,-0.0])
cases={}
cases['pfx_src']=([], [
  'lv.q C000, 0($s0)',
  '.word 0xDC0101B1',
  'vadd.q C010, C000, C000',
  'sv.q C010, 0($s1)',
 ])
cases['pfx_const']=([], [
  'lv.q C000, 0($s0)',
  '.word 0xDC05F1E4',
  'vmul.q C010, C000, C000',
  'sv.q C010, 0($s1)',
 ])
cases['pfx_dest']=([], [
  'lv.q C000, 0($s0)',
  'lv.q C010, 16($s0)',
  '.word 0xDC00F0E4',
  '.word 0xDE000271',
  'vadd.q C010, C000, C000',
  'sv.q C010, 0($s1)',
 ])
cases['mat_mmul']=([mat_mem], [
  'lv.q C100, 0($s0)',
  'lv.q C110, 16($s0)',
  'lv.q C120, 32($s0)',
  'lv.q C130, 48($s0)',
  'vmmul.q M200, M100, M100',
  'sv.q C200, 0($s1)',
  'sv.q C210, 16($s1)',
  'sv.q C220, 32($s1)',
  'sv.q C230, 48($s1)',
 ])
cases['mat_tfm4']=([mat_mem], [
  'lv.q C100, 0($s0)',
  'lv.q C110, 16($s0)',
  'lv.q C120, 32($s0)',
  'lv.q C130, 48($s0)',
  'lv.q C000, 64($s0)',
  'vtfm4.q C020, M100, C000',
  'sv.q C020, 0($s1)',
 ])
cases['mat_tfm3']=([mat_mem], [
  'lv.q C100, 0($s0)',
  'lv.q C110, 16($s0)',
  'lv.q C120, 32($s0)',
  'lv.q C130, 48($s0)',
  'lv.q C000, 64($s0)',
  'lv.q C020, 16($s0)',
  'vtfm3.t C020, M100, C000',
  'sv.q C020, 0($s1)',
 ])
cases['conv_half']=([conv_mem], [
  'lv.q C000, 0($s0)',
  'lv.q C020, 16($s0)',
  'vf2h.q C020, C000',
  'sv.q C020, 0($s1)',
  'vh2f.p C030, C020',
  'sv.q C030, 16($s1)',
 ])
def words(seq):
    with tempfile.TemporaryDirectory() as td:
        s=td+'/a.s'; o=td+'/a.o'; b=td+'/a.bin'
        open(s,'w').write('.set noreorder\n'+'\n'.join(seq)+'\n')
        subprocess.check_call([PSPGCC,'-c','-x','assembler',s,'-o',o])
        subprocess.check_call([PSPOBJCOPY,'-O','binary','-j','.text',o,b])
        d=open(b,'rb').read()
        return [d[i]|(d[i+1]<<8)|(d[i+2]<<16)|(d[i+3]<<24) for i in range(0,len(d),4)]
os.makedirs(os.path.dirname(OUT),exist_ok=True)
with open(OUT,'w') as f:
    for name,(mem,seq) in cases.items():
        ws=words(seq)
        gprs=','.join(['0']*32); fprs=','.join(['0']*32)
        mh=mem[0] if mem else '-'
        f.write('%s:n:%d:%s:%s:0:0:0:%s:%s\n'%(name,len(ws),gprs,fprs,mh,','.join('%08x'%w for w in ws)))
print('wrote',OUT)
