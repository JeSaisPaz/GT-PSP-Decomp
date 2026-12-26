/* GT PSP EBOOT 0x0035675c - Transform a 3D point by the state block's active matrix (VFPU) */
#include "p2_vfpu_mat_b.h"

void vfpu_tfm_point3_active_0035675c(float *out, const void *point)
{
    u32 index = gt_vfpu_word_at(gen_arru8_00568e00, 0xff0u);
    const void *matrix = gt_vfpu_pointer_at(gen_arru8_00568e00, 0xfe0u + index * 4u);

#if defined(__mips__)
    __asm__ volatile(
        "lv.s S000.s, 0(%2)\n\t"
        "lv.s S001.s, 4(%2)\n\t"
        "lv.s S002.s, 8(%2)\n\t"
        "vone.s S003.s\n\t"
        "lv.q C100.q, 0(%1)\n\t"
        "lv.q C110.q, 16(%1)\n\t"
        "lv.q C120.q, 32(%1)\n\t"
        "lv.q C130.q, 48(%1)\n\t"
        "vtfm4.q C010.q, E100.q, C000.q\n\t"
        "sv.s S010.s, 0(%0)\n\t"
        "sv.s S011.s, 4(%0)\n\t"
        "sv.s S012.s, 8(%0)\n\t"
        : : "r"(out), "r"(matrix), "r"(point) : "memory");
#else
    {
        float m[16];
        float v[4];
        float result[4];
        __builtin_memcpy(m, matrix, 64);
        v[0] = gt_vfpu_float_at(point, 0u);
        v[1] = gt_vfpu_float_at(point, 4u);
        v[2] = gt_vfpu_float_at(point, 8u);
        v[3] = 1.0f;
        gt_vfpu_transform4(result, m, v);
        gt_vfpu_put_float_at(out, 0u, result[0]);
        gt_vfpu_put_float_at(out, 4u, result[1]);
        gt_vfpu_put_float_at(out, 8u, result[2]);
    }
#endif
}
