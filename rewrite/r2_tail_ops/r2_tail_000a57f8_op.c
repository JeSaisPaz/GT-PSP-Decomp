/* GT PSP EBOOT 0x000a57f8 - adapted tail operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"
void r2_tail_000a57f8_op(R2TailObjB *self, R2TailObjB *other)
{
    u32 value;
    u32 value_b;
    if (GT_LOAD_P(R2TailObjB, self->ptr_8) != 0) {
        value = GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c;
        value_b = gt_fpu_bits(r2_ext_001366bc(value, self->u32_4));
        other->u32_0 = value_b;
        value = gt_fpu_bits(r2_ext_00136764(value, self->u32_4));
        other->u32_4 = value;
    }
    return;
}
