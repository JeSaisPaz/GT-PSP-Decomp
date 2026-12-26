/* GT PSP EBOOT 0x000b75ec - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
float r2_leafp_000b75ec_op(float value, R2LeafPObjC *self)
{
  float amount;
  amount = gt_fpu_sub(gt_fpu_add(gt_fpu_mul((float) ((self->u16_68 & 0x7fff) >> 8), 0.0078125f), gt_fpu_mul((float) (self->u16_68 & 0xff), 0.00390625f)), 1.0f);
  return gt_fpu_mul(gt_fpu_add(amount, amount), value);
}

