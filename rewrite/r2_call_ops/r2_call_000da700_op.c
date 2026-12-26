/* GT PSP EBOOT 0x000da700 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000da700_op(u32 value, u32 value_b)
{
    r2_ext_000da24c(gt_ptr_from_u32(value), 1, 0);
    return r2_ext_000d8d28(gt_ptr_from_u32(value), value_b);
}
