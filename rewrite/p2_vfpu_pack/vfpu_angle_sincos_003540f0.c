/* GT PSP EBOOT 0x003540f0 - Reduce angle and compute VFPU sin/cos pair */
#include "p2_vfpu_pack.h"

void vfpu_angle_sincos_003540f0(float angle, float *sin_out, float *cos_out)
{
#if defined(__mips__)
    __asm__ volatile(
        "mtv %0, S000.s\n\t"
        "mtv %3, S001.s\n\t"
        "vmul.s S002.s, S000.s, S001.s\n\t"
        "vfim.s S000.s, 0.25\n\t"
        "vmul.s S001.s, S002.s, S000.s\n\t"
        "vf2iz.s S001.s, S001.s, 0\n\t"
        "vi2f.s S001.s, S001.s, 0\n\t"
        "vfim.s S000.s, 4\n\t"
        "vmul.s S001.s, S001.s, S000.s\n\t"
        "vsub.s S002.s, S002.s, S001.s\n\t"
        "vrot.p C000.p, S002.s, [s,c]\n\t"
        "sv.s S000.s, 0(%1)\n\t"
        "sv.s S001.s, 0(%2)\n\t"
        : : "r"(gt_fpu_bits(angle)), "r"(sin_out), "r"(cos_out), "r"(0x3c360b61u) : "memory"
    );
#else
    float reduced = gt_vfpu_reduce_quarter_turns(angle);
    gt_vfpu_vrot_sincos(reduced, sin_out, cos_out);
#endif
}
