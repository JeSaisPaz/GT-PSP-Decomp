/* GT PSP EBOOT 0x000f4a14 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000f4a14_get_char_0x24(R2LeafOpObjW *self, u32 offset)
{
    return (s32)self->arr_s8_24[offset];
}
