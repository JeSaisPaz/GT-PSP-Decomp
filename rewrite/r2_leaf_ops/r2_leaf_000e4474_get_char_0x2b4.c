/* GT PSP EBOOT 0x000e4474 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000e4474_get_char_0x2b4(R2LeafOpObjO *self)
{
    u32 value;
    value = 0;
    if ((s8)self->u8_2b4 != '\0') {
        if (self->s32_1fc < -1) {
            if (((s8)self->u8_14 != '\0') && (((u8) self->s8_15) != '\0')) {
                value = 1;
            }
        } else {
            value = 1;
        }
    }
    return value;
}
