/* GT PSP EBOOT 0x000d5fd8 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d5fd8_op(void)
{
    s32 value;
    value = r2_ext_000ce090();
    return (value + 0xfU) & 0xfffffff0;
}
