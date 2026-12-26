/* GT PSP EBOOT 0x0010d26c - holder leaf operation */
#include "r2_leaf_holder.h"
void r2_leafh_0010d26c_store_undefined1_0x2c(R2HoldRef3 *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(R2HoldObjE, self->object)->u8_2c = value;
    return;
}
