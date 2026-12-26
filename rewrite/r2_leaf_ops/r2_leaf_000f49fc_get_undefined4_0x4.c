/* GT PSP EBOOT 0x000f49fc - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000f49fc_get_undefined4_0x4(R2LeafOpObjW *self, s32 value, u32 offset)
{
    return self->arr_u32_4[((value * 2) + offset)];
}
