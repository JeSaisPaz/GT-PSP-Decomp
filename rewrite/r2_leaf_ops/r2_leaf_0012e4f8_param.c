/* GT PSP EBOOT 0x0012e4f8 - leaf operation */
#include "r2_leaf_ops.h"
#include "../include/gt_div.h"
s32 r2_leaf_0012e4f8_param(u32 value, s32 value_b, s32 value_c, s32 value_d, s32 value_e)
{
    (void)value;
    if (1 < value_d) {
        value_b = value_b + gt_sdiv((value_e + -1) * (value_c - value_b), value_d + -1);
    }
    return value_b;
}
