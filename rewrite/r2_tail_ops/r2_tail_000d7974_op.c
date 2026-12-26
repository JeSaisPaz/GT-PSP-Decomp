/* GT PSP EBOOT 0x000d7974 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d7974_op(R2TailObjM *self)
{
    if ((s32)self->u32_640 == 0) {
        return;
    }
    r2_ext_000e0380((s32)self->u32_640);
    return;
}
