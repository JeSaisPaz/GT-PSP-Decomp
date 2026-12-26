/* GT PSP EBOOT 0x0012e494 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012e494_op(u32 value, u32 value_b)
{
    s32 value_c;
    value_c = r2_ext_00332170(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b), 0x180);
    return value_c == 0;
}
