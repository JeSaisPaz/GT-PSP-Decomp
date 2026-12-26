/* GT PSP EBOOT 0x000e072c - holder leaf operation */
#include "r2_leaf_holder.h"
u64 r2_leafh_000e072c_get_undefined8_0x468(R2HoldRef1 *self, s32 value)
{
    return GT_LOAD_P(R2HoldObjA, self->object)->arr_u64_468[value];
}
