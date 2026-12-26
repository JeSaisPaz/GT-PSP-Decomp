/* GT PSP EBOOT 0x000a347c - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000a347c_get_uint_0x4(R2HoldRef1 *self)
{
    u32 value;
    value = GT_LOAD_P(R2HoldObjA, self->object)->u32_4;
    return (((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
}
