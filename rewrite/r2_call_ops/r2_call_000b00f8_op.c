/* GT PSP EBOOT 0x000b00f8 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000b00f8_op(u32 value)
{
    r2_ext_000b0080(gt_ptr_from_u32(value), 0);
    return;
}
