/* GT PSP EBOOT 0x00145E8C - truncated +0x594 value with a random roll near the target halfword. */
#include "r3_batch.h"

s32 batch_00145e8c_roll_value(R3CarHolder *self)
{
  R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
  R3CarSpec *target = GT_LOAD_P(R3CarSpec, self->spec);
  float t = (float) r3b_trunc(owner->value_594);
  if (leaf_00145a08_is_byte_281_nine(target) != 0u)
  {
    float difference = gt_fpu_sub(t, gt_fpu_cvt_s_w((s32) target->half_23E));
    if (difference < 0.0f)
      difference = r3b_neg(difference);
    if (difference < 100.0f)
    {
      const float random = r3_fn_0031acfc(1.0f);
      t = gt_fpu_add(t, gt_fpu_sub(gt_fpu_mul(random, 60.0f), 10.0f));
    }
  }
  return r3b_trunc(t);
}


