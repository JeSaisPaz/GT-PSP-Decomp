/* GT PSP EBOOT 0x000d74a8 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d74a8_op(R2TailObjM *self, u32 value_word)
{
    u8 value = (u8) value_word;
    s32 value_b;
    if (((s32)self->u32_640 != 0) && (value_b = r2_ext_000e10f4((s32)self->u32_640), value_b != 0)) {
        GT_LOAD_P(R2TailObjM, self->ptr_130)->u8_1a = value;
    }
    return;
}
