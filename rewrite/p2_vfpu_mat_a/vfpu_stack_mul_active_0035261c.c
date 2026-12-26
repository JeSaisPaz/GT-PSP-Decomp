/* GT PSP EBOOT 0x0035261c - Multiply active matrix by VFPU M000 in place and merge flags */
#include "p2_vfpu_mat_a.h"

void vfpu_stack_mul_active_0035261c(GtMatBlock *block, const GtMat4 *m000)
{
    u32 index = block->stack_index;
    GtMat4 *matrix = GT_LOAD_P(GtMat4, block->slots[index]);
    u32 low = block->pending_low;
    u32 high = block->pending_high;
    u32 extra_low = block->merge_low;
    u32 extra_high = block->merge_high;
    GtMat4 result;

    gt_vfpu_mat4_mul_live_m000(&result, matrix, m000);
    block->pending_low = low | extra_low;
    block->pending_high = high | extra_high;
    __builtin_memcpy(matrix, &result, sizeof(result));
}
