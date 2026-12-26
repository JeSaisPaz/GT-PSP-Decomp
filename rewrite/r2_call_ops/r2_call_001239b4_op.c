/* GT PSP EBOOT 0x001239b4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_001239b4_op(u32 value, u32 value_b)
{
    u32 value_c;
    (void)value;
    value_c = r2_ext_001237b4(gt_ptr_from_u32(value));
    r2_ext_00122ab8(gt_ptr_from_u32(value_c), gt_ptr_from_u32(value_b));
    return;
}
