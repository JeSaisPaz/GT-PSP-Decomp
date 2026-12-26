/* GT PSP EBOOT 0x00127538 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_00127538_op(u32 value, u32 value_b)
{
    s32 value_c;
    value_c = r2_ext_00332170(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b), 0x20);
    return value_c == 0;
}
