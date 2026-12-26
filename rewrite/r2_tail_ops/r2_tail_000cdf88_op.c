/* GT PSP EBOOT 0x000cdf88 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000cdf88_op(R2TailObjK *self, u32 offset)
{
    if (((s32)offset < 0) || (3 < (s32)offset)) {
        return 0;
    }
    return (self->arr_s32_8[((s32)offset >> 5)] >> (offset & 0x1f)) & 1;
}
