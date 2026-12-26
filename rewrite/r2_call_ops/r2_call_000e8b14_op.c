/* GT PSP EBOOT 0x000e8b14 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000e8b14_op(u32 value, u32 value_b)
{
    (void)value;
    r2_ext_00305c54(gt_ptr_from_u32(value_b));
    return;
}
