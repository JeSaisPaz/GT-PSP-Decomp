/* GT PSP EBOOT 0x000d0dc8 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000d0dc8_store_undefined1_0x54(R2HoldRef1 *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(R2HoldObjA, self->object)->u8_54 = value;
    return;
}
