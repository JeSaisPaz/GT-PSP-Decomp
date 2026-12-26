/* GT PSP EBOOT 0x000d71b0 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000d71b0_get_short_0x140(R2CallObjN *self, s32 value)
{
    s32 value_b;
    if (-1 < value) {
        value_b = r2_ext_000d5f80(self);
        if (value < value_b) {
            return (s32)(s16)GT_LOAD_P(u16, self->ptr_140)[value];
        }
    }
    return -1;
}
