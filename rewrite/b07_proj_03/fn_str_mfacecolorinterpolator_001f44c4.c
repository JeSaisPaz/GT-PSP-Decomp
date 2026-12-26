/* GT PSP EBOOT 0x001f44c4 - leaf helper */
#include "b07_proj_03.h"
void fn_str_mfacecolorinterpolator_001f44c4(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_001f44c4 frame;
  void *aux_ptr;
  if (value3 == 0)
  {
    FUN_001f3e5c(&frame.slot_4c, value2);
    if (frame.slot_4c == 0)
    {
      FUN_00257b7c(gen_str_004a4554);
    }
    aux_ptr = FUN_001f3d30(frame.slot_4c, 0);
    FUN_001f6280(frame.slot_44, aux_ptr);
    FUN_00408384(&frame.slot_48, frame.slot_44);
    if (object != (&frame.slot_48))
    {
      FUN_70d5_00257ad8(object, frame.slot_48);
    }
    FUN_002579ec(&frame.slot_48);
    FUN_001f5b74(frame.slot_44);
    FUN_4202_002579ec(&frame.slot_4c);
  }
  else
    if (value3 == 1)
  {
    FUN_004083c4(frame.slot_34, value4);
    FUN_001f3e5c(&frame.slot_50, value2);
    if (frame.slot_50 == 0)
    {
      FUN_00257b7c(gen_str_004a4554);
    }
    FUN_fix6ded7a_001f3c44(frame.slot_50, frame.slot_34);
    FUN_4202_002579ec(&frame.slot_50);
    FUN_001f5b74(frame.slot_34);
  }
  return;
}
