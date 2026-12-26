/* GT PSP EBOOT 0x000a56fc - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000a56fc_op(R2TailObjB *self)
{
    R2TailObjB  *object;
    u32 value;
    value = 0;
    if (GT_LOAD_P(R2TailObjB, self->ptr_8) != 0) {
        object = r2_ext_00151300(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c, self->u32_4);
        value = object->u32_54;
    }
    return gt_fpu_from_bits(value);
}
