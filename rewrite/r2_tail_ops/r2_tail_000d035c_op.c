/* GT PSP EBOOT 0x000d035c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d035c_op(s32 value)
{
    s32 value_b;
    if ((value != 0) && (value_b = 3, value != (value + 0x78))) {
        value = value + 0x50;
        do {
            value_b = value_b + -1;
            r2_ext_00305290();
            value = value + -0x28;
        } while (value_b != 0);
    }
    return;
}
