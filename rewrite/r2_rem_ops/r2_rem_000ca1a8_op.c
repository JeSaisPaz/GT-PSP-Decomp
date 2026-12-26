/* GT PSP EBOOT 0x000ca1a8 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca1a8_op(R2B07ObjB *self)
{
    u32 value;
    value = 1;
    if ((GT_LOAD_P(R2B07ObjC, self->ptr_4) == 0) || ((GT_LOAD_P(R2B07ObjC, self->ptr_4)->u32_a0 & 1) == 0)) {
        value = 0;
    }
    return value;
}
