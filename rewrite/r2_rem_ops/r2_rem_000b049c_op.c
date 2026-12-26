/* GT PSP EBOOT 0x000b049c - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000b049c_op(R2B04ObjC *self, u32 value)
{
    self->u32_24 = value;
    return;
}
