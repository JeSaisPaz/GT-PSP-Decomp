/* GT PSP EBOOT 0x000ec034 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000ec034_op(R2B05ObjE *self, s32 offset)
{
    if ((offset < 0) || (self->s32_d8 <= offset)) {
        return 0;
    }
    return (s32)GT_LOAD_P(s8, self->ptr_d4)[offset];
}
