/* GT PSP EBOOT 0x000d1fa4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d1fa4_op(u32 value, u32 value_b)
{
    u64 code = r2_ext_0012d014(value_b);
    r2_ext_000d1ed0(gt_ptr_from_u32(value), 0, (u32) code, (u32) (code >> 32), 0);
    return;
}
