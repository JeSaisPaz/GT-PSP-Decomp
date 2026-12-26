/* GT PSP EBOOT 0x001288c8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u8* r2_leafp_001288c8_op(R2LeafPObjT *self)
{
    self->u32_0 = 0x72;
    return r2_data_00486b0c;
}
