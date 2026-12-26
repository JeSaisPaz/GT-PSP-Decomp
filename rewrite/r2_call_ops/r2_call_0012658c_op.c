/* GT PSP EBOOT 0x0012658c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0012658c_op(R2CallObjI *self, R2CallObjU *other)
{
    self->u16_0 = other->u16_0;
    r2_ext_00126454(((R2CallObjI *) ((void *) self + 0x4)), gt_ptr_from_u32(other->u32_4));
    return;
}
