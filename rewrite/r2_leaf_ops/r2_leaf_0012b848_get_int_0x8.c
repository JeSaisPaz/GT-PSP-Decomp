/* GT PSP EBOOT 0x0012b848 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_0012b848_get_int_0x8(R2LeafOpObjAA *self, u32 value, s32 value_b, s32 value_c)
{
    s32 value_d;
    (void)value;
    value_d = 0;
    if (self->s32_8 == value_b) {
        value_d = self->s32_c == value_c;
    }
    return value_d;
}
