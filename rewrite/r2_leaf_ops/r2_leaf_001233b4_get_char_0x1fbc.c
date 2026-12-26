/* GT PSP EBOOT 0x001233b4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_001233b4_get_char_0x1fbc(R2LeafOpObjAD *self)
{
    u32 value;
    value = 1;
    if ((self->s8_1fbc != '\0') || (self->s8_1fbd != '\0')) {
        value = 0;
    }
    return value;
}
