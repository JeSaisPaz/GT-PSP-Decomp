/* GT PSP EBOOT 0x00116508 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00116508_store_undefined4_0xa8(R2CallObjL *self)
{
    r2_ext_00122c2c(self);
    self->u32_a8 = 0x41200000;
    return;
}
