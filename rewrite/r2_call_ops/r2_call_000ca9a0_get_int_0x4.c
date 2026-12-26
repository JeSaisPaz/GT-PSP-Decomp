/* GT PSP EBOOT 0x000ca9a0 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000ca9a0_get_int_0x4(R2CallObjE *self)
{
    u32 value;
    s32 value_b;
    value_b = (s32)self->u32_4;
    value = r2_ext_000d0fc0(gt_ptr_from_u32(value_b + 4));
    return r2_ext_000d8df8(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value));
}
