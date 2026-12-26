/* GT PSP EBOOT 0x000d03e4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d03e4_store_undefined4_0x7c(R2CallObjH *self)
{
    r2_ext_000d03a8(self);
    self->u32_7c = 0xffffffff;
    self->u32_84 = 0;
    self->u8_80 = 0;
    self->u8_81 = 0;
    return;
}
