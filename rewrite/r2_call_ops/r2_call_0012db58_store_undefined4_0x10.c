/* GT PSP EBOOT 0x0012db58 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0012db58_store_undefined4_0x10(R2CallObjM *self)
{
    self->u32_10 = 0xffffffff;
    self->u32_14 = 0xffffffff;
    self->u32_8 = 0xffffffff;
    self->u32_c = 0xffffffff;
    r2_ext_0012db20(self);
    return;
}
