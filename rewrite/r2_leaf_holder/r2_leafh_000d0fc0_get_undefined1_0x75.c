/* GT PSP EBOOT 0x000d0fc0 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000d0fc0_get_undefined1_0x75(R2HoldRef1 *self)
{
    return (u8) (GT_LOAD_P(R2HoldObjA, self->object)->u8_75);
}
