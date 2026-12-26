/* GT PSP EBOOT 0x000a5858 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000a5858_op(R2TailObjB *self)
{
  R2TailObjB *object;
  float amount;
  object = GT_LOAD_P(R2TailObjB, self->ptr_8);
  amount = 0.0f;
  if (object != 0)
  {
    amount = (float) r2_ext_00151cc8(r2_bits_f32(object->u32_34), gt_ptr_from_u32(object->u32_c), self->u32_4);
    amount = gt_fpu_neg(amount);
  }
  return amount;
}

