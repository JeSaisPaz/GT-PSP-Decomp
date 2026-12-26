/* GT PSP EBOOT 0x00126a38 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00126a38_store_short_0xa(R2CallObjE *self, u32 value)
{
    s32 value_b;
    value_b = r2_ext_00126958(value);
    if (value_b != 0) {
        self->s16_a = (s16)value_b;
        self->u8_0 = self->u8_0 | 4;
    }
    return;
}
