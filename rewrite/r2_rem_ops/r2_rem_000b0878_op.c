/* GT PSP EBOOT 0x000b0878 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000b0878_op(R2B06ObjC *self)
{
    u16 half;
    half = 0;
    if (GT_LOAD_P(R2B06ObjD, self->ptr_28) != 0) {
        half = GT_LOAD_P(R2B06ObjD, self->ptr_28)->u16_48 & 0x38;
    }
    return (u16) (half);
}
