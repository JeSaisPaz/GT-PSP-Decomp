/* GT PSP EBOOT 0x000ed0bc - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000ed0bc_op(s32 value, s32 value_b)
{
    s32 value_c;
    value_c = 0;
    if ((((value_b - 1U) < 100) && (value != 0)) && (value_c = ((u32)(value * value_b) / 0x32) * 500, value_c == 0)) {
        value_c = 500;
    }
    return value_c;
}
