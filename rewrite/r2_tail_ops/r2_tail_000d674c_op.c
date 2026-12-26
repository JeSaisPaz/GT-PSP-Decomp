/* GT PSP EBOOT 0x000d674c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d674c_op(R2TailObjM *self, s32 value)
{
    r2_ext_000e40c0(self->s32_c0 + (value * 0x2f8), 0);
    return;
}
