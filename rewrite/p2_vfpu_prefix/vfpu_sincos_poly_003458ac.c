/* GT PSP EBOOT 0x003458ac - VFPU sine/cosine Taylor polynomial */
#include "p2_vfpu_prefix.h"

void vfpu_sincos_poly_003458ac(float angle, float *s_out, float *c_out)
{
#if defined(__mips__)
    u32 angle_bits = gt_fpu_bits(angle);
    __asm__ volatile(
        "mtv %[k_pi2], S010.s\n\t"
        "vfim.s S002.s, 0.5\n\t"
        "mtv %[k_pi], S011.s\n\t"
        "mtv %[angle], S001.s\n\t"
        "mtv %[k_1pi], S012.s\n\t"
        "mtv %[k_2pi], S013.s\n\t"
        "vsub.s S000.s, S001.s, S010.s\n\t"
        "vmul.s S012.s, S012.s, S002.s\n\t"
        "lv.q C020.q, 0(%[coeff])\n\t"
        "vabs.p C000.p, C000.p\n\t"
        "vscl.p C002.p, C000.p, S012.s\n\t"
        "vf2iz.p C002.p, C002.p, 0\n\t"
        "vi2f.p C002.p, C002.p, 0\n\t"
        "vscl.p C002.p, C002.p, S013.s\n\t"
        "vpfxt y,y,z,w\n\t"
        "vsub.p C000.p, C000.p, C010.p\n\t"
        "vsub.p C000.p, C000.p, C002.p\n\t"
        "vabs.p C000.p, C000.p\n\t"
        "vpfxt x,x,z,w\n\t"
        "vsub.p C000.p, C000.p, C010.p\n\t"
        "vmul.p C010.p, C000.p, C000.p\n\t"
        "vscl.p C002.p, C010.p, S023.s\n\t"
        "vmul.p C012.p, C010.p, C000.p\n\t"
        "vpfxt x,x,z,w\n\t"
        "vadd.p C002.p, C002.p, C022.p\n\t"
        "vmul.p C002.p, C002.p, C010.p\n\t"
        "vpfxt y,y,z,w\n\t"
        "vadd.p C002.p, C002.p, C020.p\n\t"
        "vmul.p C002.p, C002.p, C010.p\n\t"
        "vpfxt x,x,z,w\n\t"
        "vadd.p C002.p, C002.p, C020.p\n\t"
        "vmul.p C002.p, C002.p, C012.p\n\t"
        "vadd.p C000.p, C002.p, C000.p\n\t"
        "sv.s S000.s, 0(%[sout])\n\t"
        "sv.s S001.s, 0(%[cout])\n\t"
        : : [angle] "r"(angle_bits), [coeff] "r"(gen_fdata_004b29b0),
            [k_pi2] "r"(0x3FC90FDBu), [k_pi] "r"(0x40490FDBu),
            [k_1pi] "r"(0x3EA2F983u), [k_2pi] "r"(0x40C90FDBu),
            [sout] "r"(s_out), [cout] "r"(c_out) : "memory");
#else
    gt_vfpu_sincos_host(angle, s_out, c_out);
#endif
}
