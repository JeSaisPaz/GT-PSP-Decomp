/* GT PSP EBOOT 0x0010d278 - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_0010d278_store_undefined1_0x2f(R2HoldRef3 *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(R2HoldObjE, self->object)->u8_2f = value;
    return;
}
