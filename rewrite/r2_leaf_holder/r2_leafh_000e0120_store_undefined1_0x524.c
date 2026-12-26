/* GT PSP EBOOT 0x000e0120 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0120_store_undefined1_0x524(R2HoldRef1 *self)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u8_524 = 0;
    return;
}
