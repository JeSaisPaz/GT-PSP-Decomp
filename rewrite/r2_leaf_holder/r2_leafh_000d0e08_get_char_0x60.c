/* GT PSP EBOOT 0x000d0e08 - holder leaf operation */
#include "r2_leaf_holder.h"
s32 r2_leafh_000d0e08_get_char_0x60(R2HoldRef1 *self)
{
    return GT_LOAD_P(R2HoldObjA, self->object)->s8_60 != '\0';
}
