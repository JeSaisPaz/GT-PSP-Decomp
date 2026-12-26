/* GT PSP EBOOT 0x00351f14 - Rotate the active matrix in the X-Y plane (VFPU vrot) */
#include "p2_vfpu_mat_b.h"

void vfpu_rotate_matrix_xy_00351f14(void *self, float angle)
{
    u32 index = gt_vfpu_word_at(self, 0xd10u);
    void *matrix = gt_vfpu_pointer_at(self, 0xd00u + index * 4u);
    u32 low = gt_vfpu_word_at(self, 0xd18u) | gt_vfpu_word_at(self, 0xd20u);
    u32 high = gt_vfpu_word_at(self, 0xd1cu) | gt_vfpu_word_at(self, 0xd24u);

    gt_vfpu_put_word_at(self, 0xd18u, low);
#if defined(__mips__)
    {
        u32 angle_bits = gt_fpu_bits(angle);
        __asm__ volatile(
            "lv.q C300.q, 0(%0)\n\t"
            "lv.q C310.q, 16(%0)\n\t"
            "lv.q C320.q, 32(%0)\n\t"
            "lv.q C330.q, 48(%0)\n\t"
            "vidt.q C020.q\n\t"
            "vidt.q C030.q\n\t"
            "mtv %1, S200.s\n\t"
            "mtv %2, S201.s\n\t"
            "vmul.s S202.s, S200.s, S201.s\n\t"
            "vfim.s S200.s, 0.25\n\t"
            "vmul.s S201.s, S202.s, S200.s\n\t"
            "vf2iz.s S201.s, S201.s, 0\n\t"
            "vi2f.s S201.s, S201.s, 0\n\t"
            "vfim.s S200.s, 4.0\n\t"
            "vmul.s S201.s, S201.s, S200.s\n\t"
            "vsub.s S202.s, S202.s, S201.s\n\t"
            "vrot.q C000.q, S202.s, [c,s,0,0]\n\t"
            "vrot.q C010.q, S202.s, [-s,c,0,0]\n\t"
            "vmmul.q M100.q, M300.q, M000.q\n\t"
            "sv.q C100.q, 0(%0)\n\t"
            "sv.q C110.q, 16(%0)\n\t"
            "sv.q C120.q, 32(%0)\n\t"
            "sv.q C130.q, 48(%0)\n\t"
            : : "r"(matrix), "r"(angle_bits), "r"(0x3c360b61u) : "memory");
    }
#else
    {
        float current[16];
        float rotation[16];
        float result[16];
        float column[4];
        float t = gt_vfpu_reduce_angle(angle);

        __builtin_memcpy(current, matrix, 64);
        __builtin_memset(rotation, 0, sizeof(rotation));
        gt_vfpu_rot_col(column, t, 1, 0, 0);
        __builtin_memcpy(rotation + 0, column, 16);
        gt_vfpu_rot_col(column, t, 0, 1, 1);
        __builtin_memcpy(rotation + 4, column, 16);
        rotation[10] = 1.0f;
        rotation[15] = 1.0f;
        gt_vfpu_mat4_mul_f(result, current, rotation);
        __builtin_memcpy(matrix, result, 64);
    }
#endif
    gt_vfpu_put_word_at(self, 0xd1cu, high);
}
