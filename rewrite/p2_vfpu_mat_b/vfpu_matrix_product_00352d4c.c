/* GT PSP EBOOT 0x00352d4c - Multiply projected matrix by the base matrix (VFPU) */
#include "p2_vfpu_mat_b.h"

void *vfpu_matrix_product_00352d4c(void *self)
{
    u32 flags = gt_vfpu_word_at(self, 0xd1cu);
    if ((flags & 0x400u) != 0u) {
        const void *left;
        const void *right;
        gt_vfpu_put_word_at(self, 0xd1cu, flags & ~0x400u);
        left = vfpu_projection_matrix_00352a88(self);
        right = gt_vfpu_pointer_at(self, 0xd00u);
        gt_vfpu_product_mat4((u8 *)self + 0x840u, left, right);
    }
    return (u8 *)self + 0x800u;
}
