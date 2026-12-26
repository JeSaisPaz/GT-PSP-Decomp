/* GT PSP EBOOT 0x0012e4ec - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_0012e4ec_param(u32 value, s32 value_b, s32 value_c, s32 value_d)
{
    (void)value;
    if (value_b < value_c) {
        value_b = value_c;
    }
    if (value_d < value_b) {
        value_b = value_d;
    }
    return value_b;
}
