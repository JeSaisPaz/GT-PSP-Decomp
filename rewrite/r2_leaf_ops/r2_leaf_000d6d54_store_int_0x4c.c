/* GT PSP EBOOT 0x000d6d54 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000d6d54_store_int_0x4c(R2LeafOpObjN *self, u32 value)
{
  self->s32_4c = gt_fpu_trunc_w(gt_fpu_mul((float) value, 59.94f));
  return;
}

