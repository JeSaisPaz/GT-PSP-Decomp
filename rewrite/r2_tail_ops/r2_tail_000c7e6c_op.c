/* GT PSP EBOOT 0x000c7e6c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000c7e6c_op(void)
{
    u32 value;
    s32 value_b;
    value_b = 0;
    do {
        value = r2_ext_000c7360(value_b);
        value_b = value_b + 1;
        r2_ext_000c7bc8(value);
    } while (value_b != 4);
    return;
}
