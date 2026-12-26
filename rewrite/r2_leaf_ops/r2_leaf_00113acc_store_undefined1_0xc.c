/* GT PSP EBOOT 0x00113acc - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00113acc_store_undefined1_0xc(R2LeafOpObjAC *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(R2LeafOpObjAC, self->ptr_c)->u8_1fc7 = value;
    return;
}
