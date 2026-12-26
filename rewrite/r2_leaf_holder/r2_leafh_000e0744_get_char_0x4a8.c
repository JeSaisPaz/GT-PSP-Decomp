/* GT PSP EBOOT 0x000e0744 - holder leaf operation */
#include "r2_leaf_holder.h"
s32 r2_leafh_000e0744_get_char_0x4a8(R2HoldRef1 *self, u32 offset)
{
    return (s32)GT_LOAD_P(R2HoldObjA, self->object)->arr_s8_4a8[offset];
}
