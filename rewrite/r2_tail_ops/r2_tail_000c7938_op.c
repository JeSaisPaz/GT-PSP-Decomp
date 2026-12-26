/* GT PSP EBOOT 0x000c7938 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000c7938_op(void)
{
    s32 value;
    value = r2_ext_000c7360(0);
    return value + 0x61c;
}
