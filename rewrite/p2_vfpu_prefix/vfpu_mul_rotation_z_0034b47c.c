/* GT PSP EBOOT 0x0034b47c - VFPU rotate matrix about the Z axis */
#include "p2_vfpu_prefix.h"

void vfpu_mul_rotation_z_0034b47c(float angle, float *m)
{
#if defined(__mips__)
    u32 angle_bits = gt_fpu_bits(angle);
    __asm__ volatile(
        "mtv %[k_pi2], S000.s\n\t"
        "vfim.s S102.s, 0.5\n\t"
        "mtv %[k_pi], S001.s\n\t"
        "mtv %[angle], S101.s\n\t"
        "mtv %[k_1pi], S002.s\n\t"
        "mtv %[k_2pi], S003.s\n\t"
        "vsub.s S100.s, S101.s, S000.s\n\t"
        "vmul.s S002.s, S002.s, S102.s\n\t"
        "lv.q C200.q, 0(%[m])\n\t"
        "lv.q C210.q, 16(%[m])\n\t"
        "lv.q C220.q, 32(%[m])\n\t"
        "lv.q C230.q, 48(%[m])\n\t"
        "lv.q C010.q, 0(%[coeff])\n\t"
        "vabs.p C100.p, C100.p\n\t"
        "vscl.p C102.p, C100.p, S002.s\n\t"
        "vf2iz.p C102.p, C102.p, 0\n\t"
        "vi2f.p C102.p, C102.p, 0\n\t"
        "vscl.p C102.p, C102.p, S003.s\n\t"
        "vpfxt y,y,z,w\n\t"
        "vsub.p C100.p, C100.p, C000.p\n\t"
        "vsub.p C100.p, C100.p, C102.p\n\t"
        "vabs.p C100.p, C100.p\n\t"
        "vpfxt x,x,z,w\n\t"
        "vsub.p C100.p, C100.p, C000.p\n\t"
        "vmul.p C000.p, C100.p, C100.p\n\t"
        "vscl.p C102.p, C000.p, S013.s\n\t"
        "vmul.p C002.p, C000.p, C100.p\n\t"
        "vpfxt x,x,z,w\n\t"
        "vadd.p C102.p, C102.p, C012.p\n\t"
        "vmul.p C102.p, C102.p, C000.p\n\t"
        "vpfxt y,y,z,w\n\t"
        "vadd.p C102.p, C102.p, C010.p\n\t"
        "vmul.p C102.p, C102.p, C000.p\n\t"
        "vpfxt x,x,z,w\n\t"
        "vadd.p C102.p, C102.p, C010.p\n\t"
        "vmul.p C102.p, C102.p, C002.p\n\t"
        "vadd.p C100.p, C102.p, C100.p\n\t"
        "vpfxs y,x,0,0\n\t"
        "vmov.q C000.q, C100.q\n\t"
        "vpfxs -x,y,0,0\n\t"
        "vmov.q C010.q, C100.q\n\t"
        "vidt.q C020.q\n\t"
        "vidt.q C030.q\n\t"
        "vmmul.q M100.q, M200.q, M000.q\n\t"
        "sv.q C130.q, 48(%[m])\n\t"
        "sv.q C100.q, 0(%[m])\n\t"
        "sv.q C110.q, 16(%[m])\n\t"
        "sv.q C120.q, 32(%[m])\n\t"
        : : [angle] "r"(angle_bits), [coeff] "r"(gen_fdata_004b2a30),
            [k_pi2] "r"(0x3FC90FDBu), [k_pi] "r"(0x40490FDBu),
            [k_1pi] "r"(0x3EA2F983u), [k_2pi] "r"(0x40C90FDBu),
            [m] "r"(m) : "memory");
#else
    float s;
    float c;
    float in[16];
    float rot[16];
    gt_vfpu_sincos_host(angle, &s, &c);
    gt_vfpu_rotation_matrix(2, s, c, rot);
    __builtin_memcpy(in, m, sizeof(in));
    gt_vfpu_mat4_mul_scalar(m, in, rot);
#endif
}
