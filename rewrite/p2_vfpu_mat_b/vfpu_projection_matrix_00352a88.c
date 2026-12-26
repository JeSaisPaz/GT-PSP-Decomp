/* GT PSP EBOOT 0x00352a88 - Rebuild the projected matrix at +0x7c0 (VFPU) */
#include "p2_vfpu_mat_b.h"

void *vfpu_projection_matrix_00352a88(void *self)
{
    u32 flags = gt_vfpu_word_at(self, 0xd1cu);
    if ((flags & 0x200u) != 0u) {
        float matrix[16] __attribute__((aligned(16)));

        gt_vfpu_put_word_at(self, 0xd1cu, flags & ~0x200u);
        FUN_00351e30(0.0f,
                     gt_vfpu_float_at(self, 0xd30u),
                     gt_vfpu_float_at(self, 0xd34u),
                     0.0f,
                     gt_vfpu_float_at(self, 0xd28u),
                     gt_vfpu_float_at(self, 0xd2cu),
                     matrix);

#if defined(__mips__)
        {
            u8 *scale_ptr = (u8 *)self + 0xd38u;
            u8 *out_ptr = (u8 *)self + 0x7c0u;
            __asm__ volatile(
                "lv.q C000.q, 0(%0)\n\t"
                "lv.q C010.q, 16(%0)\n\t"
                "lv.q C020.q, 32(%0)\n\t"
                "lv.q C030.q, 48(%0)\n\t"
                "lv.s S100.s, 0(%1)\n\t"
                "vscl.q C100.q, C020.q, S100.s\n\t"
                "vzero.q C020.q\n\t"
                "vadd.q C030.q, C030.q, C100.q\n\t"
                "sv.q C000.q, 0(%2)\n\t"
                "sv.q C010.q, 16(%2)\n\t"
                "sv.q C020.q, 32(%2)\n\t"
                "sv.q C030.q, 48(%2)\n\t"
                : : "r"(matrix), "r"(scale_ptr), "r"(out_ptr) : "memory");
        }
#else
        {
            float out[16];
            float scale = gt_vfpu_float_at(self, 0xd38u);
            int i;
            for (i = 0; i < 8; ++i) {
                out[i] = matrix[i];
            }
            for (i = 0; i < 4; ++i) {
                out[8 + i] = 0.0f;
                out[12 + i] = gt_fpu_add(matrix[12 + i],
                                         gt_fpu_mul(matrix[8 + i], scale));
            }
            __builtin_memcpy((u8 *)self + 0x7c0u, out, 64);
        }
#endif
    }
    return (u8 *)self + 0x7c0u;
}
