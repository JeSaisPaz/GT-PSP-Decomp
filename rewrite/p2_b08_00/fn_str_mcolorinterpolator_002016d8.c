/* GT PSP EBOOT 0x002016d8 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mcolorinterpolator_002016d8(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_002016d8 frame;
  LocalView_p2_b08_00_002016d8_tmp *object_ptr;
  if (value3 == 0)
  {
    FUN_00201104(&frame.slot_6c, value2);
    if (frame.slot_6c == 0)
    {
      FUN_00257b7c(gen_str_004a4eb0);
    }
    object_ptr = FUN_00200fd0(frame.slot_6c, 0);
    FUN_0016018c(frame.slot_60, object_ptr);
    frame.slot_50 = object_ptr->u32_10;
    FUN_003ebe64(frame.slot_68, frame.slot_60);
    if (object != frame.slot_68)
    {
      FUN_8cdc_00257ad8(object, frame.slot_68[0]);
    }
    FUN_002579ec(frame.slot_68);
    FUN_4202_002579ec(&frame.slot_6c);
  }
  else
    if (value3 == 1)
  {
    FUN_003ebe08(frame.slot_40, value4);
    FUN_00201104(&frame.slot_70, value2);
    if (frame.slot_70 == 0)
    {
      FUN_00257b7c(gen_str_004a4eb0);
    }
    FUN_fix6ded7a_00201640(frame.slot_70, frame.slot_40);
    FUN_4202_002579ec(&frame.slot_70);
  }
  return;
}
