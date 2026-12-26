/* GT PSP EBOOT 0x000ccad8 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000ccad8_store_char_0x24(R2LeafOpObjJ *self)
{
    if (((u8) self->s8_24) != '\0') {
        self->u8_199 = self->u8_198;
        if (self->u8_198 < 2) {
            self->u8_198 = 0;
            return;
        }
        self->u8_198 = 1;
    }
    return;
}
