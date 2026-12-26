/* GT PSP EBOOT 0x003524c8 - Reset active matrix to identity and merge flags */
#include "p2_vfpu_mat_a.h"

void vfpu_stack_identity_003524c8(GtMatBlock *block)
{
    u32 index = block->stack_index;
    GtMat4 *matrix = GT_LOAD_P(GtMat4, block->slots[index]);
    u32 low = block->pending_low | block->merge_low;
    u32 high = block->pending_high | block->merge_high;

    block->pending_low = low;
    block->pending_high = high;
    gt_vfpu_mat4_identity(matrix);
}
