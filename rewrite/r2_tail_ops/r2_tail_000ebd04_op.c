/* GT PSP EBOOT 0x000ebd04 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000ebd04_op(R2TailObjO *self, s32 value)
{
    u32 value_b;
    if (-1 < value) {
        if (value < GT_LOAD_P(R2TailObjO, self->ptr_cc)->s32_c) {
            value_b = r2_ext_000ecf68((s32)GT_LOAD_P(R2TailObjO, self->ptr_cc)->u32_8 + (value * 8));
            return value_b;
        }
    }
    return 0;
}
