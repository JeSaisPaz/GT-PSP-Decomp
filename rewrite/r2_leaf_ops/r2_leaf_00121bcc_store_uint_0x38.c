/* GT PSP EBOOT 0x00121bcc - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00121bcc_store_uint_0x38(R2LeafOpObjY *self, u32 value)
{
    self->u32_38 = ~value & self->u32_38;
    self->u32_30 = self->u32_30 & ~value;
    return;
}
