/* GT PSP EBOOT 0x000e0a30 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000e0a30_get_char_0x554(R2HoldRef1 *self)
{
    u32 value;
    value = 0;
    if ((GT_LOAD_P(R2HoldObjA, self->object)->s8_554 != '\0') || (GT_LOAD_P(R2HoldObjA, self->object)->s8_525 == '\0')) {
        value = 1;
    }
    return value;
}
