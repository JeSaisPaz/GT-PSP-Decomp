/* GT PSP EBOOT 0x000b1d38 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000b1d38_get_float_0x44(R2LeafOpObjA *self, R2LeafOpObjA *other)
{
    return r2_bits_f32((u32)self->u32_44) < r2_bits_f32((u32)other->u32_44);
}
