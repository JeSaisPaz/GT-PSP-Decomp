/* GT PSP EBOOT 0x000f0a84 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000f0a84_store_undefined4_0x820(R2HoldRef1 *self, u32 value)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u32_820 = value;
    return;
}
