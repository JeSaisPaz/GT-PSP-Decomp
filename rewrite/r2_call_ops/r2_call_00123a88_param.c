/* GT PSP EBOOT 0x00123a88 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_00123a88_param(u32 value, u32 value_b)
{
    r2_ext_00123a0c(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value));
    thunk_FUN_0034cd70(value);
    return value;
}
