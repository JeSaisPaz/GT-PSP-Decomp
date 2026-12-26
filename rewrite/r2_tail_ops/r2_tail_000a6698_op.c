/* GT PSP EBOOT 0x000a6698 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000a6698_op(R2TailObjA *self)
{
    r2_ext_0015e75c((s32)self->u32_0);
    r2_ext_0015e75c((s32)self->u32_0 + 0x10);
    return;
}
