/* GT PSP EBOOT 0x00118724 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00118724_store_undefined4_0x224(R2CallObjS *self)
{
    r2_ext_00122c2c(self);
    self->u32_224 = 0xffffffff;
    self->u8_22c = 0;
    self->u32_218 = 0;
    self->u32_21c = 0;
    self->u32_228 = 0;
    return;
}
