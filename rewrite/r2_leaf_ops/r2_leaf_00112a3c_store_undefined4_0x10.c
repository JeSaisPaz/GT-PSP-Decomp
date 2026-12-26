/* GT PSP EBOOT 0x00112a3c - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00112a3c_store_undefined4_0x10(R2LeafOpObjF *self)
{
    self->u32_10 = self->u32_14;
    self->u32_14 = self->u32_c;
    return;
}
