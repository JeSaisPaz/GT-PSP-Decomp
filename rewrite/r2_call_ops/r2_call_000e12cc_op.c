/* GT PSP EBOOT 0x000e12cc - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000e12cc_op(u32 value, R2CallObjO *self)
{
    s32 value_b;
    (void)value;
    value_b = r2_ext_000e111c(gt_ptr_from_u32(value));
    if (value_b == 0) {
        self->u8_19 = 0;
    } else {
        self->u8_19 = 1;
    }
    return;
}
