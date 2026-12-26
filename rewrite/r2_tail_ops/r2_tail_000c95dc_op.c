/* GT PSP EBOOT 0x000c95dc - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000c95dc_op(u32 value)
{
    s32 value_b;
    s32 value_c;
    value_b = 0;
    do {
        value_c = value_b + 1;
        r2_ext_000c92fc(value, value_b);
        value_b = value_c;
    } while (value_c != 0x24);
    return;
}
