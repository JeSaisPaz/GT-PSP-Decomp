/* GT PSP EBOOT 0x000cba28 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000cba28_get_int_0xb4(R2CallObjG *self)
{
    s32 value;
    value = r2_ext_000cb978(self);
    return self->s32_b4 + value;
}
