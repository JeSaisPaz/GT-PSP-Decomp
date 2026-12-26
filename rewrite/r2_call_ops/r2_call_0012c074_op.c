/* GT PSP EBOOT 0x0012c074 - call leaf operation */
#include "r2_call_ops.h"
u64 r2_call_0012c074_op(u32 value, u32 value_b)
{
    u32 value_c;
    value_c = r2_ext_001323fc();
    return r2_ext_001324ac(value_c, value_b, value);
}
