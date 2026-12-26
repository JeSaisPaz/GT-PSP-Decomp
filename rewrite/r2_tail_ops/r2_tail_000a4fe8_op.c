/* GT PSP EBOOT 0x000a4fe8 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000a4fe8_op(R2TailObjA *self)
{
    s32 value;
    float amount;
    amount = 0.0f;
    if ((s32)self->u32_c != 0) {
        value = r2_ext_00145e8c((s32)self->u32_c);
        amount = (float)value;
    }
    return amount;
}
