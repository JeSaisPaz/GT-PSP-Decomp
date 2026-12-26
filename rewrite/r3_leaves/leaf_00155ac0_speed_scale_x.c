/* GT PSP EBOOT 0x00155AC0 - damp x when (car->value_6FC - car->value_708) * x is positive. */
#include "r3_leaves.h"

float leaf_00155ac0_speed_scale_x(float x, const R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  float delta = r3_mul(gt_fpu_sub(car->value_6FC, car->value_708), x);
  if (0.0f < delta)
    x = gt_fpu_add(x, r3_mul(r3_mul(x, r3_hot_data_004ef548), r3_bits_f32(0xBC88AB7Cu)));
  return x;
}

