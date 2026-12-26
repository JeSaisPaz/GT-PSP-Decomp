/* GT PSP EBOOT 0x000b2664 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000b2664_store_undefined4_0x198(R2CallObjC *self)
{
    r2_ext_000b1d24(gt_u32_from_ptr(self));
    self->u32_198 = 0;
    self->u32_18c = 0;
    self->u32_194 = 0;
    self->u32_190 = 0;
    return;
}
