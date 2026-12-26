/* GT PSP EBOOT 0x000ab310 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000ab310_op(R2B04ObjA *self, s32 value)
{
    GT_LOAD_P(u32, self->ptr_8)[value] = 0;
    return;
}
