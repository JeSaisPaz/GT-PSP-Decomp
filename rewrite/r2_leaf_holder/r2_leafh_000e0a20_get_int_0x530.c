/* GT PSP EBOOT 0x000e0a20 - holder leaf operation */
#include "r2_leaf_holder.h"
s32 r2_leafh_000e0a20_get_int_0x530(R2HoldRef1 *self)
{
    return GT_LOAD_P(R2HoldObjA, self->object)->s32_530 != 0;
}
