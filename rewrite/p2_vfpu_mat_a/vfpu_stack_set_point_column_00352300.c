/* GT PSP EBOOT 0x00352300 - Set active matrix fourth column from point transform and merge flags */
#include "p2_vfpu_mat_a.h"

void vfpu_stack_set_point_column_00352300(GtMatBlock *block, float x, float y, float z)
{
    u32 index = block->stack_index;
    GtMat4 *matrix = GT_LOAD_P(GtMat4, block->slots[index]);
    u32 low = block->pending_low;
    u32 merge_low = block->merge_low;
    float out[4];
    u32 high;
    u32 merge_high;

    gt_vfpu_mat4_transform_point(out, matrix, x, y, z);
    high = block->pending_high;
    merge_high = block->merge_high;
    block->pending_low = low | merge_low;
    block->pending_high = high | merge_high;
    matrix->v[12] = out[0];
    matrix->v[13] = out[1];
    matrix->v[14] = out[2];
    matrix->v[15] = out[3];
}
