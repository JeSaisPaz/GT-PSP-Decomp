/* GT PSP EBOOT 0x000d7208 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000d7208_op(R2TailObjM *self, u32 offset)
{
    u32 value;
    u32 value_b;
    u32 value_c;
    u32 value_d;
    s32 value_e;
    u64 pair;
    value_d = GT_LOAD_P(R2TailObjM, self->ptr_130)->u32_38;
    value_e = GT_LOAD_P(R2TailObjM, self->ptr_130)->s32_3c;
    if ((value_d != 0) || (value_e != 0)) {
        value = (u32)self->arr_s8_78[offset];
        if (value != 0xffffffff) {
            pair = r2_ext_000d5c70(self);
            value_b = (u32)((u64)pair >> 0x20);
            value_c = value_d + (s32)((u64)value * 1000);
            value_d = (((u32)(value_c < value_d) + value_e) + (s32)(((u64)value * 1000) >> 0x20)) + (((s32)value >> 0x1f) * 1000);
            value_e = value_c - (u32)pair;
            if (value_b < value_d) {
                return value_e;
            }
            if ((value_b == value_d) && ((u32)pair < value_c)) {
                return value_e;
            }
        }
    }
    return 0;
}
