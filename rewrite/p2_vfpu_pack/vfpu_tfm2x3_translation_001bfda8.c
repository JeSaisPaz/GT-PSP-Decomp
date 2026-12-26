/* GT PSP EBOOT 0x001bfda8 - vtfm3 transposed 3x3 transform updating matrix tail */
#include "p2_vfpu_pack.h"

void vfpu_tfm2x3_translation_001bfda8(float x, float y, float *m)
{
#if defined(__mips__)
    __asm__ volatile(
        "lv.s S100.s, 0(%0)\n\t"
        "lv.s S101.s, 4(%0)\n\t"
        "lv.s S110.s, 12(%0)\n\t"
        "lv.s S111.s, 16(%0)\n\t"
        "lv.s S120.s, 24(%0)\n\t"
        "lv.s S121.s, 28(%0)\n\t"
        "mtv %1, S200.s\n\t"
        "mtv %2, S201.s\n\t"
        "vfim.s S202.s, 1.0\n\t"
        "vtfm3.t C000.t, E100.t, C200.t\n\t"
        "sv.s S000.s, 24(%0)\n\t"
        "sv.s S001.s, 28(%0)\n\t"
        : : "r"(m), "r"(gt_fpu_bits(x)), "r"(gt_fpu_bits(y)) : "memory"
    );
#else
    float m0 = m[0];
    float m1 = m[1];
    float m3 = m[3];
    float m4 = m[4];
    float m6 = m[6];
    float m7 = m[7];
    float r0 = gt_vdot4(m0, x, m3, y, m6, 1.0f, 0.0f, 0.0f);
    float r1 = gt_vdot4(m1, x, m4, y, m7, 1.0f, 0.0f, 0.0f);

    m[6] = r0;
    m[7] = r1;
#endif
}
