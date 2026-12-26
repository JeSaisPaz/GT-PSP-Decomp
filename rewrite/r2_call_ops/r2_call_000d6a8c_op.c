/* GT PSP EBOOT 0x000d6a8c - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d6a8c_op(s32 value)
{
    return r2_ext_000d1da8(gt_ptr_from_u32(value + 4));
}
