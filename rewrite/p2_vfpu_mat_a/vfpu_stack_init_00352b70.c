/* GT PSP EBOOT 0x00352b70 - Initialise matrix stack state block and identity matrices */
#include "p2_vfpu_mat_a.h"

void vfpu_stack_init_00352b70(GtMatBlock *block)
{
    volatile u32 *zero = block->zero_words;
    int i;

    GT_STORE_P(block->slots[1] , &block->slot_matrix1);
    GT_STORE_P(block->slots[2] , &block->slot_matrix2);
    GT_STORE_P(block->slots[3] , &block->slot_matrix3);
    GT_STORE_P(block->slots[0] , &block->base);
    for (i = 0; i < 16; ++i)
        zero[i] = 0u;
    block->pending_low = 0u;
    block->pending_high = 0u;
    block->stack_index = 0u;
    block->merge_low = 0x0cb10cb1u;
    block->merge_high = 0x0cb10cb0u;
    FUN_00352a10(&block->helper);
    gt_vfpu_mat4_identity(&block->matrix_8c0);
    gt_vfpu_mat4_identity(&block->matrix_700);
    gt_vfpu_mat4_identity(&block->matrix_a80);
}
