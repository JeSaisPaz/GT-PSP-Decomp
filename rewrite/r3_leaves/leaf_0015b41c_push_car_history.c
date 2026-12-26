/* GT PSP EBOOT 0x0015B41C - push five decaying copies of the car vector into history slots. */
#include "r3_leaves.h"

void leaf_0015b41c_push_car_history(R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  const float third = r3_bits_f32(0x3EAAAAABu);
  float vec[3];
  u32 i;
  car->byte_678 = 4;
  car->byte_67A = 20;
  car->byte_679 = 0;
  r3_fn_0015b174(self, vec);
  for (i = 0u; i < 5u; ++i)
  {
    R3TripleFloat *slot = &car->history_618[(s32) (((u32) car->byte_678) - i)];
    slot->x_00 = vec[0];
    slot->y_04 = vec[1];
    slot->z_08 = vec[2];
    vec[0] = gt_fpu_sub(vec[0], r3_mul(car->value_6CC, third));
    vec[1] = gt_fpu_sub(vec[1], r3_mul(car->value_6D0, third));
    vec[2] = gt_fpu_sub(vec[2], r3_mul(car->value_6D4, third));
  }

}

