/* GT PSP EBOOT 0x0012dca0 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012dca0_store_undefined4_0x10(R2CallObjM *self, u32 value, u32 value_b, u32 value_c)
{
  (void) value;
    u32 value_d;
    s32 value_e;
    value_d = r2_ext_001323fc();
    value_e = r2_ext_001328dc(value_d, ((u64) (u32) (value_c) << 32) | (u32) (value_b));
    if (value_e != 0) {
        self->u32_10 = value_b;
        self->u32_14 = value_c;
    }
    return value_e != 0;
}
