/* GT PSP EBOOT 0x000c9fe0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000c9fe0_op(R2B06ObjE *self)
{
    s32 value;
    value = -1;
    if (GT_LOAD_P(R2B06ObjF, self->ptr_4) != 0) {
        value = (s32)GT_LOAD_P(R2B06ObjF, self->ptr_4)->s8_2;
    }
    return value;
}
