/* GT PSP EBOOT 0x00126a78 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00126a78_store_short_0x10(R2CallObjE *self, u32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    s32 value_c;
    value_c = r2_ext_00126958(value);
    if ((value_b != '\0') || (value_c != 0)) {
        self->s16_10 = (s16)value_c;
        self->u8_14 = self->u8_14 | 1;
    }
    return;
}
