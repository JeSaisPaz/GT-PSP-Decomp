/* GT PSP EBOOT 0x000d60cc - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d60cc_store_uint_0xa0(R2CallObjK *self, u32 value, u32 value_b, s32 value_c)
{
    s64 pair;
    (void)value;
    if (value_c < 0) {
        value_b = self->u32_a0;
        value_c = self->s32_a4;
    }
    pair = r2_ext_000d5c70(self);
    self->s64_a8 = pair + r2_concat44((s32)(((u64)value_b * 1000) >> 0x20) + (value_c * 1000), (s32)((u64)value_b * 1000));
    return;
}
