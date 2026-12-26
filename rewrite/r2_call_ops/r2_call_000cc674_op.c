/* GT PSP EBOOT 0x000cc674 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000cc674_op(s32 value)
{
    r2_ext_000cc4fc(gt_ptr_from_u32(value + 0x98), gt_ptr_from_u32(value + 0x88));
    r2_ext_000cc4f0(gt_ptr_from_u32(value + 0x88));
    return;
}
