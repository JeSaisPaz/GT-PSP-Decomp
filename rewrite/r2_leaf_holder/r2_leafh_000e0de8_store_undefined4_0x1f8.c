/* GT PSP EBOOT 0x000e0de8 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0de8_store_undefined4_0x1f8(R2HoldRef1 *self, u32 value, u32 value_b)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u32_1f8 = value;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_1fc = value_b;
    return;
}
