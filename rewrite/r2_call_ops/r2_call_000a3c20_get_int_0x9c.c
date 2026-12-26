/* GT PSP EBOOT 0x000a3c20 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000a3c20_get_int_0x9c(R2CallObjA *self, u32 value2)
{
  (void) value2;
    s32 value;
    s32 value_b;
    value = r2_ext_002f169c(self, value2);
    value_b = -1;
    if (value != 0) {
        value_b = (value - self->s32_9c) >> 7;
    }
    return value_b;
}
