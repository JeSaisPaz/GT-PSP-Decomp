/* GT PSP EBOOT 0x000d90e4 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000d90e4_get_int_0xc0(R2CallObjM *self, s32 value)
{
    s32 value_b;
    s32 value_c;
    value_b = r2_ext_000d5f80(self);
    value_c = 0;
    if (value_b != 0) {
        value_c = GT_LOAD_P(R2CallObjM, self->ptr_c0)[value].s32_1fc < -1;
    }
    return value_c;
}
