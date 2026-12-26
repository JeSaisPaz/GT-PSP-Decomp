/* GT PSP EBOOT 0x000cde14 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000cde14_op(s32 value)
{
    s32 value_b;
    s32 value_c;
    value_c = 0;
    value_b = value + 0x238;
    r2_ext_000cdd90(value + 0x22c);
    do {
        value_c = value_c + 1;
        r2_ext_000cdd90(value_b);
        value_b = value_b + 0xc;
    } while (value_c != 0x10);
    r2_ext_000cdd90(value + 0x2f8);
    return;
}
