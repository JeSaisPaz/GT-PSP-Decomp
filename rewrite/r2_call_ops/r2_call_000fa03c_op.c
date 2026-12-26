/* GT PSP EBOOT 0x000fa03c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000fa03c_op(R2CallObjM *self, s32 value)
{
    r2_ext_000f9f98(self);
    self->u32_0 = value;
    if (value == 0) {
        return;
    }
    r2_ext_000f9fe0(gt_ptr_from_u32(value));
    return;
}
