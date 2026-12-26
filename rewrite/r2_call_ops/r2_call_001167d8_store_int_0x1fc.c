/* GT PSP EBOOT 0x001167d8 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_001167d8_store_int_0x1fc(R2CallObjL *self, s32 value)
{
    u32 value_b;
    float value_c;
    self->s32_1fc = value;
    if (value < 1) {
        r2_ext_001167cc(3.0f, 25.0f, gt_ptr_from_u32(self->u32_1f8));
        value_b = self->u32_1f8;
        value_c = r2_ext_00116698(gt_ptr_from_u32(value_b));
        r2_ext_001166a0(value_c, 0.0f, gt_ptr_from_u32(value_b));
        return;
    }
    r2_ext_001167cc(1.0f, 5.0f, gt_ptr_from_u32(self->u32_1f8));
    return;
}
