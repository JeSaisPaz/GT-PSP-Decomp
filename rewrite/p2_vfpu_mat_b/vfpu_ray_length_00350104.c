/* GT PSP EBOOT 0x00350104 - Segment/ray length through two matrices (VFPU) */
#include "p2_vfpu_mat_b.h"

float vfpu_ray_length_00350104(float scale, const void *point, const void *m1,
                               const void *m2, const void *in_c000)
{
    u32 w0;
    u32 w1;
    u32 w2;
    __builtin_memcpy(&w0, (const u8 *)point + 0, 4);
    __builtin_memcpy(&w1, (const u8 *)point + 4, 4);
    __builtin_memcpy(&w2, (const u8 *)point + 8, 4);

#if defined(__mips__)
    {
        u32 result_bits;
        (void)in_c000;
        __asm__ volatile(
            "lv.q C200.q, 0(%1)\n\t"
            "lv.q C210.q, 16(%1)\n\t"
            "lv.q C220.q, 32(%1)\n\t"
            "lv.q C230.q, 48(%1)\n\t"
            "mtv %2, S010.s\n\t"
            "mtv %3, S011.s\n\t"
            "mtv %4, S012.s\n\t"
            "vhtfm4.q C020.q, E200.q, C010.q\n\t"
            "lv.q C100.q, 0(%5)\n\t"
            "lv.q C110.q, 16(%5)\n\t"
            "lv.q C120.q, 32(%5)\n\t"
            "lv.q C130.q, 48(%5)\n\t"
            "vtfm4.q C010.q, E100.q, C020.q\n\t"
            "vadd.q C020.q, C020.q, C000.q\n\t"
            "vrcp.s S030.s, S013.s\n\t"
            "vtfm4.q C000.q, E100.q, C020.q\n\t"
            "vscl.t C010.t, C010.t, S030.s\n\t"
            "vscl.t C000.t, C000.t, S030.s\n\t"
            "vsub.t C010.t, C010.t, C000.t\n\t"
            "vdot.t S010.s, C010.t, C010.t\n\t"
            "vsqrt.s S010.s, S010.s\n\t"
            "mfv %0, S010.s\n\t"
            : "=r"(result_bits)
            : "r"(m1), "r"(w0), "r"(w1), "r"(w2), "r"(m2)
            : "memory");
        return gt_fpu_mul(scale, gt_fpu_from_bits(result_bits));
    }
#else
    {
        float a1[16];
        float a2[16];
        float base[4];
        float v[4];
        float t[4];
        float h[4];
        float sum[4];
        float g[4];
        float inv;
        float difference[3];
        int i;

        __builtin_memcpy(a1, m1, 64);
        __builtin_memcpy(a2, m2, 64);
        __builtin_memcpy(base, in_c000, 16);
        __builtin_memcpy(&v[0], &w0, 4);
        __builtin_memcpy(&v[1], &w1, 4);
        __builtin_memcpy(&v[2], &w2, 4);
        v[3] = 1.0f;

        gt_vfpu_transform4(t, a1, v);
        gt_vfpu_transform4(h, a2, t);
        for (i = 0; i < 4; ++i) {
            sum[i] = gt_fpu_add(t[i], base[i]);
        }
        inv = gt_vrcp(h[3]);
        gt_vfpu_transform4(g, a2, sum);
        for (i = 0; i < 3; ++i) {
            float left = gt_fpu_mul(h[i], inv);
            float right = gt_fpu_mul(g[i], inv);
            difference[i] = gt_fpu_sub(left, right);
        }
        return gt_fpu_mul(scale, gt_vsqrt(gt_vdot4(difference[0], difference[0], difference[1], difference[1],
                                                      difference[2], difference[2], 0.0f, 0.0f)));
    }
#endif
}
