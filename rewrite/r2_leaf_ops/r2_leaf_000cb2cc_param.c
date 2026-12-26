/* GT PSP EBOOT 0x000cb2cc - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000cb2cc_param(u32 value, s32 value_b, s32 value_c)
{
    (void)value;
    value_b = value_b + value_c;
    if (999999 < value_b) {
        value_b = 999999;
    }
    return value_b;
}
