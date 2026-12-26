/* GT PSP EBOOT 0x00155B0C - damp x when (car->value_700 - car->value_70C) * x is positive. */
#include "r3_leaves.h"

float leaf_00155b0c_speed_scale_y(float x, const R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  float delta = r3_mul(gt_fpu_sub(car->value_700, car->value_70C), x);
  if (0.0f < delta)
    x = gt_fpu_add(x, r3_mul(r3_mul(x, r3_hot_data_004ef544), r3_bits_f32(0xBC88AB7Cu)));
  return x;
}

