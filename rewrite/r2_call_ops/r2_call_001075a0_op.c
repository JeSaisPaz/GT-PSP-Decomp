/* GT PSP EBOOT 0x001075a0 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_001075a0_op(u32 value)
{
    r2_ext_0010756c(gt_ptr_from_u32(value));
    r2_ext_001073d8(gt_ptr_from_u32(value));
    return;
}
