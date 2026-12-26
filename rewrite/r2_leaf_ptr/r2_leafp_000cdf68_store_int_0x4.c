/* GT PSP EBOOT 0x000cdf68 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000cdf68_store_int_0x4(R2LeafPObjF *self, s32 value)
{
    if ((s8)self->u8_0 != '\0') {
        self->u32_4 = (s32)self->u32_4 + value;
    }
    return;
}
