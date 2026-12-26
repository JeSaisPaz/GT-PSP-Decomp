/* GT PSP EBOOT 0x000d0ff0 - adapted tail operation */
#include "r2_tail_ops.h"
void *r2_tail_000d0ff0_op(R2TailObjD *self)
{
    return gt_ptr_from_u32(r2_ext_000eb50c((s32)self->u32_0 + 0x82));
}
