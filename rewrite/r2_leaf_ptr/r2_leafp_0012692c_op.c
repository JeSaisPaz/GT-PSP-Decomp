/* GT PSP EBOOT 0x0012692c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_0012692c_op(s32 value)
{
    s32 value_b;
    s32 value_c;
    value_c = value + 2;
    if (value < 0) {
        value_c = value + -2;
    }
    value_c = value_c >> 2;
    value_b = 0x1fff < value_c;
    if (value_c < -0x2000) {
        value_c = -0x2000;
    }
    if (value_b) {
        value_c = 0x2000;
    }
    return value_c;
}
