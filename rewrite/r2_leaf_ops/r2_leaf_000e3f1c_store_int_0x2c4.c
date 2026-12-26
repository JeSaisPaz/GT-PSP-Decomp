/* GT PSP EBOOT 0x000e3f1c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e3f1c_store_int_0x2c4(R2LeafOpObjO *self)
{
    s32 value;
    value = (s32)self->u32_2c4;
    if (value != 3) {
        self->u32_2c4 = 3;
        self->s32_4 = value;
        if (value == 1) {
            self->u8_19 = 1;
        }
    }
    return;
}
