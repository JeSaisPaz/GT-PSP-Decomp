/* GT PSP EBOOT 0x000e0b08 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0b08_store_undefined4_0xb0(R2HoldRef1 *self, u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u32_b0 = value;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_b4 = value_b;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_b8 = value_c;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_bc = value_d;
    GT_LOAD_P(R2HoldObjA, self->object)->u32_c0 = value_e;
    return;
}
