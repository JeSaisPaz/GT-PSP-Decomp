/* GT PSP EBOOT 0x00129700 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00129700_store_undefined1_0x153(R2LeafOpObjAE *self, R2LeafOpObjAE *other)
{
    other->u8_5 = self->u8_153;
    other->u8_6 = self->u8_154;
    return;
}
