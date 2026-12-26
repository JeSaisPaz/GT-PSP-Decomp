/* GT PSP EBOOT 0x00126b0c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00126b0c_store_short_0xc(R2CallObjE *self, u32 value)
{
    s32 value_b;
    value_b = r2_ext_00126958(value);
    if (value_b != 0) {
        self->s16_c = (s16)value_b;
        self->u8_0 = self->u8_0 | 8;
    }
    return;
}
