/* GT PSP EBOOT 0x000b6db4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000b6db4_store_undefined1_0xe(R2CallObjD *self, R2CallObjD *other, u32 value_word)
{
    u8 value = (u8) value_word;
    r2_ext_000b6628(self, other);
    if (value != '\0') {
        self->u8_e = other->u8_38;
        self->u8_f = other->u8_38;
    }
    return;
}
