/* GT PSP EBOOT 0x000ca34c - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca34c_op(R2B07ObjD *self)
{
    u32 value;
    value = 1;
    if ((GT_LOAD_P(R2B07ObjE, self->ptr_4) == 0) || ((GT_LOAD_P(R2B07ObjE, self->ptr_4)->u32_34 & 0x2000) == 0)) {
        value = 0;
    }
    return value;
}
