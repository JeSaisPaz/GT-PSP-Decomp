/* GT PSP EBOOT 0x000e4c88 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000e4c88_op(R2TailObjF *self)
{
    self->u8_2b7 = 1;
    self->u8_12 = 1;
    if ((((s32)self->u32_1c == 0) && (GT_LOAD_P(R2TailObjF, self->ptr_2e4) != 0)) && ((s32)self->u32_4 == 1)) {
        GT_LOAD_P(R2TailObjF, self->ptr_2e4)->u8_3 = 1;
    }
    r2_ext_000e3f1c(self);
    return;
}
