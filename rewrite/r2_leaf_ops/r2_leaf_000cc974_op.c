/* GT PSP EBOOT 0x000cc974 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000cc974_op(u32 value, s32 value_b, s32 value_c)
{
    (void)value;
    return value_b - value_c;
}
