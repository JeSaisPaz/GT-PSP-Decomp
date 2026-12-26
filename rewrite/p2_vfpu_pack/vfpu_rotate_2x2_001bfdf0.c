/* GT PSP EBOOT 0x001bfdf0 - Rotate 2x2 matrix (row pair per 12-byte row) by degrees */
#include "p2_vfpu_pack.h"

void vfpu_rotate_2x2_001bfdf0(float degrees, float *m)
{
#if defined(__mips__)
    __asm__ volatile(
        "mtv %0, S100.s\n\t"
        "mtv %2, S101.s\n\t"
        "vmul.s S100.s, S100.s, S101.s\n\t"
        "vrot.p C000.p, S100.s, [c,s]\n\t"
        "vrot.p C010.p, S100.s, [-s,c]\n\t"
        "vmmov.p E200.p, E000.p\n\t"
        "lv.s S100.s, 0(%1)\n\t"
        "lv.s S101.s, 4(%1)\n\t"
        "lv.s S110.s, 12(%1)\n\t"
        "lv.s S111.s, 16(%1)\n\t"
        "vmmul.p E200.p, E100.p, E000.p\n\t"
        "sv.s S200.s, 0(%1)\n\t"
        "sv.s S201.s, 4(%1)\n\t"
        "sv.s S210.s, 12(%1)\n\t"
        "sv.s S211.s, 16(%1)\n\t"
        : : "r"(gt_fpu_bits(gt_fpu_mul(degrees, gt_fpu_from_bits(0x3C8EFA35u)))), "r"(m), "r"(0x3F22F983u) : "memory"
    );
#else
    float radians = gt_fpu_mul(degrees, gt_fpu_from_bits(0x3C8EFA35u));
    float arg = gt_fpu_mul(radians, gt_fpu_from_bits(0x3F22F983u));
    float sine;
    float cosine;
    float neg_sine;
    float m0 = m[0];
    float m1 = m[1];
    float m3 = m[3];
    float m4 = m[4];
    float d00;
    float d01;
    float d10;
    float d11;

    gt_vfpu_vrot_sincos(arg, &sine, &cosine);
    neg_sine = gt_fpu_from_bits(gt_fpu_bits(sine) ^ 0x80000000u);
    d00 = gt_vdot4(m0, cosine, m1, neg_sine, 0.0f, 0.0f, 0.0f, 0.0f);
    d01 = gt_vdot4(m3, cosine, m4, neg_sine, 0.0f, 0.0f, 0.0f, 0.0f);
    d10 = gt_vdot4(m0, sine, m1, cosine, 0.0f, 0.0f, 0.0f, 0.0f);
    d11 = gt_vdot4(m3, sine, m4, cosine, 0.0f, 0.0f, 0.0f, 0.0f);
    m[0] = d00;
    m[1] = d10;
    m[3] = d01;
    m[4] = d11;
#endif
}
