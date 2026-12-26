/* GT PSP EBOOT 0x00127428 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_00127428_get_uint_0x4(R2LeafPObjO *self, u32 value)
{
    return (self->u32_4 & (1 << (value & 0x1f))) != 0;
}
