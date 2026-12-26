/* GT PSP EBOOT 0x00111d9c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_00111d9c_get_int_0x10(R2LeafOpObjF *self)
{
    u32 value;
    value = 8;
    if ((s32)self->u32_10 != 2) {
        value = 5;
    }
    return value;
}
