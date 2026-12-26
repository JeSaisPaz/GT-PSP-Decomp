/* GT PSP EBOOT 0x000c7454 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000c7454_op(u32 value)
{
    s32 value_b;
    value_b = r2_ext_000c7430(value, 0);
    return value_b != 0;
}
