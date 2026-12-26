/* GT PSP EBOOT 0x000e10f4 - holder leaf operation */
#include "r2_leaf_holder.h"
s32 r2_leafh_000e10f4_get_int_0x548(R2HoldRef1 *self)
{
    s32 value;
    s32 value_b;
    value = GT_LOAD_P(R2HoldObjA, self->object)->s32_548;
    value_b = 0;
    if (value != -1) {
        value_b = value == GT_LOAD_P(R2HoldObjA, self->object)->s32_54c;
    }
    return value_b;
}
