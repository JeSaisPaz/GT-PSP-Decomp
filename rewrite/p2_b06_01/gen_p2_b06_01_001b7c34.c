/* GT PSP EBOOT 0x001b7c34 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b7c34(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_001b7c34 frame;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001b73a8(&frame.slot_28, value2);
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b7c34_1, frame.slot_28) == 0)
    {
      FUN_00257b7c(gen_str_004a1cb0);
      frame.slot_24 = 0x8c430000;
    }
    else
    {
      frame.slot_24 = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b7c34_1, frame.slot_28)->u32_4c;
    }
    thunk_FUN_6c6e_00272aac(frame.slot_20, &frame.slot_24);
    if (object != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
    FUN_002579ec(&frame.slot_28);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_001b73a8(&frame.slot_2c, value2);
    if (frame.slot_2c == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a1cb0, value4);
    }
    FUN_70d5_001b73a8(&frame.slot_30, value4);
    FUN_fix938d81_001b6420(frame.slot_2c, frame.slot_30);
    FUN_002579ec(&frame.slot_30);
    FUN_4202_002579ec(&frame.slot_2c);
  }
  return;
}
