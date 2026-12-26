/* GT PSP EBOOT 0x000e8ad0 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000e8ad0_op(u32 value, u32 value_b)
{
    u32 value_c;
    (void)value;
    value_c = thunk_FUN_00305314();
    value_c = r2_ext_0030580c(gt_ptr_from_u32(value_c));
    value_c = r2_ext_00304ac0(gt_ptr_from_u32(value_c));
    r2_ext_000d1028(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_c));
    return;
}
