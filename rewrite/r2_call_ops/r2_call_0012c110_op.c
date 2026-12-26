/* GT PSP EBOOT 0x0012c110 - call leaf operation */
#include "r2_call_ops.h"
u64 r2_call_0012c110_op(u32 value)
{
    u32 value_b;
    value_b = r2_ext_001323fc();
    return r2_ext_001324ac(value_b, value, 0x26);
}
