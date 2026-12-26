/* GT PSP EBOOT 0x00104ef0 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00104ef0_op(s32 value, u32 value_b)
{
    r2_ext_003d1b0c(value_b, gt_ptr_from_u32(value + 0xc));
    return;
}
