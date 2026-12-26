/* GT PSP EBOOT 0x000e111c - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000e111c_get_int_0x548(R2HoldRef1 *self)
{
    s32 value;
    u32 value_b;
    value = GT_LOAD_P(R2HoldObjA, self->object)->s32_548;
    value_b = 1;
    if ((value == -1) || (value != GT_LOAD_P(R2HoldObjA, self->object)->s32_54c)) {
        value_b = 0;
    }
    return value_b;
}
