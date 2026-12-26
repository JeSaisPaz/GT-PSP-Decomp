/* GT PSP EBOOT 0x0010d56c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0010d56c_op(R2LeafPObjK *self, float value)
{
    self->u8_14 = 1;
    self->u32_10 = 0x3f000000;
    self->u32_0 = r2_f32_bits(value);
    self->u32_4 = 0;
    self->u32_8 = 0;
    self->u32_c = 0;
    return;
}
