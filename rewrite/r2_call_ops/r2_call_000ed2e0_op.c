/* GT PSP EBOOT 0x000ed2e0 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000ed2e0_op(s32 value)
{
    r2_ext_000ed288(gt_ptr_from_u32(value));
    r2_ext_000ecfbc(gt_ptr_from_u32(value + 0x14));
    return;
}
