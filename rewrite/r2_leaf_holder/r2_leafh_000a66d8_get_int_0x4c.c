/* GT PSP EBOOT 0x000a66d8 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000a66d8_get_int_0x4c(R2HoldRef2 *self)
{
    u32 value;
    value = 0;
    if (GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, self->object)->ptr_4c) != 0) {
        value = GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, self->object)->ptr_4c)->u32_10;
    }
    return value;
}
