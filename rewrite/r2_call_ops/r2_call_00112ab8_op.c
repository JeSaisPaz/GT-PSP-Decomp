/* GT PSP EBOOT 0x00112ab8 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00112ab8_op(s32 value)
{
    r2_ext_00106fc0(gt_ptr_from_u32(value + 4));
    return;
}
