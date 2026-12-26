/* GT PSP EBOOT 0x000ad6a4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ad6a4_op(s32 value)
{
    u32 value_b;
    value_b = 2;
    if ((value != 2) && ((value_b = 0, (value == 3) || (value == 1)))) {
        value_b = 1;
    }
    return value_b;
}
