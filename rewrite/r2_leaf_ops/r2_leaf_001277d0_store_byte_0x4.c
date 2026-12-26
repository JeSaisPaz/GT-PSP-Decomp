/* GT PSP EBOOT 0x001277d0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_001277d0_store_byte_0x4(R2LeafOpObjAF *self)
{
    self->u8_4 = self->u8_4 ^ 1;
    return;
}
