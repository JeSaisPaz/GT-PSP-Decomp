/* GT PSP EBOOT 0x000d62f4 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d62f4_op(R2TailObjM *self, u32 value, u32 value_b, s32 value_c)
{
    R2TailObjM  *object;
    s64 pair;
    (void)value;
    if (value_c < 0) {
        if ((s32)self->u32_640 == 0) {
            value_b = self->u32_a0;
            value_c = self->s32_a4;
        } else {
            value_c = 0;
            value_b = r2_ext_000e0ec0((s32)self->u32_640);
        }
    }
    object = GT_LOAD_P(R2TailObjM, self->ptr_130);
    pair = r2_ext_000d5c70(self);
    object->s64_30 = pair + r2_concat44((s32)(((u64)value_b * 1000) >> 0x20) + (value_c * 1000), (s32)((u64)value_b * 1000));
    return;
}
