/* GT PSP EBOOT 0x001169e0 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_001169e0_param(u32 value, R2CallObjL *self)
{
    r2_ext_001169b4(gt_ptr_from_u32(value), gt_ptr_from_u32(self->u32_1f8));
    return value;
}
