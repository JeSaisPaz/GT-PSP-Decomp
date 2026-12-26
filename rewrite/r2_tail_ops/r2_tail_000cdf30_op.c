/* GT PSP EBOOT 0x000cdf30 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000cdf30_op(R2TailObjD *self)
{
    r2_ext_000cde14(gt_u32_from_ptr(self));
    r2_ext_000cdf14(self);
    self->u32_8 = 0;
    return;
}
