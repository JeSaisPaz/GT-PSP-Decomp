/* GT PSP EBOOT 0x001269e4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_001269e4_store_short_0x8(R2CallObjE *self, u32 value, u8 value_b)
{
    s32 value_c;
    value_c = r2_ext_00126958(value);
    if (value_c != 0) {
        self->s16_8 = (s16)value_c;
        self->u8_0 = ((self->u8_0 & 0x9f) | 2) | value_b;
    }
    return;
}
