/* GT PSP EBOOT 0x000f0a90 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000f0a90_store_undefined1_0x824(R2HoldRef1 *self)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u8_824 = 1;
    return;
}
