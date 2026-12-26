/* GT PSP EBOOT 0x00102304 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
float r2_leafp_00102304_op(R2LeafPObjB *self, R2LeafPObjB *other)
{
    return (((r2_bits_f32((u32)self->u32_0) * r2_bits_f32((u32)other->u32_0)) + (r2_bits_f32((u32)self->u32_4) * r2_bits_f32((u32)other->u32_4))) + (r2_bits_f32((u32)self->u32_8) * r2_bits_f32((u32)other->u32_8))) + r2_bits_f32((u32)self->u32_c);
}
