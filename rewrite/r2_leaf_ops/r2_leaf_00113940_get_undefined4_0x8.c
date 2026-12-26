/* GT PSP EBOOT 0x00113940 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_00113940_get_undefined4_0x8(R2LeafOpObjAC *self, s32 value)
{
    return self->arr_u32_8[value];
}
