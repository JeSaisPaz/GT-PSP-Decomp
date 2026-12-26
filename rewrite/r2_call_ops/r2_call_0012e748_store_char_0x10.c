/* GT PSP EBOOT 0x0012e748 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012e748_store_char_0x10(R2CallObjV *self, s32 value)
{
    s32 value_b;
    value_b = r2_ext_0012e73c(self);
    if (value < value_b) {
        self->s8_10 = (s8)value;
    }
    return value < value_b;
}
