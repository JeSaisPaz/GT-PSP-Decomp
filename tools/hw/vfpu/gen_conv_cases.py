#!/usr/bin/env python3
"""Generate VFPU conversion + FPU cvt.s.w mode-sweep hardware cases."""
import os, struct, subprocess, tempfile
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
PSPDIR=os.environ.get('RELEAN_PSPDEV',os.path.expanduser('~/pspdev'))
PSPGCC=PSPDIR+'/bin/psp-gcc'; PSPOBJCOPY=PSPDIR+'/bin/psp-objcopy'
OUT=os.path.join(ROOT,'tools/hw/vfpu/cases/conv_fpu.txt')
def fhex(vals): return b''.join(struct.pack('<f',v) for v in vals).hex()
def ihex(vals): return b''.join(struct.pack('<I',v&0xffffffff) for v in vals).hex()
def assemble(seq):
    with tempfile.TemporaryDirectory() as td:
        s=td+'/a.s'; o=td+'/a.o'; b=td+'/a.bin'
        open(s,'w').write('.set noreorder\n'+'\n'.join(seq)+'\n')
        subprocess.check_call([PSPGCC,'-c','-x','assembler',s,'-o',o])
        subprocess.check_call([PSPOBJCOPY,'-O','binary','-j','.text',o,b])
        d=open(b,'rb').read()
        assert len(d)%4==0, len(d)
        return [d[i]|(d[i+1]<<8)|(d[i+2]<<16)|(d[i+3]<<24) for i in range(0,len(d),4)]
zero_gpr=','.join(['0']*32); zero_fpr=','.join(['0']*32)
def vfpu_line(name, seq, mem='-'):
    ws=assemble(seq)
    return '%s:n:%d:%s:%s:0:0:0:%s:%s'%(name,len(ws),zero_gpr,zero_fpr,mem,','.join('%08x'%w for w in ws))
lines=[]
# float -> int variants
lines.append(vfpu_line('conv_vf2iz_q',[
 'lv.q C000, 0($s0)','vf2iz.q C000, C000, 0','sv.q C000, 0($s1)'],fhex([1.5,-1.5,2.5,-2.5])))
lines.append(vfpu_line('conv_vf2in_q',[
 'lv.q C000, 0($s0)','vf2in.q C000, C000, 0','sv.q C000, 0($s1)'],fhex([0.5,1.5,2.5,-0.5])))
lines.append(vfpu_line('conv_vf2iz_p',[
 'lv.q C010, 0($s0)','vf2iz.p C010, C010, 0','sv.q C010, 0($s1)'],fhex([1.5,-1.5,2.5,-2.5])))
lines.append(vfpu_line('conv_vf2iz_s',[
 'lv.s S000, 0($s0)','vf2iz.s S000, S000, 0','sv.s S000, 0($s1)'],fhex([1.5])))
# int -> float and integer packing
lines.append(vfpu_line('conv_vi2f_q',[
 'lv.q C000, 0($s0)','vi2f.q C000, C000, 0','sv.q C000, 0($s1)'],ihex([1,-1,0x01000001,0x7fffffff])))
lines.append(vfpu_line('conv_vi2f_p',[
 'lv.q C010, 0($s0)','vi2f.p C010, C010, 0','sv.q C010, 0($s1)'],ihex([1,-1,0x01000001,0x7fffffff])))
lines.append(vfpu_line('conv_vi2f_s',[
 'lv.s S000, 0($s0)','vi2f.s S000, S000, 0','sv.s S000, 0($s1)'],ihex([0x01000001])))
lines.append(vfpu_line('conv_vi2uc_seq',[
 'lv.q C000, 0($s0)','vsat0.q C000, C000','vf2iz.q C000, C000, 23','sv.q C000, 0($s1)',
 'vi2uc.q S000, C000','sv.s S000, 16($s1)'],fhex([0.0,0.5,1.0,1.5])))
lines.append(vfpu_line('conv_vi2c_seq',[
 'lv.q C000, 0($s0)','vf2in.q C000, C000, 16','sv.q C000, 0($s1)',
 'vi2c.q S000, C000','sv.s S000, 16($s1)'],fhex([1.5,-1.5,2.5,-2.5])))
lines.append(vfpu_line('conv_vi2s_seq',[
 'lv.q C000, 0($s0)','vf2in.q C000, C000, 16','vmov.q C010, C000',
 'vi2s.q C010.p, C010.q','sv.q C010, 0($s1)'],fhex([1.5,-1.5,100.5,-100.5])))
lines.append(vfpu_line('conv_vcst_vfim',[
 '.word 0xd0650000','sv.s S000, 0($s1)',   # selector 5
 '.word 0xd0660000','sv.s S000, 4($s1)',   # selector 6
 '.word 0xd0680000','sv.s S000, 8($s1)',   # selector 8
 '.word 0xd0690000','sv.s S000, 12($s1)',  # selector 9
 '.word 0xd06f0000','sv.s S000, 16($s1)',  # selector 15
 'vfim.s S000, 0.5','sv.s S000, 20($s1)',
 'vcst.s S000, VFPU_2_PI','sv.s S000, 24($s1)'], '-'))
# scalar FPU cvt.s.w under each fcsr rounding mode
cvt_words=assemble(['cvt.s.w $f2, $f0'])
cvt_w=cvt_words[0]
for rm in range(4):
    fprs=['0']*32; fprs[0]='01000003' # tie
    lines.append('fpu_cvt_sw_rm%d:n:1:%s:%s:0:0:%d:-:%08x'%(rm,zero_gpr,','.join(fprs),rm,cvt_w))
for rm in range(4):
    fprs=['0']*32; fprs[0]='ff000001' # negative int -16777215? (0xff000001=-16777215, between -16777214/-16777216? tie maybe)
    lines.append('fpu_cvt_sw_neg_rm%d:n:1:%s:%s:0:0:%d:-:%08x'%(rm,zero_gpr,','.join(fprs),rm,cvt_w))
os.makedirs(os.path.dirname(OUT),exist_ok=True)
open(OUT,'w').write('\n'.join(lines)+'\n')
print('wrote',OUT,'cases',len(lines))
