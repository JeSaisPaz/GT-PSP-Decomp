/* GT PSP EBOOT 0x000ca330 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca330_op(R2B07ObjD *self)
{
    u32 value;
    value = 0;
    if (GT_LOAD_P(R2B07ObjE, self->ptr_4) != 0) {
        value = (GT_LOAD_P(R2B07ObjE, self->ptr_4)->u32_34 & 0x1fff) >> 8;
    }
    return value;
}
