/* GT PSP EBOOT 0x000d6170 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d6170_get_ushort_0x138(R2CallObjK *self, s32 value)
{
    s32 value_b;
    if (-1 < value) {
        value_b = r2_ext_000d5f80(self);
        if (value < value_b) {
            return (u32)GT_LOAD_P(u16, self->ptr_138)[value];
        }
    }
    return 0xffffffff;
}
