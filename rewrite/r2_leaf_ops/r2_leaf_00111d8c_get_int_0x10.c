/* GT PSP EBOOT 0x00111d8c - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_00111d8c_get_int_0x10(R2LeafOpObjF *self)
{
    return (s32)self->u32_10 == 2;
}
