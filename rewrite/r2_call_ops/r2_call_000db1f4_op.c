/* GT PSP EBOOT 0x000db1f4 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000db1f4_op(u32 value, u32 value_b, u32 value_c)
{
    u32 value_d;
    (void)value;
    (void)value_b;
    value_d = r2_ext_000db13c(gt_ptr_from_u32(value), value_b);
    return gt_ptr_from_u32(r2_ext_000cd76c(gt_ptr_from_u32(value_d), gt_ptr_from_u32(value_c)));
}
