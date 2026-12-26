/* GT PSP EBOOT 0x000b7704 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000b7704_op(float value, R2LeafOpObjE *self)
{
  if (value <= 0.0f)
  {
    return self->float_24;
  }
  if (125.00001f < value)
  {
    return self->float_28;
  }
  value = gt_fpu_mul(value, self->float_20);
  if (value < 1.0f)
  {
    return gt_fpu_add(self->float_24, gt_fpu_mul(value, gt_fpu_sub(self->float_28, self->float_24)));
  }
  return self->float_28;
}

