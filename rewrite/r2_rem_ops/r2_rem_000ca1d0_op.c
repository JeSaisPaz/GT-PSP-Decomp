/* GT PSP EBOOT 0x000ca1d0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000ca1d0_op(R2B07ObjD *self)
{
    s32 value;
    value = -1;
    if (GT_LOAD_P(R2B07ObjE, self->ptr_4) != 0) {
        value = (s32)GT_LOAD_P(R2B07ObjE, self->ptr_4)->s8_a1;
    }
    return value;
}
