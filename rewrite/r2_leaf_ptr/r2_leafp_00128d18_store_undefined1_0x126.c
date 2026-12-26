/* GT PSP EBOOT 0x00128d18 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_00128d18_store_undefined1_0x126(R2LeafPObjV *self, R2LeafPObjV *other, R2LeafPObjV *third)
{
    other->u8_12c = third->u8_12;
    other->u8_12d = third->u8_13;
    other->u8_12a = self->u8_126;
    other->u8_128 = third->u8_10;
    other->u8_129 = third->u8_11;
    other->u16_ba = third->u16_2;
    other->u16_174 = third->u16_4;
    other->u16_176 = third->u16_6;
    other->u16_164 = third->u16_8;
    other->u16_166 = third->u16_a;
    other->u16_b8 = third->u16_0;
    return;
}
