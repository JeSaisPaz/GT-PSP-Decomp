/* GT PSP EBOOT 0x000ac4f4 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000ac4f4_op(u32 value, u32 value_b)
{
    u8 flag[16];
    r2_ext_0038fcd8(value, value_b, flag);
    return value;
}
