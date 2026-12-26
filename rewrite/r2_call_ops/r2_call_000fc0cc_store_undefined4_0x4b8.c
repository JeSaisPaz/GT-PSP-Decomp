/* GT PSP EBOOT 0x000fc0cc - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000fc0cc_store_undefined4_0x4b8(R2CallObjQ *self)
{
    u32 value;
    value = r2_ext_0015fd70();
    self->u32_4b8 = value;
    return value;
}
