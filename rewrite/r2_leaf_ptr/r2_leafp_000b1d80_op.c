/* GT PSP EBOOT 0x000b1d80 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_000b1d80_op(R2LeafPObjA *self, R2LeafPObjA *other)
{
    return (s16)self->u16_0 != (s16)other->u16_0;
}
