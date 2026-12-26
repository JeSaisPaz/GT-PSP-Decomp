/* GT PSP EBOOT 0x00121c7c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00121c7c_store_uint_0x10(R2LeafOpObjY *self, u32 value)
{
    self->u32_10 = self->u32_10 & ~value;
    return;
}
