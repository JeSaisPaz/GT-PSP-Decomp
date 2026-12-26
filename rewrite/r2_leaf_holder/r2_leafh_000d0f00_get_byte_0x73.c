/* GT PSP EBOOT 0x000d0f00 - holder leaf operation */
#include "r2_leaf_holder.h"
float r2_leafh_000d0f00_get_byte_0x73(R2HoldRef1 *self, s32 value)
{
    if (value == 1) {
        return (float)GT_LOAD_P(R2HoldObjA, self->object)->u8_73;
    }
    return (float)GT_LOAD_P(R2HoldObjA, self->object)->u8_6f;
}
