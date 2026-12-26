/* GT PSP EBOOT 0x0012668c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0012668c_op(R2CallObjI *self)
{
    self->u16_0 = 0;
    r2_ext_00126604(((R2CallObjI *) ((void *) self + 0x4)));
    return;
}
