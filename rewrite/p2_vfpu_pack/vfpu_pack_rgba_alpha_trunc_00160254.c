/* GT PSP EBOOT 0x00160254 - Pack RGBA floats to bytes with alpha scale (truncating) */
#include "p2_vfpu_pack.h"

u32 vfpu_pack_rgba_alpha_trunc_00160254(float alpha, const float *rgba)
{
#if defined(__mips__)
    u32 packed;
    __asm__ volatile(
        "lv.q C000.q, 0(%2)\n\t"
        "vsat0.q C000.q, C000.q\n\t"
        "vfim.s S010.s, 255.0\n\t"
        "mtv %1, S011.s\n\t"
        "vscl.q C000.q, C000.q, S010.s\n\t"
        "vmul.s S003.s, S003.s, S011.s\n\t"
        "vf2iz.q C000.q, C000.q, 23\n\t"
        "vi2uc.q S000.s, C000.q\n\t"
        "mfv %0, S000.s\n\t"
        : "=r"(packed) : "r"(gt_fpu_bits(alpha)), "r"(rgba) : "memory"
    );
    return packed;
#else
    float lanes[4];
    __builtin_memcpy(lanes, rgba, sizeof(lanes));
    return gt_vfpu_pack_rgba_lanes(lanes, alpha, 1, 0);
#endif
}
