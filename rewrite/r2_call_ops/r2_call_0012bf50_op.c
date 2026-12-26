/* GT PSP EBOOT 0x0012bf50 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012bf50_op(u32 value, u32 value_b)
{
    u32 value_c;
    u64 code;
    value_c = r2_ext_001323fc();
    code = r2_ext_001324ac(value_c, value_b, 0);
    return r2_ext_0012bce0(gt_ptr_from_u32(value), 0, (u32) code, (u32) (code >> 32));
}
