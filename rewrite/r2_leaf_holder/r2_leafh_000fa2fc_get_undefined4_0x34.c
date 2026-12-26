/* GT PSP EBOOT 0x000fa2fc - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000fa2fc_get_undefined4_0x34(R2HoldRef1 *self)
{
    return GT_LOAD_P(R2HoldObjA, self->object)->u32_34;
}
