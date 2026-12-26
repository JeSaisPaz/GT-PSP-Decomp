/* GT PSP EBOOT 0x00113fac - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_00113fac_param(u32 value, R2CallObjR *self, s32 value_b)
{
    r2_ext_001241b8(gt_ptr_from_u32(value), gt_ptr_from_u32(self->arr_u32_8[value_b]));
    return value;
}
