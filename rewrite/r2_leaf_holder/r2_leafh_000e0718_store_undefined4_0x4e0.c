/* GT PSP EBOOT 0x000e0718 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0718_store_undefined4_0x4e0(R2HoldRef1 *self, u32 value, u32 value_b)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u32_4e0 = value;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_4e4 = value_b;
    return;
}
