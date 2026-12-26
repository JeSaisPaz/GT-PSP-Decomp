/* GT PSP EBOOT 0x00128778 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_00128778_get_int_0x4(R2LeafOpObjY *self, s32 value)
{
    return (s32)self->u32_4 + (value * 0x240);
}
