/* GT PSP EBOOT 0x000e44e4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000e44e4_op(s32 value, u32 value_b)
{
    r2_ext_000cc918(gt_ptr_from_u32(value + 0x30));
    r2_ext_000e44b8(gt_ptr_from_u32(value), value_b, 0xffffffff, 0xffffffff);
    return;
}
