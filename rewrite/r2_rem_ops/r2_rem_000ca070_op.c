/* GT PSP EBOOT 0x000ca070 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca070_op(R2B06ObjE *self)
{
    u32 value;
    value = 0;
    if (GT_LOAD_P(R2B06ObjF, self->ptr_4) != 0) {
        value = GT_LOAD_P(R2B06ObjF, self->ptr_4)->u32_18;
    }
    return value;
}
