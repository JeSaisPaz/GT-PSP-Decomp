/* GT PSP EBOOT 0x000d0db8 - holder leaf operation */
#include "r2_leaf_holder.h"
s32 r2_leafh_000d0db8_get_char_0x54(R2HoldRef1 *self)
{
    return (s8)GT_LOAD_P(R2HoldObjA, self->object)->u8_54 != '\0';
}
