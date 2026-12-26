/* GT PSP EBOOT 0x000ed21c - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000ed21c_op(R2TailObjI *self)
{
  float first;
  float second;
  r2_ext_003458ac(self->float_34, &second, &first);
  return gt_fpu_add(gt_fpu_mul(self->float_24, first), gt_fpu_mul(self->float_28, second));
}

