/* GT PSP EBOOT 0x00102398 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_00102398_get_undefined1_0x158(R2HoldRef1 *self)
{
    return (u8) (GT_LOAD_P(R2HoldObjA, self->object)->u8_158);
}
