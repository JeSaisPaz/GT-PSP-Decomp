/* GT PSP EBOOT 0x0011bef0 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0011bef0_store_undefined4_0x248(R2CallObjT *self)
{
    r2_ext_00122c2c(self);
    self->u32_248 = 0xffffffff;
    return;
}
