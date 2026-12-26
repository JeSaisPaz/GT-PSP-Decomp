/* GT PSP EBOOT 0x0012971c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_0012971c_store_undefined1_0x15d(R2LeafPObjJ *self, R2LeafPObjJ *other, R2LeafPObjJ *third)
{
    other->u8_11d = self->u8_15d;
    other->u16_11e = third->u16_0;
    return;
}
