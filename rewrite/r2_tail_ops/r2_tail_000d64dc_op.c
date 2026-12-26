/* GT PSP EBOOT 0x000d64dc - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d64dc_op(R2B03ObjI *self, s32 value)
{
    s32 value_b;
    u32 value_c;
    if (-1 < value) {
        value_b = r2_ext_000d5f80(self);
        if (value < value_b) {
            value_c = r2_ext_000e45c4(gt_ptr_from_u32(self->s32_c0 + (value * 0x2f8)));
            return value_c;
        }
    }
    return 9;
}
