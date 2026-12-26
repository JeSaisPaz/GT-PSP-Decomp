/* GT PSP EBOOT 0x000cdf14 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000cdf14_store_undefined4_0x310(R2CallObjE *self)
{
    self->u32_310 = 0;
    self->u8_0 = 0;
    self->u32_4 = 0;
    self->u32_304 = 0;
    self->u32_308 = 0;
    self->u32_30c = 0;
    r2_ext_000cde80(self);
    return;
}
