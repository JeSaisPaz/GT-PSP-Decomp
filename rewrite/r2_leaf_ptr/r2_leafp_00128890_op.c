/* GT PSP EBOOT 0x00128890 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u8* r2_leafp_00128890_op(R2LeafPObjT *self)
{
    self->u32_0 = 0x60;
    return (u8*)(r2_data_00486e9c);
}
