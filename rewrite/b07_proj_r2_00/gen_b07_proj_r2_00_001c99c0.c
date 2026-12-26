/* GT PSP EBOOT 0x001c99c0 - leaf helper */
#include "b07_proj_r2_00.h"
#include "../include/gt_fpu.h"
float gen_b07_proj_r2_00_001c99c0(Arg0Object_6f43c9 *value)
{
  Frame_001c99c0 frame;
  s32 state;
  state = value->s32_188;
  if (value->s32_120 == 0)
  {
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    FUN_57e7_0016635c(state, 0, 0, frame.slot_20, 0);
  }
  else
  {
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a2984);
    }
    FUN_a056_0016635c(state, 0, 0, 0, frame.slot_20);
  }
  return gt_fpu_from_bits(frame.slot_20[0]);
}
