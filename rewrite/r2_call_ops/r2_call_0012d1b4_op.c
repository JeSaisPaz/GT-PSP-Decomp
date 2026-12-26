/* GT PSP EBOOT 0x0012d1b4 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012d1b4_op(u32 value, u32 value_b, u32 value_c)
{
    return r2_ext_0012d0a0(0x22, value, gt_ptr_from_u32(value_b), value_c);
}
