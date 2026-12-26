/* GT PSP EBOOT 0x00195b74 - leaf helper */
#include "g2m_b06.h"
void fn_str_mscrollbox_00195b74(u32 *object, u32 value2, s32 value3, s32 *object4)
{
  Frame_00195b74 frame;
  (void) value2;
  if (value3 == 0)
  {
    FUN_00195ad4(&frame.slot_24, value2);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_004a0598);
    }
    frame.slot_20 = FUN_001959cc(frame.slot_24);
    thunk_FUN_00257ab8(frame.slot_1c, &frame.slot_20);
    if (object != frame.slot_1c)
    {
      FUN_00257ad8(object, frame.slot_1c[0]);
    }
    FUN_002579ec(frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_24);
  }
  else
    if (value3 == 1)
  {
    if ((*object4) == 0)
    {
      FUN_00195ad4(&frame.slot_28, value2);
      if (frame.slot_28 == 0)
      {
        FUN_00257b7c(gen_str_004a0598);
      }
      FUN_00195898(frame.slot_28, 0);
      FUN_4202_002579ec(&frame.slot_28);
    }
    else
    {
      FUN_00195ad4(&frame.slot_2c, value2);
      if (frame.slot_2c == 0)
      {
        FUN_6c6e_00257b7c(gen_str_004a0598, object4);
      }
      FUN_0020abb4(&frame.slot_30, object4);
      FUN_0670_00195898(frame.slot_2c, frame.slot_30);
      FUN_002579ec(&frame.slot_30);
      FUN_4202_002579ec(&frame.slot_2c);
    }
  }
  return;
}
