/* GT PSP EBOOT 0x00138F04 - update the surface load share, wheel normals and slot records. */
#include "r3_rows.h"

void leaf_00138f04_update_surface_load(R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  u32 grounded = r3_fn_001517bc(self);
  u32 index;
  if (grounded != 0u)
  {
    car->value_6A8 = 1.0f;
  }
  else
  {
    float share = 0.0f;
    car->value_6A8 = 0.0f;
    for (index = 0u; index < 3u; ++index)
      share = gt_fpu_add(share, gt_fpu_mul(car->values_64[index], car->values_34[index]));

    car->value_6A8 = share;
    if (share < 0.5f)
      car->value_6A8 = 0.5f;
  }
  for (index = 0u; index < 4u; ++index)
  {
    R3WheelState *wheel = r3_fn_00151300(self, index);
    if (grounded != 0u)
    {
      wheel->value_D0 = 1.0f;
      continue;
    }
    else
    {
      R3WheelConfig *normal = r3_fn_00138780(self, index);
      float dot = gt_fpu_add(gt_fpu_sub(gt_fpu_mul(normal->value_18, car->values_34[0]), gt_fpu_mul(normal->value_20, car->values_34[1])), gt_fpu_mul(normal->value_1C, car->values_34[2]));
      wheel->value_D0 = dot;
      if (dot < 0.5f)
        wheel->value_D0 = 0.5f;
    }
  }

  r3_fn_00138a3c(self);
  car->byte_69C = (u8) r3_fn_00138870(self, 0u);
}

