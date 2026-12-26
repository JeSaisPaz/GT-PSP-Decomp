/* GT PSP EBOOT 0x000b757c - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000b757c_store_ushort_0x68(R2LeafPObjC *self)
{
    self->u16_68 = (u16)((((u32)self->u16_68 * 0x41c64e6d) + 0x3039) >> 0x10) & 0x7fff;
    return;
}
