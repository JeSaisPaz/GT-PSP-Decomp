/* GT PSP EBOOT 0x00142C58 - x over self[(index/2)*4 + 0x328]. */
#include "r3_leaves.h"

float leaf_00142c58_ratio_328(float x, R3CarSpec *self, s32 index)
{
    return gt_fpu_div(x, self->pair_ratio_328[(u32)(index >> 1)]);
}
