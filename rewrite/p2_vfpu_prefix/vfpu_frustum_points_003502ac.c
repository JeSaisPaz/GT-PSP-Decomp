/* GT PSP EBOOT 0x003502ac - VFPU view-frustum point cloud test */
#include "p2_vfpu_prefix.h"

u32 vfpu_frustum_points_003502ac(u32 count, const float *points)
{
#if defined(__mips__)
    u32 cnt = count;
    const u8 *pts = (const u8 *)points;
    u32 ret;
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lv.q C000.q, 0(%[mat])\n\t"
        "lv.q C010.q, 16(%[mat])\n\t"
        "lv.q C020.q, 32(%[mat])\n\t"
        "lv.q C030.q, 48(%[mat])\n\t"
        "lv.s S210.s, 0(%[pts])\n\t"
        "lv.s S211.s, 4(%[pts])\n\t"
        "lv.s S212.s, 8(%[pts])\n\t"
        "vcmp.s TR, S110.s, S110.s\n\t"
        "vzero.q C110.q\n\t"
        "vhtfm4.q C200.q, E000.q, C210.q\n\t"
        "addiu %[cnt], %[cnt], -2\n\t"
        "bltz %[cnt], 3f\n\t"
        "vzero.q C100.q\n\t"
        "1:\n\t"
        "bvf 4, 4f\n\t"
        "nop\n\t"
        "vpfxt w,w,w,w\n\t"
        "vslt.q C130.q, C200.q, C200.q\n\t"
        "vpfxt -w,-w,-w,w\n\t"
        "vsge.q C120.q, C200.q, C200.q\n\t"
        "vmax.t C110.t, C110.t, C130.t\n\t"
        "lv.s S210.s, 12(%[pts])\n\t"
        "vmax.t C100.t, C100.t, C120.t\n\t"
        "lv.s S211.s, 16(%[pts])\n\t"
        "lv.s S212.s, 20(%[pts])\n\t"
        "vmin.t C200.t, C110.t, C100.t\n\t"
        "addiu %[pts], %[pts], 12\n\t"
        "vcmp.t EZ, C200.t, C200.t\n\t"
        "vhtfm4.q C200.q, E000.q, C210.q\n\t"
        "bne %[cnt], $0, 1b\n\t"
        "addiu %[cnt], %[cnt], -1\n\t"
        "bvf 4, 4f\n\t"
        "nop\n\t"
        "3:\n\t"
        "vpfxt w,w,w,w\n\t"
        "vslt.q C130.q, C200.q, C200.q\n\t"
        "vpfxt -w,-w,-w,w\n\t"
        "vsge.q C120.q, C200.q, C200.q\n\t"
        "vmax.t C110.t, C110.t, C130.t\n\t"
        "vmax.t C100.t, C100.t, C120.t\n\t"
        "vmin.t C200.t, C110.t, C100.t\n\t"
        "vcmp.t EZ, C200.t, C200.t\n\t"
        "bvf 4, 4f\n\t"
        "nop\n\t"
        "li %[ret], 0\n\t"
        "b 5f\n\t"
        "nop\n\t"
        "4:\n\t"
        "li %[ret], 1\n\t"
        "5:\n\t"
        ".set pop\n\t"
        : [ret] "=&r"(ret), [cnt] "+&r"(cnt), [pts] "+&r"(pts)
        : [mat] "r"(gen_data_0056a090)
        : "memory");
    return ret;
#else
    float m[16];
    float max_lt[3] = {0.0f, 0.0f, 0.0f};
    float max_ge[3] = {0.0f, 0.0f, 0.0f};
    float p[4];
    const float *pt = points;
    int i;
    s32 remaining;
    int cond = 1;

    for (i = 0; i < 16; ++i) {
        m[i] = gt_fpu_from_bits(gen_data_0056a090[i]);
    }
    for (i = 0; i < 4; ++i) {
        p[i] = gt_vdot4(m[0 * 4 + i], pt[0], m[1 * 4 + i], pt[1],
            m[2 * 4 + i], pt[2], m[3 * 4 + i], 1.0f);
    }
    remaining = (s32)count - 2;
    if (remaining >= 0) {
        for (;;) {
            float minv[3];
            if (!cond) {
                return 1u;
            }
            for (i = 0; i < 3; ++i) {
                float lt = p[i] < p[3] ? 1.0f : 0.0f;
                float negw = gt_fpu_neg(p[3]);
                float ge = p[i] >= negw ? 1.0f : 0.0f;
                if (lt > max_lt[i]) max_lt[i] = lt;
                if (ge > max_ge[i]) max_ge[i] = ge;
                minv[i] = max_lt[i] < max_ge[i] ? max_lt[i] : max_ge[i];
            }
            cond = (minv[0] == 0.0f) || (minv[1] == 0.0f) || (minv[2] == 0.0f);
            pt += 3;
            for (i = 0; i < 4; ++i) {
                p[i] = gt_vdot4(m[0 * 4 + i], pt[0], m[1 * 4 + i], pt[1],
                    m[2 * 4 + i], pt[2], m[3 * 4 + i], 1.0f);
            }
            if (remaining == 0) {
                break;
            }
            remaining--;
        }
        if (!cond) {
            return 1u;
        }
    }
    {
        float minv[3];
        for (i = 0; i < 3; ++i) {
            float lt = p[i] < p[3] ? 1.0f : 0.0f;
            float negw = gt_fpu_neg(p[3]);
            float ge = p[i] >= negw ? 1.0f : 0.0f;
            if (lt > max_lt[i]) max_lt[i] = lt;
            if (ge > max_ge[i]) max_ge[i] = ge;
            minv[i] = max_lt[i] < max_ge[i] ? max_lt[i] : max_ge[i];
        }
        cond = (minv[0] == 0.0f) || (minv[1] == 0.0f) || (minv[2] == 0.0f);
    }
    return cond ? 0u : 1u;
#endif
}
