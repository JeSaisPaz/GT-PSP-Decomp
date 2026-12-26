/* GT PSP EBOOT 0x0024c328 - leaf helper */
#include "p2r9s_b09_00.h"
s32 p2r9s_p2r9s_b09_00_0024c328(Arg0Object_31816b *value, Arg1Object_3677d2 *object2)
{
  Frame_0024c328 frame;
  s32 state;
  u64 result;
  if (object2->u16_4 == 0)
  {
    state = value->s32_10;
    if (state == 0)
    {
      state = value->s32_8;
    }
    return FUN_5d39_0024b750(state, object2);
  }
  if (value->s32_c != 0)
  {
    return FUN_0024d0b4(value->s32_c, object2);
  }
  state = value->s32_8;
  result = FUN_0024b5c0(0x20);
  frame.slot_30 = (u32) result;
  frame.slot_2c = (u16) (result >> 0x20);
  return FUN_5d39_0024b750(state, &frame.slot_30);
}
