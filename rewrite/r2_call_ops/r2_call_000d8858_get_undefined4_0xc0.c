/* GT PSP EBOOT 0x000d8858 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d8858_get_undefined4_0xc0(R2CallObjM *self, s32 value)
{
    s32 value_b;
    if (-1 < value) {
        value_b = r2_ext_000d5f80(self);
        if (value < value_b) {
            return GT_LOAD_P(R2CallObjM, self->ptr_c0)[value].u32_1c;
        }
    }
    return 0;
}
