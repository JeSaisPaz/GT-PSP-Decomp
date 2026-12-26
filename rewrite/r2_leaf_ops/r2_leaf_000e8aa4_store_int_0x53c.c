/* GT PSP EBOOT 0x000e8aa4 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e8aa4_store_int_0x53c(R2LeafOpObjQ *self)
{
    self->s32_53c = (self->s32_53c + 1) % 0x20;
    return;
}
