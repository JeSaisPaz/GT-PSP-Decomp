/* GT PSP EBOOT 0x00170c20 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mvectorinterpolator_00170c20(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_00170c20 frame;
  LocalView_b05_ui_01_00170c20_ptr *object_ptr;
  if (value3 == 0)
  {
    FUN_001708d8(&frame.slot_2c, value2);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_0049ed44);
    }
    object_ptr = FUN_00170788(frame.slot_2c, 0);
    frame.slot_24 = object_ptr->u32_0;
    frame.slot_20 = object_ptr->u32_4;
    FUN_003e50d8(&frame.slot_28, &frame.slot_24);
    if (object != (&frame.slot_28))
    {
      FUN_70d5_00257ad8(object, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    FUN_4202_002579ec(&frame.slot_2c);
  }
  else
    if (value3 == 1)
  {
    FUN_003e5098(frame.slot_1c, value4);
    FUN_001708d8(&frame.slot_30, value2);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_0049ed44);
    }
    FUN_fix6ded7a_00170618(frame.slot_30, frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
