/* GT PSP EBOOT 0x000ca088 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca088_op(R2B06ObjE *self, s32 value)
{
    u32 value_b;
    value_b = 0;
    if (GT_LOAD_P(R2B06ObjF, self->ptr_4) != 0) {
        value_b = GT_LOAD_P(R2B06ObjF, self->ptr_4)->arr_u32_1c[value];
    }
    return value_b;
}
