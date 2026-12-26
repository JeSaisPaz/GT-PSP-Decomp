/* GT PSP EBOOT 0x00127240 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_00127240_op(u32 value)
{
    u32 value_b;
    value_b = 0;
    if ((7 < value) && (value_b = 1, 7 < (value - 8))) {
        value_b = 0xffffffff;
    }
    return value_b;
}
