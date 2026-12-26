/* GT PSP EBOOT 0x000d7018 - adapted tail operation */
#include "r2_tail_ops.h"
u64 r2_tail_000d7018_op(R2TailObjM *self)
{
    u32 value;
    s32 value_b;
    u32 value_c;
    s32 value_d;
    u64 pair;
    value = 0xffffffff;
    value_c = GT_LOAD_P(R2TailObjM, self->ptr_130)->u32_40;
    value_d = GT_LOAD_P(R2TailObjM, self->ptr_130)->s32_44;
    value_b = -1;
    if ((value_c != 0) || (value_d != 0)) {
        pair = r2_ext_000d5c70(self);
        value = value_c - (s32)pair;
        value_b = (value_d - (s32)((u64)pair >> 0x20)) - (u32)(value_c < value);
        if ((value_b < 1) && (((value_b != 0) || (value == 0)))) {
            value = 0;
            value_b = 0;
        }
    }
    return r2_concat44(value_b, value);
}
