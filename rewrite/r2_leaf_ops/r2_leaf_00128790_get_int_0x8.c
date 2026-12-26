/* GT PSP EBOOT 0x00128790 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_00128790_get_int_0x8(R2LeafOpObjY *self, s32 value)
{
    return self->s32_8 + (value * 0x240);
}
