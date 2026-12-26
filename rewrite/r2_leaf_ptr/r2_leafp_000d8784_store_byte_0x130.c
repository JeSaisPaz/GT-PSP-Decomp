/* GT PSP EBOOT 0x000d8784 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000d8784_store_byte_0x130(R2LeafPObjH *self, s32 value)
{
    u32 value_b;
    u32 value_c;
    if (-1 < value) {
        value_c = 0;
        do {
            value_b = value_c & 0x1f;
            value_c = value_c + 1;
            GT_LOAD_P(R2LeafPObjH, self->ptr_130)->u8_e = (u8)(1 << value_b) | GT_LOAD_P(R2LeafPObjH, self->ptr_130)->u8_e;
        } while ((s32)value_c <= value);
    }
    return;
}
