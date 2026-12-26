/* GT PSP EBOOT 0x00343f3c - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00343f3c(Arg0Object_49d77b *value, u32 value2, u32 value3, s16 value4)
{
  Frame_00343f3c frame;
  s32 state;
  if (GT_LOAD_FN(Vcall_00343f3c_1, value->ptr_4) != 0)
  {
    frame.slot_560 = 0;
    GT_STORE_P(frame.slot_550 , 0);
    if (value4 != 0)
    {
      frame.slot_55c = value3;
      frame.slot_558 = value4;
      frame.slot_554 = value2;
      FUN_00343ab8(frame.slot_548);
      state = FUN_00343c00(frame.slot_548, frame.slot_55c, frame.slot_558);
      if (state == 0)
      {
        FUN_00343acc(frame.slot_548);
      }
      else
      {
        GT_STORE_P(frame.slot_550 , frame.slot_548);
        GT_LOAD_FN(Vcall_00343f3c_1, value->ptr_4)(&frame.slot_560, value->u32_8);
        FUN_00343acc(frame.slot_548);
      }
    }
  }
  return;
}
