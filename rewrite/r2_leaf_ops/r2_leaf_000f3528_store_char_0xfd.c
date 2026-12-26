/* GT PSP EBOOT 0x000f3528 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000f3528_store_char_0xfd(R2LeafOpObjV *self, s32 value)
{
    u8 flag;
    s32 value_b;
    if (((u8) self->s8_fd) != '\0') {
        self->s8_fd = ((u8) self->s8_fd) + -1;
        value_b = self->u8_fc + 1;
        flag = (u8)value_b;
        if (value <= value_b) {
            flag = 0;
        }
        self->u8_fc = flag;
    }
    return;
}
