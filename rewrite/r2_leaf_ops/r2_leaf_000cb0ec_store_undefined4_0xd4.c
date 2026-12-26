/* GT PSP EBOOT 0x000cb0ec - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000cb0ec_store_undefined4_0xd4(R2LeafOpObjA *self)
{
    self->u32_d4 = 0;
    self->u32_b4 = 0;
    self->u32_b8 = 0;
    self->u32_bc = 0;
    self->u32_cc = 0;
    self->u32_d0 = 0;
    return;
}
