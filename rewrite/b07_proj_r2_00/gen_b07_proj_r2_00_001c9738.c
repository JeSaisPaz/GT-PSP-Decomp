/* GT PSP EBOOT 0x001c9738 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c9738(float value_float, float value2_float, Arg2Object_6f43c9 *value3)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  Frame_001c9738 frame;
  s32 state;
  frame.slot_2c[0] = value2;
  if (value3->s32_120 == 0)
  {
    state = value3->s32_188;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    frame.slot_30 = value;
    FUN_7adc_001669c4(state, &frame.slot_30, frame.slot_2c, 0, 0);
  }
  else
  {
    state = value3->s32_188;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    frame.slot_30 = value;
    FUN_7adc_001669c4(state, frame.slot_2c, &frame.slot_30, 0, 0);
  }
  return;
}
