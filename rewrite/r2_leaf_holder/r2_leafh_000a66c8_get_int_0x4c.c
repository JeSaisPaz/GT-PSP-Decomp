/* GT PSP EBOOT 0x000a66c8 - holder leaf operation */
#include "r2_leaf_holder.h"
s32 r2_leafh_000a66c8_get_int_0x4c(R2HoldRef1 *self)
{
    return GT_LOAD_P(R2HoldObjA, self->object)->s32_4c != 0;
}
