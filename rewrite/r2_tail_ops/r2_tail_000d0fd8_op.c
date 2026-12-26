/* GT PSP EBOOT 0x000d0fd8 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d0fd8_op(R2TailObjD *self, u32 value2, u32 value3)
{
    r2_ext_000eb554((s32)self->u32_0 + 0x82, value2, value3);
    return;
}
