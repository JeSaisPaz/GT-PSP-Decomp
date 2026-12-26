/* GT PSP EBOOT 0x001f8ba0 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f8ba0(Arg0Object_86066b *value)
{
  Frame_001f8ba0 frame;
  s32 state;
  state = value->s32_4c;
  if (state != 0)
  {
    GT_STORE_P(frame.slot_20 , value);
    thunk_FUN_32e0_00257ab8(frame.slot_1c, &frame.slot_20);
    fn_str_mexternalnode_001b79dc(state, frame.slot_1c);
    FUN_002579ec(frame.slot_1c);
  }
  FUN_001b71e8(value);
  return;
}
