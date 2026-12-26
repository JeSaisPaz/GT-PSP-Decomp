/* GT PSP EBOOT 0x000e0bbc - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_000e0bbc_store_undefined1_0x52a(R2HoldRef1 *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(R2HoldObjA, self->object)->u8_52a = value;
    return;
}
