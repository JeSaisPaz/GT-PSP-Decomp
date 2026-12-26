/* GT PSP EBOOT 0x000d6288 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d6288_get_uint_0xa8(R2CallObjL *self)
{
    u32 value;
    u32 value_b;
    u32 value_c;
    u32 value_d;
    u64 pair;
    value_c = self->u32_a8;
    value_d = self->u32_ac;
    value = 0;
    if ((value_c != 0) || (value_d != 0)) {
        pair = r2_ext_000d5c70(self);
        value_b = (u32)((u64)pair >> 0x20);
        value = 0;
        if ((value_d < value_b) || (((value_d == value_b) && (value_c < (u32)pair)))) {
            value = 1;
        }
    }
    return value;
}
