/* GT PSP EBOOT 0x003503b4 - Test points against the active clip matrix (VFPU vscmp/vi2c) */
#include "p2_vfpu_mat_b.h"

u32 vfpu_frustum_check_003503b4(u32 count, const void *points)
{
    const void *matrix = FUN_00352c34(gen_arru8_005690e0);
    u32 first_mask = 0x00808080u;
    u32 second_mask = 0x00808080u;
    u32 remaining = count;
    const u8 *cursor = (const u8 *)points;

#if defined(__mips__)
    __asm__ volatile(
        "lv.q C100.q, 0(%0)\n\t"
        "lv.q C110.q, 16(%0)\n\t"
        "lv.q C120.q, 32(%0)\n\t"
        "lv.q C130.q, 48(%0)\n\t"
        : : "r"(matrix) : "memory");
#else
    float m[16];
    __builtin_memcpy(m, matrix, 64);
#endif

    for (;;) {
        u32 w0;
        u32 w1;
        u32 w2;
        __builtin_memcpy(&w0, cursor + 0, 4);
        __builtin_memcpy(&w1, cursor + 4, 4);
        __builtin_memcpy(&w2, cursor + 8, 4);

#if defined(__mips__)
        {
            u32 packed_first;
            u32 packed_second;
            __asm__ volatile(
                "mtv %2, S000.s\n\t"
                "mtv %3, S001.s\n\t"
                "mtv %4, S002.s\n\t"
                "vhtfm4.q C010.q, E100.q, C000.q\n\t"
                "vpfxt -w,-w,-w,-w\n\t"
                "vscmp.q C000.q, C010.q, C010.q\n\t"
                "vpfxs w,w,w,w\n\t"
                "vscmp.q C010.q, C010.q, C010.q\n\t"
                "vi2c.q S000.s, C000.q\n\t"
                "vi2c.q S001.s, C010.q\n\t"
                "mfv %0, S000.s\n\t"
                "mfv %1, S001.s\n\t"
                : "=r"(packed_first), "=r"(packed_second)
                : "r"(w0), "r"(w1), "r"(w2)
                : "memory");
            first_mask &= packed_first;
            second_mask &= packed_second;
        }
#else
        {
            float v[4];
            float q[4];
            u32 packed_first = 0u;
            u32 packed_second = 0u;
            float neg_w;
            int i;

            v[0] = gt_vfpu_float_at((const void *)cursor, 0u);
            v[1] = gt_vfpu_float_at((const void *)cursor, 4u);
            v[2] = gt_vfpu_float_at((const void *)cursor, 8u);
            v[3] = 1.0f;
            gt_vfpu_transform4(q, m, v);
            neg_w = gt_fpu_from_bits(gt_fpu_bits(q[3]) ^ 0x80000000u);
            for (i = 0; i < 4; ++i) {
                int sign_first = gt_vfpu_cmp_sign(q[i], neg_w);
                int sign_second = gt_vfpu_cmp_sign(q[3], q[i]);
                packed_first |= gt_vfpu_cmp_byte(sign_first) << (8u * (u32)i);
                packed_second |= gt_vfpu_cmp_byte(sign_second) << (8u * (u32)i);
            }
            first_mask &= packed_first;
            second_mask &= packed_second;
        }
#endif
        cursor += 12;
        remaining -= 1u;
        if ((first_mask | second_mask) == 0u) {
            return 1u;
        }
        if (remaining == 0u) {
            return 0u;
        }
    }
}
