/* GT PSP EBOOT 0x000a6758 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000a6758_get_int_0x54(R2HoldRef2 *self)
{
    u32 value;
    value = 0;
    if (GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, self->object)->ptr_54) != 0) {
        value = GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, self->object)->ptr_54)->u32_8;
    }
    return value;
}
