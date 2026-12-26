/* GT PSP EBOOT 0x00157FC4 - update per-wheel surface load at +0x9C. */
#include "r3_rows.h"

void leaf_00157fc4_update_load(R3CarHolder *self)
{
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  u32 index;
  for (index = 0u; index != 4u; ++index)
  {
    R3WheelState *wheel = r3_fn_00151300(self, index);
    R3WheelVectorData *vec = r3_fn_001514a8(self, index);
    float scale = spec->values_318[index >> 1];
    float load = gt_fpu_mul(r3b_neg(scale), gt_fpu_add(wheel->value_94, wheel->value_98));
    float cross;
    float threshold;
    wheel->value_9C = load;
    cross = gt_fpu_sub(gt_fpu_mul(vec->y_04, wheel->value_48), gt_fpu_mul(vec->x_00, wheel->value_44));
    load = gt_fpu_add(load, gt_fpu_mul(scale, cross));
    wheel->value_9C = load;
    threshold = wheel->value_34;
    if (threshold != 0.0f)
    {
      if (0.0f < threshold)
        wheel->value_9C = gt_fpu_sub(load, wheel->value_90);
      else
        wheel->value_9C = gt_fpu_add(load, wheel->value_90);
    }
  }

}

