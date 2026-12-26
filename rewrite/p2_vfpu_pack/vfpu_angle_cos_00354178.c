/* GT PSP EBOOT 0x00354178 - Reduce angle and return VFPU cosine */
#include "p2_vfpu_pack.h"

float vfpu_angle_cos_00354178(float angle)
{
#if defined(__mips__)
    u32 bits;
    __asm__ volatile(
        "mtv %1, S000.s\n\t"
        "mtv %2, S001.s\n\t"
        "vmul.s S002.s, S000.s, S001.s\n\t"
        "vfim.s S000.s, 0.25\n\t"
        "vmul.s S001.s, S002.s, S000.s\n\t"
        "vf2iz.s S001.s, S001.s, 0\n\t"
        "vi2f.s S001.s, S001.s, 0\n\t"
        "vfim.s S000.s, 4\n\t"
        "vmul.s S001.s, S001.s, S000.s\n\t"
        "vsub.s S002.s, S002.s, S001.s\n\t"
        "vrot.p C000.p, S002.s, [s,c]\n\t"
        "mfv %0, S001.s\n\t"
        : "=r"(bits) : "r"(gt_fpu_bits(angle)), "r"(0x3c360b61u) : "memory"
    );
    return gt_fpu_from_bits(bits);
#else
    float reduced = gt_vfpu_reduce_quarter_turns(angle);
    float sine;
    float cosine;
    gt_vfpu_vrot_sincos(reduced, &sine, &cosine);
    (void)sine;
    return cosine;
#endif
}
