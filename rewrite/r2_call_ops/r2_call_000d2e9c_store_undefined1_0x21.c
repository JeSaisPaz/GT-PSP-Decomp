/* GT PSP EBOOT 0x000d2e9c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d2e9c_store_undefined1_0x21(R2CallObjJ *self)
{
    s32 value;
    value = r2_ext_000d5e58(self);
    if (value != 0) {
        self->u8_21 = 1;
    }
    return;
}
