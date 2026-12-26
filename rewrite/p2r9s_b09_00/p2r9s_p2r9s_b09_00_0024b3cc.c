/* GT PSP EBOOT 0x0024b3cc - leaf helper */
#include "p2r9s_b09_00.h"
u32 p2r9s_p2r9s_b09_00_0024b3cc(Arg0Object_bb430a *value, Arg1Object_52190a *object2, u32 value3)
{
  Frame_0024b3cc frame;
  s32 state;
  u32 word;
  value3 = value3 & 0xff; /* the original masks the incoming byte (andi a2,0xff) */
  state = FUN_0024ae1c(value, object2, value3);
  if ((state == 0) || ((value->u32_58 & 0x4000) == 0))
  {
    word = 0;
    value->u32_90 = object2->u32_0;
    value->u16_94 = object2->u16_4;
  }
  else
  {
    frame.slot_30[0] = FUN_0024b5c0(0x2e);
    frame.slot_20 = frame.slot_30[0];
    FUN_0024ae1c(value, frame.slot_30, value3);
    FUN_0024ae1c(value, frame.slot_30, value3);
    FUN_0024ae1c(value, frame.slot_30, value3);
    word = 1;
  }
  return word;
}
