/* GT PSP EBOOT 0x0015069C - compose each wheel's base vector from car and spec tables. */
#include "r3_rows.h"

void leaf_0015069c_apply_wheel_base(R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  u32 index;
  for (index = 0u; ((s32) index) < 4; ++index)
  {
    R3WheelState *wheel = r3_fn_00151300(self, index);
    u32 pair = index >> 1;
    float pair_value = spec->values_20[2u + pair];
    float first_a = gt_fpu_mul(car->value_28, pair_value);
    float first_b = gt_fpu_mul(pair_value, car->value_2C);
    float entry;
    float add_a;
    float add_b;
    if ((index & 1u) == 0u)
    {
      wheel->value_00 = r3b_neg(first_a);
      wheel->value_04 = r3b_neg(first_b);
    }
    else
    {
      wheel->value_00 = first_a;
      wheel->value_04 = first_b;
    }
    entry = spec->values_10[pair];
    add_a = gt_fpu_mul(car->value_1C, entry);
    add_b = gt_fpu_mul(entry, car->value_20);
    if (((s32) index) < 2)
    {
      wheel->value_00 = gt_fpu_add(add_a, wheel->value_00);
      wheel->value_04 = gt_fpu_add(add_b, wheel->value_04);
    }
    else
    {
      wheel->value_00 = gt_fpu_sub(wheel->value_00, add_a);
      wheel->value_04 = gt_fpu_sub(wheel->value_04, add_b);
    }
  }

}

