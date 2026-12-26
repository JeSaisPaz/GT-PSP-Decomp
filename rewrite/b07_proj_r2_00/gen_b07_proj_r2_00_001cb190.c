/* GT PSP EBOOT 0x001cb190 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001cb190(Arg0Object_b35efd *value, u32 value2)
{
  Frame_001cb190 frame;
  u32 result;
  s32 state;
  thunk_FUN_b4f1_00165188(frame.slot_20, gen_arrs32_004f2ed8);
  FUN_001c9df8(value, value2, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  state = value->s32_1a0;
  if (((-1) < state) && (value->s32_198 != state))
  {
    state = FUN_001cb134(value, state);
    if (state != 0)
    {
      FUN_2251_001ca6f0(value, value->u32_1a0, 0);
    }
    result = FUN_001c8a54(value);
    FUN_2251_001ca6f0(value, result, value->u32_14c & 1);
    value->u32_1c0 = 1;
  }
  value->u32_1a0 = 0xffffffff;
  return;
}
