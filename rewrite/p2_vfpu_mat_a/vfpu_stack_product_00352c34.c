/* GT PSP EBOOT 0x00352c34 - Product of slot 1 and slot 0 matrices when bit 4 is pending */
#include "p2_vfpu_mat_a.h"

GtMat4 *vfpu_stack_product_00352c34(GtMatBlock *block)
{
    GtMat4 *out = &block->product_680;
    u32 flags = block->pending_high;
    if ((flags & 0x10u) != 0u) {
        const GtMat4 *left;
        const GtMat4 *right;
        GtMat4 result;

        block->pending_high = flags & ~0x10u;
        left = GT_LOAD_P(GtMat4, block->slots[1]);
        right = GT_LOAD_P(GtMat4, block->slots[0]);
        gt_vfpu_mat4_mul_m200_m100(&result, left, right);
        __builtin_memcpy(out, &result, sizeof(result));
    }
    return out;
}
