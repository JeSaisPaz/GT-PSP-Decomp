/* GT PSP EBOOT 0x000d64c8 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_000d64c8_get_byte_0x130(R2LeafPObjH *self, u32 value)
{
    return ((s32)(u32)GT_LOAD_P(R2LeafPObjH, self->ptr_130)->u8_e >> (value & 0x1f)) & 1;
}
