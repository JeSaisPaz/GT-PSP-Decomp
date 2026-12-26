/* GT PSP EBOOT 0x000e0860 - holder leaf operation */
#include "r2_leaf_holder.h"
u64 r2_leafh_000e0860_get_undefined8_0x488(R2HoldRef1 *self, s32 value)
{
    return GT_LOAD_P(R2HoldObjA, self->object)->arr_u64_488[value];
}
