/* GT PSP EBOOT 0x000d6704 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d6704_op(R2TailObjM *self, s32 value)
{
    r2_ext_000e4078(self->s32_c0 + (value * 0x2f8), 1);
    return;
}
