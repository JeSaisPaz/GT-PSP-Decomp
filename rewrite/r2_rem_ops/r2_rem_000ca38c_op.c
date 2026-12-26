/* GT PSP EBOOT 0x000ca38c - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000ca38c_op(R2B07ObjD *self)
{
    s32 value;
    value = 0;
    if (GT_LOAD_P(R2B07ObjE, self->ptr_4) != 0) {
        value = (s32)GT_LOAD_P(R2B07ObjE, self->ptr_4)->s16_2a;
    }
    return value;
}
