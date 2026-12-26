/* GT PSP EBOOT 0x000cea74 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000cea74_op(u32 value, s32 value_b)
{
    u32 value_c;
    (void)value;
    value_c = 1;
    if (((value_b != 1) && (value_b != 3)) && ((value_c = 0, (value_b == 6) || (value_b == 4)))) {
        value_c = 1;
    }
    return value_c;
}
