/* GT PSP EBOOT 0x000cc9cc - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000cc9cc_get_char_0x27(R2LeafOpObjJ *self)
{
    u32 value;
    value = 0x481907ff;
    if ((s8)self->u8_27 != '\0') {
        value = self->u32_194;
    }
    return value;
}
