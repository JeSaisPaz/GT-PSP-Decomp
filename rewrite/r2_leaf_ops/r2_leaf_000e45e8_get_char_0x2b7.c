/* GT PSP EBOOT 0x000e45e8 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e45e8_get_char_0x2b7(R2LeafOpObjO *self)
{
    s32 value;
    u8 flag;
    flag = self->u8_2b7;
    if (((GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4) != 0) && ((s32)self->u32_1c == 1)) && ((value = flag == '\0', flag = '\x01', value || ((s8)GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4)->u8_3 == '\0')))) {
        flag = '\0';
    }
    return flag;
}
