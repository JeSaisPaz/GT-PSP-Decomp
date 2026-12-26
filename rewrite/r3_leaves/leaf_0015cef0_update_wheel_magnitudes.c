/* GT PSP EBOOT 0x0015CEF0 - wheel planar magnitude times 0.02, clamped to 1, stored at +0x4c. */
#include "r3_leaves.h"

void leaf_0015cef0_update_wheel_magnitudes(R3CarHolder *self)
{
  const float scale = r3_bits_f32(0x3CA3D709u);
  u32 i;
  for (i = 0u; i < 4u; ++i)
  {
    R3WheelState *wheel = r3_fn_00151300(self, i);
    float length = r3_fn_00345d7c(gt_fpu_add(r3_mul(wheel->value_30, wheel->value_30), r3_mul(wheel->value_2C, wheel->value_2C)));
    float value = r3_mul(length, scale);
    if (1.0f < value)
      value = 1.0f;
    wheel->value_4C = value;
  }

}

