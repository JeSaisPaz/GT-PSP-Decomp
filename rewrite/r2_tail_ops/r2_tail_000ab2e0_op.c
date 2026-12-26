/* GT PSP EBOOT 0x000ab2e0 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000ab2e0_op(R2B03ObjB *self, s32 value)
{
    r2_ext_000a976c((s32)self->u32_10 + (value * 0x440));
    return;
}
