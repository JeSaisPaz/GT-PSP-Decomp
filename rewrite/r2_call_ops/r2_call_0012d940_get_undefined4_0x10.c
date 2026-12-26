/* GT PSP EBOOT 0x0012d940 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_0012d940_get_undefined4_0x10(R2CallObjM *self, u32 value)
{
  (void) value;
    u32 value_b;
    value_b = r2_ext_001323fc();
    return gt_ptr_from_u32(r2_ext_001325f8(value_b, ((u64) (u32) (self->u32_14) << 32) | (u32) (self->u32_10)));
}
