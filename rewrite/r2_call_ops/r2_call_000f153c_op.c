/* GT PSP EBOOT 0x000f153c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000f153c_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e)
{
    (void)value_d;
    r2_ext_000f0ab8(gt_ptr_from_u32(value), value_b);
    r2_ext_000f0c70(gt_ptr_from_u32(value), value_b, value_c, gt_ptr_from_u32(value_e));
    return;
}
