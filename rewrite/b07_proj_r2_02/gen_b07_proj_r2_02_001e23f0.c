/* GT PSP EBOOT 0x001e23f0 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e23f0(Arg0Object_8d7277 *value, u32 value2, u32 value3)
{
  Frame_001e23f0 frame;
  frame.slot_20 = value3;
  thunk_FUN_3e18_00165188(frame.slot_1c, &frame.slot_20);
  FUN_001e2218(value, value2, frame.slot_1c);
  FUN_002579ec(frame.slot_1c);
  value->u32_1d8 = 2;
  value->u32_1a4 = value->u32_19c;
  return;
}
