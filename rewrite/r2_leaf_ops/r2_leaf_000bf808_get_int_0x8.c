/* GT PSP EBOOT 0x000bf808 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000bf808_get_int_0x8(R2LeafOpObjF *self, R2LeafOpObjF *other)
{
  R2LeafOpObjF *object;
  float amount;
  object = GT_LOAD_P(R2LeafOpObjF, self->ptr_8);
  amount = gt_fpu_add((r2_bits_f32((u32) GT_LOAD_P(R2LeafOpObjF, other->ptr_8)->u32_10) - r2_bits_f32((u32) object->u32_10)) * r2_bits_f32((u32) object->u32_1c), gt_fpu_mul(r2_bits_f32((u32) GT_LOAD_P(R2LeafOpObjF, other->ptr_8)->u32_14) - r2_bits_f32((u32) object->u32_14), object->float_20));
  if (amount < 0.0f)
  {
    amount = gt_fpu_neg(amount);
  }
  return amount;
}

