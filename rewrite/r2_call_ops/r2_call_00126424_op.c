/* GT PSP EBOOT 0x00126424 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00126424_op(R2CallObjM *self)
{
    self->u32_0 = 0;
    r2_ext_00126414((void *)self + 4);
    r2_ext_001263e4(((R2CallObjM *) ((void *) self + 0x10)));
    return;
}
