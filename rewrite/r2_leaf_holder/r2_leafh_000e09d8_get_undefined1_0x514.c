/* GT PSP EBOOT 0x000e09d8 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000e09d8_get_undefined1_0x514(R2HoldRef1 *self)
{
    return (u8) (GT_LOAD_P(R2HoldObjA, self->object)->u8_514);
}
