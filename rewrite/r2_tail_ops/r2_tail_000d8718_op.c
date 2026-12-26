/* GT PSP EBOOT 0x000d8718 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d8718_op(R2TailObjM *self)
{
    s32 value;
    value = r2_ext_000e0aa8(gt_ptr_from_u32(self->u32_640));
    if (value == 0) {
        GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_a = 0;
    } else {
        GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_a = GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_10;
    }
    if ((s32)self->u32_640 == 0) {
        return;
    }
    r2_ext_000e0360((s32)self->u32_640, 0xb, 1, 0);
    return;
}
