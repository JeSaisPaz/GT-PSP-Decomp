/* GT PSP EBOOT 0x000f9a54 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u32 r2_leafp_000f9a54_get_uint_0x10(R2LeafPObjB *self)
{
    u32 value;
    value = self->u32_10;
    return (((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
}
