/* GT PSP EBOOT 0x000ceab0 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ceab0_op(u32 value, s32 value_b)
{
    u32 value_c;
    (void)value;
    value_c = 0;
    if (((value_b != 1) && (value_b != 3)) && ((value_c = 1, (value_b == 6) || (value_b == 9)))) {
        value_c = 0;
    }
    return value_c;
}
