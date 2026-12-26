/* GT PSP EBOOT 0x0011c85c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0011c85c_op(u32 value, s32 value_b)
{
    (void)value;
    r2_ext_0034a648(gt_ptr_from_u32(value_b));
    r2_ext_0034a9d4(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_b + 0xc0));
    r2_ext_0034a9d4(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_b + 0x100));
    r2_ext_0034a9d4(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_b + 0x140));
    return;
}
