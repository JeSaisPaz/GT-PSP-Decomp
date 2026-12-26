/* GT PSP EBOOT 0x000e0c08 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_000e0c08_op(R2LeafPObjG *self, s32 value)
{
    return ((value * 0x90) + (s32)self->u32_0) + 0x218;
}
