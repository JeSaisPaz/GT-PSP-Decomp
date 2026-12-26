/* GT PSP EBOOT 0x000e49e4 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e49e4_store_char_0x13(R2LeafOpObjO *self)
{
    if (((s8)self->u8_13 != '\0') && ((s8)self->u8_14 != '\0')) {
        self->u8_14 = 0;
        self->u8_13 = 0;
    }
    return;
}
