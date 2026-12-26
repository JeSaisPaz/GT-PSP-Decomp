/* GT PSP EBOOT 0x000b0494 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000b0494_op(R2B04ObjC *self, u32 value)
{
    self->u32_20 = value;
    return;
}
