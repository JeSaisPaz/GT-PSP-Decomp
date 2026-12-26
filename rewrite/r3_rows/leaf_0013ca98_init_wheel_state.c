/* GT PSP EBOOT 0x0013CA98 - initialize one wheel state record from the setup block. */
#include "r3_rows.h"

void leaf_0013ca98_init_wheel_state(R3CarHolder *self, u32 index)
{
  R3WheelState *wheel = r3_fn_00151300(self, index);
  R3CarSetupFlags *setup = &GT_LOAD_P(struct R3RaceGroup, self->group_00)->setup_64;
  float one = r3b_bitsf(0x3F800000u);
  float value;
  wheel->value_5C = one;
  wheel->field_A4 = 0u;
  wheel->value_A8 = one;
  wheel->value_B4 = 0.0f;
  wheel->byte_B9 = 0u;
  wheel->byte_B8 = 0u;
  wheel->value_AC = 0.0f;
  wheel->value_B0 = 0.0f;
  if (r3_fn_0015aa38(setup) != 0u)
  {
    value = setup->value_00;
    wheel->value_B4 = value;
    if (r3_fn_0015aa44(setup) == 0u)
    {
      if (value < 0.0f)
        wheel->byte_B9 = 0xC1u;
      else
        wheel->byte_B9 = 0u;
    }
    wheel->value_5C = gt_fpu_sub(one, setup->value_04);
  }
  if (r3_fn_0015aa44(setup) != 0u)
  {
    value = setup->value_50;
    wheel->value_B0 = value;
    if (value < 0.0f)
      wheel->byte_B9 = 0xC1u;
    else
      wheel->byte_B9 = 0u;
    wheel->value_5C = gt_fpu_mul(wheel->value_5C, gt_fpu_sub(one, setup->value_54));
  }
}

