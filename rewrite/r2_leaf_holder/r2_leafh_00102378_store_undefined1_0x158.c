/* GT PSP EBOOT 0x00102378 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_00102378_store_undefined1_0x158(R2HoldRef1 *self)
{
    GT_LOAD_P(R2HoldObjA, self->object)->u8_158 = 1;
    return;
}
