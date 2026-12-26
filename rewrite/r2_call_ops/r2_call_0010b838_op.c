/* GT PSP EBOOT 0x0010b838 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_0010b838_op(u32 value, u32 value_b, u32 value_c, u32 value_d)
{
    (void)value_c;
    r2_ext_0010b664(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_d));
    r2_ext_002b4774(gt_ptr_from_u32(value_b), 0);
    return gt_ptr_from_u32(r2_ext_002b4768(30.0f, gt_ptr_from_u32(value_b)));
}
