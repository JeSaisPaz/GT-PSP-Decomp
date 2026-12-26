/* GT PSP EBOOT 0x000d0f64 - holder leaf operation */
#include "r2_leaf_holder.h"
float r2_leafh_000d0f64_get_byte_0x74(R2HoldRef1 *self, s32 value)
{
  if (value == 1)
  {
    return gt_fpu_mul((float) GT_LOAD_P(R2HoldObjA, self->object)->u8_74, 10.0f);
  }
  return gt_fpu_mul((float) GT_LOAD_P(R2HoldObjA, self->object)->u8_70, 10.0f);
}

