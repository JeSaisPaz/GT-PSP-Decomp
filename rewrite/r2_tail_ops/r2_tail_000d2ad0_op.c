/* GT PSP EBOOT 0x000d2ad0 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d2ad0_op(R2TailObjM *self)
{
    R2TailObjM  *object;
    if ((s32)self->u32_640 == 0) {
        return;
    }
    object = gt_ptr_from_u32((u32) r2_ext_000e1218((s32)self->u32_640));
    if (object == 0) {
        object = GT_LOAD_P(R2TailObjM, self->ptr_130);
    } else {
        GT_LOAD_P(R2TailObjM, self->ptr_130)->u8_1b = (s8)GT_LOAD_P(R2TailObjM, self->ptr_130)->u8_1b + '\x01';
        object = GT_LOAD_P(R2TailObjM, self->ptr_130);
    }
    r2_ext_000e11d0(self->u32_640, object->u8_1b);
    return;
}
