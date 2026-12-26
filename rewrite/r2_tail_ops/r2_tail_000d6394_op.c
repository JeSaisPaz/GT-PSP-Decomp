/* GT PSP EBOOT 0x000d6394 - adapted tail operation */
#include "r2_tail_ops.h"
u64 r2_tail_000d6394_op(R2TailObjM *self)
{
    u32 value;
    u32 value_b;
    s32 value_c;
    u64 pair;
    value_b = (u32)GT_LOAD_P(R2TailObjM, self->ptr_130)->s64_30;
    value_c = GT_LOAD_P(R2TailObjM, self->ptr_130)->s32_34;
    pair = r2_ext_000d5c70(self);
    value = value_b - (s32)pair;
    value_c = (value_c - (s32)((u64)pair >> 0x20)) - (u32)(value_b < value);
    if (value_c < 0) {
        value = 0xffffffff;
        value_c = -1;
    }
    return r2_concat44(value_c, value);
}
