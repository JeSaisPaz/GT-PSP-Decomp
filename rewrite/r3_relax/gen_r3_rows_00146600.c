/* GT PSP EBOOT 0x00146600 - update launch/coast boost clock and wheel speed factors. */
#include "r3_relax.h"

void gen_r3_rows_00146600(R3CarHolder *holder)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, holder->car);
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, holder->spec);
  R3GearProfile *profile = &spec->gear_profile;
  float value;
  float value2;
  float value3;
  float value4;
  s8 offset;
  s8 state;
  u32 state2;
  s32 offset2;
  s32 count;
  s32 speed;

  value2 = r3_fn_0015149c(holder);
  if (car->coasting_5F9 == 0)
  {
    value4 = gt_fpu_mul((float) spec->half_23E, 0.10471976f);
    if (profile->mode_00 == 7)
    {
      value3 = leaf_00143cf0_ease_towards(holder);
    }
    else
    {
      value3 = r3_fn_001451a0(holder, car->throttle_534);
    }
    value2 = gt_fpu_add(car->value_590,
        gt_fpu_mul(value2, gt_fpu_mul(value3, spec->values_330[9])));
    car->value_590 = value2;
    if (value2 < value4)
    {
      offset = (s8) car->coasting_5F9;
      car->value_590 = value4;
    }
    else
    {
      offset = (s8) car->coasting_5F9;
    }
    goto finalize_clock;
  }

  value2 = batch_001460dc_gear_scale(holder);
  offset = (s8) car->coasting_5F9;
  if (offset == 1)
  {
    if (leaf_00157bc4_is_byte11_one_or_two(profile) == 0)
    {
      offset = (s8) car->coasting_5F9;
      car->value_590 = value2;
      value4 = value2;
    }
    else
    {
      offset = (s8) car->coasting_5F9;
      value4 = gt_fpu_mul(value2, car->value_5F0);
      car->value_590 = value4;
    }
  }
  else if (((u8) (offset - 2U)) < 2)
  {
    state = 0;
    if (car->byte_0E == 0)
    {
      state = (s8) car->byte_04;
    }
    if ((state == 3) || (state == 6))
    {
      if (car->value_5EC != 1.0f)
      {
        value3 = car->value_5E8;
        goto check_zone;
      }
      value2 = car->value_590;
      state2 = (u32) car->gear_5F8;
      if ((leaf_00157bb4_is_byte11_two(profile) != 0) && (1 < state2))
      {
        state2 = 1;
      }
      value2 = gt_fpu_div(value2, spec->values_2C8[state2]);
      offset2 = 0;
      car->value_5FC = value2;
      while (1)
      {
        state2 = ((u32) offset2 << 1) ^ 1u;
        value2 = gt_fpu_mul(value2, spec->values_318[offset2]);
        R3WheelState *wheel = r3_fn_00151300(holder, (u32) offset2 << 1);
        offset2 = offset2 + 1;
        wheel->value_34 = value2;
        if (state2 != 0x7f)
        {
          wheel = r3_fn_00151300(holder, state2);
          wheel->value_34 = value2;
        }
        if (offset2 == 2)
          break;
        car->value_600 = value2;
      }
      value2 = car->value_590;
      car->coasting_5F9 = 1;
      offset = 1;
      value4 = value2;
    }
    else
    {
      value3 = car->value_5E8;
      check_zone:
      value4 = car->value_590;
      if (((car->value_5E4 <= value3) && (value2 <= value4)) ||
          ((value3 <= car->value_5E4) && (value4 <= value2)))
      {
        car->byte_512 = 0xc;
        car->coasting_5F9 = 1;
        car->value_590 = value2;
        offset = 1;
        value4 = value2;
      }
    }
    if ((offset == 3) &&
        (car->value_5E8 <= gt_fpu_mul((float) spec->half_23E, 0.10471976f)))
    {
      car->coasting_5F9 = 0;
      offset = 0;
    }
    if (offset == 2)
    {
      if (car->byte_0D == 0)
      {
        if (car->field_538 <= 0.75f)
        {
          if ((spec->gear_profile.kind_02 != 1) || (car->value_53C <= 0.25f))
            goto apply_clamp;
        }
      }
      value = (float) spec->half_23E;
      if ((value4 < gt_fpu_mul(gt_fpu_add(value, 500.0f), 0.10471976f)) ||
          ((car->value_6C4 < 2.777778f) && (-2.777778f < car->value_6C4)))
      {
        offset = 0;
        car->coasting_5F9 = 0;
      }
    }
  }
  else
  {
    value4 = car->value_590;
  }

  apply_clamp:
  if (value4 < 0.0f)
  {
    car->value_590 = 0;
  }
  else
  {
    value2 = gt_fpu_mul((float) (spec->value_23C + 10), 0.10471976f);
    if (value2 <= value4)
    {
      car->value_590 = value2;
    }
  }

  finalize_clock:
  if (offset != 3)
  {
    car->byte_74F = 0;
  }
  count = (s32) spec->half_23E - 1;
  speed = gt_fpu_trunc_w(gt_fpu_div(
      gt_fpu_mul(car->value_590, 60.0f), 6.2831855f));
  if (speed < count)
  {
  }
  else
  {
    count = speed;
  }
  if (spec->gear_profile.mode_11 != 4)
  {
    speed = count;
  }
  car->half_58E = (s16) speed;
}
