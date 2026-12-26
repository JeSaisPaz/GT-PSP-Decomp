/* GT PSP EBOOT 0x00128dd4 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00128dd4_store_undefined1_0x148(R2LeafOpObjAE *self, R2LeafOpObjAE *other, R2LeafOpObjAE *third)
{
    other->u8_168 = third->u8_3;
    other->u8_169 = third->u8_f;
    other->u8_16a = self->u8_148;
    other->u8_16b = self->u8_149;
    other->u8_16c = self->u8_14a;
    other->u8_16d = self->u8_14b;
    other->u8_16e = self->u8_14c;
    other->u8_16f = self->u8_14d;
    return;
}
