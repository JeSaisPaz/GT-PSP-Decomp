/* GT PSP EBOOT 0x0012378c - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012378c_get_undefined4_0x1f70(R2LeafOpObjAD *self, s32 value)
{
    return self->arr_u32_1f70[value];
}
