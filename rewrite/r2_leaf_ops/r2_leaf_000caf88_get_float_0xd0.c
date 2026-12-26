/* GT PSP EBOOT 0x000caf88 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000caf88_get_float_0xd0(R2LeafOpObjA *self)
{
    return r2_bits_f32((u32)self->u32_d0) + r2_bits_f32((u32)self->u32_d4);
}
