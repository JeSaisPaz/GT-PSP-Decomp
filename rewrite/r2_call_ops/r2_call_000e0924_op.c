/* GT PSP EBOOT 0x000e0924 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000e0924_op(void)
{
    u32 value;
    value = thunk_FUN_00305314();
    value = r2_ext_0030580c(gt_ptr_from_u32(value));
    return r2_ext_00304ac0(gt_ptr_from_u32(value));
}
