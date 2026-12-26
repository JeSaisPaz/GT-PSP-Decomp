/* GT PSP EBOOT 0x00356838 - Pack RGBA float registers to bytes (rounding) and store GU state */
#include "p2_vfpu_pack.h"

void vfpu_pack_rgba_round_gustate_00356838(float r, float g, float b, float a)
{
#if defined(__mips__)
    __asm__ volatile(
        "mtv %0, S010.s\n\t"
        "mtv %1, S011.s\n\t"
        "mtv %2, S012.s\n\t"
        "mtv %3, S013.s\n\t"
        "vsat0.q C000.q, C010.q\n\t"
        "vfim.s S010.s, 255.0\n\t"
        "vscl.q C000.q, C000.q, S010.s\n\t"
        "vf2in.q C000.q, C000.q, 23\n\t"
        "vi2uc.q S000.s, C000.q\n\t"
        "sv.s S000.s, 0x2c4(%4)\n\t"
        : : "r"(gt_fpu_bits(r)), "r"(gt_fpu_bits(g)), "r"(gt_fpu_bits(b)),
            "r"(gt_fpu_bits(a)), "r"(gen_arru8_00568e00) : "memory"
    );
#else
    float lanes[4];
    u32 packed;

    lanes[0] = r;
    lanes[1] = g;
    lanes[2] = b;
    lanes[3] = a;
    packed = gt_vfpu_pack_rgba_lanes(lanes, 0.0f, 0, 1);
    __builtin_memcpy(gen_arru8_00568e00 + 0x2c4, &packed, 4);
#endif
}
