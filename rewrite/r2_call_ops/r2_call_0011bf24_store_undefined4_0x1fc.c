/* GT PSP EBOOT 0x0011bf24 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0011bf24_store_undefined4_0x1fc(R2CallObjT *self, u32 value)
{
    r2_ext_001220d8(self);
    self->u32_1fc = value;
    return;
}
