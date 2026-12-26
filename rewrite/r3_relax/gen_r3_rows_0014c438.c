/* GT PSP EBOOT 0x0014c438 - set assist flags from gear difference and distance thresholds. */
#include "r3_relax.h"

void gen_r3_rows_0014c438(R3CarHolder *car, u8 *near_flag, u8 *far_flag, u8 *exit_flag, u32 *active_out)
{
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, car->spec);
  u32 current_gear;
  u8 target_gear;
  s32 elapsed;
  s32 target_distance;
  s32 target_limit;
  float speed;
  float speed2;

  elapsed = batch_00145e8c_roll_value(car);
  target_gear = spec->gear_profile.byte_10;
  current_gear = leaf_0015134c_object_byte_5f8(car);
  speed = GT_LOAD_P(R3CarPhysics, car->car)->value_530;
  speed2 = GT_LOAD_P(R3CarPhysics, car->car)->field_538;
  if (active_out != 0)
  {
    *active_out = 1;
  }
  target_distance = 99999;
  if ((current_gear != 0u) && (target_gear != current_gear))
  {
    if (leaf_00151760_owner_gear_is_second(car) != 0u)
    {
      target_distance = (s32) leaf_00159d1c_scaled_table_2a6(
          (const R3ScaledTableHolder *) car, current_gear);
    }
  }
  if ((s32) current_gear < 2)
  {
    target_limit = -99999;
    if (current_gear == 1u)
    {
      if (((target_distance - 1000) < elapsed) && (0.2f < speed))
      {
        *near_flag = 1;
      }
      if ((-0x18a88) < elapsed)
      {
        return;
      }
      goto mark_far;
    }
  }
  else
  {
    target_limit = (s32) leaf_00159cb8_scaled_table_2b4(
        (const R3ScaledTableHolder *) car, current_gear);
  }
  if (((target_distance - 300) < elapsed) && (0.7f < speed))
  {
    *near_flag = 1;
  }
  if (speed <= 0.0f)
  {
    if (speed2 != 0.0f)
    {
      if (elapsed < (target_limit + 1000))
      {
        *far_flag = 1;
      }
      if ((s32) current_gear < 2)
      {
        return;
      }
      *exit_flag = 1;
      return;
    }
    target_limit = target_limit + 500;
  }
  if (target_limit <= elapsed)
  {
    return;
  }
  mark_far:
  *far_flag = 1;
}
