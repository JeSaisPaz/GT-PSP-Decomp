/* GT PSP EBOOT 0x000d1e80 - holder leaf operation */
#include "r2_leaf_holder.h"
u64 r2_leafh_000d1e80_get_uint_0x28(R2HoldRef1 *self)
{
    u32 value;
    u32 value_b;
    value = GT_LOAD_P(R2HoldObjA, self->object)->u32_28;
    value_b = GT_LOAD_P(R2HoldObjA, self->object)->u32_2c;
    return r2_concat44((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18), (((value_b << 0x18) | (((value_b >> 8) & 0xff) << 0x10)) | (((value_b >> 0x10) & 0xff) << 8)) | (value_b >> 0x18));
}
