/* GT PSP EBOOT 0x000a5944 - adapted tail operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"
void r2_tail_000a5944_op(R2TailObjB *self, R2TailObjA *other)
{
    R2TailObjB  *object;
    u32 value;
    value = 0;
    object = GT_LOAD_P(R2TailObjB, self->ptr_8);
    if (object != 0) {
        value = gt_fpu_bits(r2_ext_00151e54(r2_bits_f32(object->u32_34), gt_ptr_from_u32(object->u32_c), self->u32_4));
    }
    other->u32_0 = value;
    value = 0;
    object = GT_LOAD_P(R2TailObjB, self->ptr_8);
    if (object != 0) {
        value = gt_fpu_bits(r2_ext_00152650(gt_ptr_from_u32(object->u32_c), self->u32_4, r2_bits_f32(object->u32_34)));
    }
    other->u32_4 = value;
    object = GT_LOAD_P(R2TailObjB, self->ptr_8);
    value = 0;
    if (object != 0) {
        value = gt_fpu_bits(r2_ext_001526f0(object->u32_c, self->u32_4));
    }
    other->u32_8 = value;
    return;
}
