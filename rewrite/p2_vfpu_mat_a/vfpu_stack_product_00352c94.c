/* GT PSP EBOOT 0x00352c94 - Product of slot 2 and slot 0 matrices when bit 5 is pending */
#include "p2_vfpu_mat_a.h"

GtMat4 *vfpu_stack_product_00352c94(GtMatBlock *block)
{
    GtMat4 *out = &block->product_6c0;
    u32 flags = block->pending_high;
    if ((flags & 0x20u) != 0u) {
        const GtMat4 *left;
        const GtMat4 *right;
        GtMat4 result;

        block->pending_high = flags & ~0x20u;
        left = GT_LOAD_P(GtMat4, block->slots[2]);
        right = GT_LOAD_P(GtMat4, block->slots[0]);
        gt_vfpu_mat4_mul_m200_m100(&result, left, right);
        __builtin_memcpy(out, &result, sizeof(result));
    }
    return out;
}
