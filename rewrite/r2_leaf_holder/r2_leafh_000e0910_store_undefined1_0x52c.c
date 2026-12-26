/* GT PSP EBOOT 0x000e0910 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0910_store_undefined1_0x52c(R2HoldRef1 *self)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u8_52c = 0;
    GT_LOAD_P(R2HoldObjA, self->object)->u8_527 = 0;
    return;
}
