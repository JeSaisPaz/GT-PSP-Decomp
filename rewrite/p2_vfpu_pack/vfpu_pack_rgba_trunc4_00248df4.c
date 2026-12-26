/* GT PSP EBOOT 0x00248df4 - Pack four RGBA float registers to bytes (truncating) */
#include "p2_vfpu_pack.h"

u32 vfpu_pack_rgba_trunc4_00248df4(float r, float g, float b, float a)
{
#if defined(__mips__)
    u32 packed;
    __asm__ volatile(
        "mtv %1, S000.s\n\t"
        "mtv %2, S001.s\n\t"
        "mtv %3, S002.s\n\t"
        "mtv %4, S003.s\n\t"
        "vsat0.q C000.q, C000.q\n\t"
        "viim.s S010.s, 255\n\t"
        "vscl.q C000.q, C000.q, S010.s\n\t"
        "vf2iz.q C000.q, C000.q, 23\n\t"
        "vi2uc.q S000.s, C000.q\n\t"
        "mfv %0, S000.s\n\t"
        : "=r"(packed)
        : "r"(gt_fpu_bits(r)), "r"(gt_fpu_bits(g)), "r"(gt_fpu_bits(b)), "r"(gt_fpu_bits(a))
        : "memory"
    );
    return packed;
#else
    float lanes[4];
    lanes[0] = r;
    lanes[1] = g;
    lanes[2] = b;
    lanes[3] = a;
    return gt_vfpu_pack_rgba_lanes(lanes, 0.0f, 0, 0);
#endif
}
