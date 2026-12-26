/* GT PSP EBOOT 0x000eb814 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000eb814_op(R2LeafPObjI *self, R2LeafPObjI *other)
{
    self->u8_0 = other->u8_2c;
    self->u8_1 = other->u8_2d;
    return;
}
