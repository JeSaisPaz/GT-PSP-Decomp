/* GT PSP EBOOT 0x000d0e84 - holder leaf operation */
#include "r2_leaf_holder.h"
float r2_leafh_000d0e84_get_byte_0x72(R2HoldRef1 *self, s32 value)
{
  if (value == 1)
  {
    return gt_fpu_div((float) GT_LOAD_P(R2HoldObjA, self->object)->u8_72, 100.0f);
  }
  return gt_fpu_div((float) GT_LOAD_P(R2HoldObjA, self->object)->u8_6e, -100.0f);
}

