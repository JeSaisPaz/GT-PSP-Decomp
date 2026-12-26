/* GT PSP EBOOT 0x00126614 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00126614_op(s32 value, u32 value_b)
{
    r2_ext_00126604(gt_ptr_from_u32(value + 4));
    r2_ext_0012658c(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b));
    return;
}
