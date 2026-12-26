/* GT PSP EBOOT 0x000ecf68 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_000ecf68_get_byte_0x3(R2LeafPObjJ *self)
{
    u32 value;
    value = 0;
    if (((s16)self->u16_0 == 0) && ((value = 1, (((u8) (s8)self->s16_2) != '\0') || ((self->u8_3 & 8) == 0)))) {
        value = 0;
    }
    return value;
}
