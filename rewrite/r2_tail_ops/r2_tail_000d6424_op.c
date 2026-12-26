/* GT PSP EBOOT 0x000d6424 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000d6424_op(R2TailObjM *self, s32 value)
{
    return r2_ext_000e45e8(gt_ptr_from_u32(self->s32_c0 + (value * 0x2f8)));
}
