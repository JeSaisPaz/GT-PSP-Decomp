/* GT PSP EBOOT 0x000fa5b4 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000fa5b4_get_int_0x20(R2HoldRef2 *self, s32 value)
{
    s32 value_b;
    R2HoldObjC  *object;
    u32 value_c;
    value_c = 0;
    if ((((GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, self->object)->ptr_20) != 0) && (object = GT_LOAD_P(R2HoldObjC, GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, GT_LOAD_P(R2HoldObjB, self->object)->ptr_20)->ptr_48)->ptr_18), object != 0)) && ((value << 1) < (s32)(u32)object->u16_10)) && (value_b = (s32)GT_LOAD_P(R2HoldObjB, object->ptr_30)[value].s16_2c, value_b < (s32)(u32)object->u16_28)) {
        value_c = GT_LOAD_P(u32, object->ptr_a4)[value_b];
    }
    return value_c;
}
