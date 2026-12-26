/* GT PSP EBOOT 0x00352b10 - Product of slot 1 and slot 3 matrices when bit 12 is pending */
#include "p2_vfpu_mat_a.h"

GtMat4 *vfpu_stack_product_00352b10(GtMatBlock *block)
{
    GtMat4 *out = &block->product_880;
    u32 flags = block->pending_high;
    if ((flags & 0x1000u) != 0u) {
        const GtMat4 *left;
        const GtMat4 *right;
        GtMat4 result;

        block->pending_high = flags & ~0x1000u;
        left = GT_LOAD_P(GtMat4, block->slots[1]);
        right = GT_LOAD_P(GtMat4, block->slots[3]);
        gt_vfpu_mat4_mul_m200_m100(&result, left, right);
        __builtin_memcpy(out, &result, sizeof(result));
    }
    return out;
}
