/* GT PSP EBOOT 0x000b75a0 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000b75a0_store_ushort_0x6a(R2LeafPObjC *self)
{
    self->u16_6a = (u16)((((u32)self->u16_6a * 0x41c64e6d) + 0x3039) >> 0x10) & 0x7fff;
    return;
}
