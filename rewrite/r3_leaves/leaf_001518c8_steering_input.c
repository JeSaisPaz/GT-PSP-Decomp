/* GT PSP EBOOT 0x001518c8 - steering input: analog +0x758*0.573 clamped to +-1, else +0x508/8192. */
#include "r3_leaves.h"

float leaf_001518c8_steering_input(R3CarHolder *self, u8 *gear_mode)
{
  const R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
  if (gear_mode != 0)
    *gear_mode = owner->gear_mode_50C;
  if ((owner->mode_03 == 2) || (owner->byte_0E != 0u))
  {
    float value = r3_mul(owner->steer_758, r3_bits_f32(0x3F12AD5Du));
    if (1.0f < value)
      return 1.0f;
    if (value < (-1.0f))
      return -1.0f;
    return value;
  }
  return r3_mul(gt_fpu_cvt_s_w((s32) owner->steer_508), r3_bits_f32(0x39000000u));
}

