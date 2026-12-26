/* GT PSP EBOOT 0x000caa34 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000caa34_store_undefined4_0xe8(R2LeafOpObjI *self)
{
    self->u32_e8 = 0x3f800000;
    self->u32_130 = 0x78;
    self->u32_134 = 0;
    self->u32_128 = 0;
    self->u32_12c = 0;
    self->u32_138 = 0;
    self->u32_13c = 0;
    return;
}
