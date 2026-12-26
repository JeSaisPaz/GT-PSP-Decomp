/* GT PSP EBOOT 0x000e0b34 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0b34_store_undefined4_0x4f4(R2HoldRef1 *self, u32 value, u32 value_b)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u32_4f4 = value;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_4f8 = value_b;
    return;
}
