/* GT PSP EBOOT 0x0014A738 - update each wheel vector's +0x1c magnitude. */
#include "r3_rows.h"

void leaf_0014a738_update_wheel_vectors(R3CarHolder *self)
{
  const float pi = r3b_bitsf(0x40490FDBu);
  const float half_pi = r3b_bitsf(0x3FC90FDBu);
  const float angle_scale = r3b_bitsf(0x3E8E38E4u);
  const float byte_scale = (float) r3_rows_data_004da66f;
  u32 index;
  for (index = 0u; index < 4u; ++index)
  {
    R3WheelState *wheel = r3_fn_00151300(self, index);
    R3WheelVectorData *vector = r3_fn_001514a8(self, index);
    if (vector->flag_21 == 0u)
    {
      float angle = wheel->value_24;
      float u;
      float sum;
      float root;
      if (angle < 0.0f)
        angle = r3b_neg(angle);
      if (half_pi < angle)
        angle = gt_fpu_sub(pi, angle);
      u = gt_fpu_div(angle, half_pi);
      sum = gt_fpu_add(gt_fpu_mul(u, u), gt_fpu_mul(wheel->value_3C, wheel->value_3C));
      root = r3_fn_00345d7c(sum);
      vector->value_1C = gt_fpu_mul(gt_fpu_mul(byte_scale, angle_scale), root);
    }
    else
    {
      vector->value_1C = wheel->value_40;
    }
  }

}

