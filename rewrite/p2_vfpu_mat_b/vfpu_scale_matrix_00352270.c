/* GT PSP EBOOT 0x00352270 - Scale the first three columns of the active matrix (VFPU) */
#include "p2_vfpu_mat_b.h"

void vfpu_scale_matrix_00352270(void *self, float scale0, float scale1, float scale2)
{
    u32 index = gt_vfpu_word_at(self, 0xd10u);
    void *matrix = gt_vfpu_pointer_at(self, 0xd00u + index * 4u);
    u32 low = gt_vfpu_word_at(self, 0xd18u) | gt_vfpu_word_at(self, 0xd20u);
    u32 high = gt_vfpu_word_at(self, 0xd1cu) | gt_vfpu_word_at(self, 0xd24u);

#if defined(__mips__)
    u32 s0 = gt_fpu_bits(scale0);
    u32 s1 = gt_fpu_bits(scale1);
    u32 s2 = gt_fpu_bits(scale2);
    __asm__ volatile(
        "mtv %1, S000.s\n\t"
        "mtv %2, S001.s\n\t"
        "mtv %3, S002.s\n\t"
        "lv.q C020.q, 0(%0)\n\t"
        "lv.q C030.q, 16(%0)\n\t"
        "lv.q C010.q, 32(%0)\n\t"
        "vscl.q C010.q, C010.q, S002.s\n\t"
        "vscl.q C020.q, C020.q, S000.s\n\t"
        "vscl.q C030.q, C030.q, S001.s\n\t"
        "sv.q C010.q, 32(%0)\n\t"
        "sv.q C020.q, 0(%0)\n\t"
        "sv.q C030.q, 16(%0)\n\t"
        : : "r"(matrix), "r"(s0), "r"(s1), "r"(s2) : "memory");
#else
    float values[12];
    int i;
    (void)scale0;
    (void)scale1;
    (void)scale2;
    for (i = 0; i < 12; ++i) {
        values[i] = gt_vfpu_float_at(matrix, (u32)i * 4u);
    }
    for (i = 0; i < 4; ++i) {
        values[0 + i] = gt_fpu_mul(values[0 + i], scale0);
        values[4 + i] = gt_fpu_mul(values[4 + i], scale1);
        values[8 + i] = gt_fpu_mul(values[8 + i], scale2);
    }
    for (i = 0; i < 12; ++i) {
        gt_vfpu_put_float_at(matrix, (u32)i * 4u, values[i]);
    }
#endif
    gt_vfpu_put_word_at(self, 0xd18u, low);
    gt_vfpu_put_word_at(self, 0xd1cu, high);
}
