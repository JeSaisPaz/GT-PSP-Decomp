/* GT PSP EBOOT 0x00214270 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00214270(Arg0Object_c89db7 *object, u32 value2, u32 *object3, u32 *object4, u32 *object5, u32 *object6)
{
  Frame_00214270 frame;
  s32 state;
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214270_1, object->ptr_0)->s32_0 == 0)
  {
    if ((object3 != 0) && ((state = FUN_00162fb0(value2), state != 0)))
    {
      frame.slot_30[0] = *object3;
      FUN_c1c1_001669c4(value2, frame.slot_30, 0, 0, 0);
    }
    if ((object4 != 0) && ((state = FUN_00162fec(value2), state != 0)))
    {
      frame.slot_30[0] = *object4;
      FUN_49e1_001669c4(value2, 0, frame.slot_30, 0, 0);
    }
    if ((object5 != 0) && ((state = FUN_00163028(value2), state != 0)))
    {
      frame.slot_30[0] = *object5;
      FUN_79e4_001669c4(value2, 0, 0, frame.slot_30, 0);
    }
    if (object6 == 0)
    {
      return;
    }
    state = FUN_00163064(value2);
    if (state == 0)
    {
      return;
    }
    frame.slot_30[0] = *object6;
  }
  else
  {
    if ((object4 != 0) && ((state = FUN_00162fb0(value2), state != 0)))
    {
      frame.slot_30[0] = *object4;
      FUN_c1c1_001669c4(value2, frame.slot_30, 0, 0, 0);
    }
    if ((object3 != 0) && ((state = FUN_00162fec(value2), state != 0)))
    {
      frame.slot_30[0] = *object3;
      FUN_49e1_001669c4(value2, 0, frame.slot_30, 0, 0);
    }
    if ((object6 != 0) && ((state = FUN_00163028(value2), state != 0)))
    {
      frame.slot_30[0] = *object6;
      FUN_79e4_001669c4(value2, 0, 0, frame.slot_30, 0);
    }
    if (object5 == 0)
    {
      return;
    }
    state = FUN_00163064(value2);
    if (state == 0)
    {
      return;
    }
    frame.slot_30[0] = *object5;
  }
  FUN_53eb_001669c4(value2, 0, 0, 0, frame.slot_30);
  return;
}
