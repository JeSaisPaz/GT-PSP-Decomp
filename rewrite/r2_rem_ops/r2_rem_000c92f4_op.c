/* GT PSP EBOOT 0x000c92f4 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000c92f4_op(u32 value, u32 value_b, u32 value_c)
{
    (void)value_b;
    r2_tail_000c9208(value, (u32)((value_c)), value_c);
    return;
}
