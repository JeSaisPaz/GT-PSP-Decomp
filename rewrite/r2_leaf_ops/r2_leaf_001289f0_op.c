/* GT PSP EBOOT 0x001289f0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_001289f0_op(u32 value, R2LeafOpObjY *self, R2LeafOpObjAF *other)
{
    (void)value;
    self->u8_178 = other->u8_3;
    self->u8_179 = other->u8_4;
    self->u8_17a = other->u8_5;
    return;
}
