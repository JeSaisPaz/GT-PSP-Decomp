/* GT PSP EBOOT 0x001e2eec - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e2eec(Arg0Object_00cd09 *value, u32 value2)
{
  Frame_001e2eec frame;
  s32 state;
  thunk_FUN_b4f1_00165188(frame.slot_20, gen_arrs32_004f2ed8);
  FUN_001e2218(value, value2, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  state = value->s32_1a4;
  if (((-1) < state) && (value->s32_19c != state))
  {
    state = FUN_001e2e60(value, state);
    if (state != 0)
    {
      FUN_2d65_001e2d0c(value, value->u32_1a4, 0);
    }
    if ((-1) < value->s32_19c)
    {
      FUN_2d65_001e2d0c(value, value->s32_19c, value->u32_150 & 1);
    }
    value->u32_1d8 = 1;
  }
  value->u32_1a4 = 0xffffffff;
  return;
}
