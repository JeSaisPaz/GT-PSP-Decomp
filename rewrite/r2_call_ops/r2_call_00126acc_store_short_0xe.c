/* GT PSP EBOOT 0x00126acc - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00126acc_store_short_0xe(R2CallObjE *self, u32 value)
{
    s32 value_b;
    value_b = r2_ext_00126958(value);
    if (value_b != 0) {
        self->s16_e = (s16)value_b;
        self->u8_0 = self->u8_0 | 0x10;
    }
    return;
}
