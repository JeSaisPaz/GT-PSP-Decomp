/* GT PSP EBOOT 0x000d60ac - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d60ac_op(u32 value, u32 value_b)
{
    (void)value;
    r2_ext_000e03c0(value_b);
    return;
}
