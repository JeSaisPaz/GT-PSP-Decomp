/* GT PSP EBOOT 0x001e7b1c - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_miconbox_001e7b1c(u8 *object, u32 value2, s32 value3, void *value4)
{
  Frame_001e7b1c frame;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001e1e50(&frame.slot_1c, value2);
    if (frame.slot_1c == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a3a10, 0);
    }
    FUN_001e0d5c(&frame.slot_20, frame.slot_1c);
    if (((void *) object) != (&frame.slot_20))
    {
      FUN_70d5_00257ad8(object, frame.slot_20);
    }
    FUN_002579ec(&frame.slot_20);
    FUN_4202_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_001e1e50(&frame.slot_18, value2);
    thunk_FUN_422e_00272abc(frame.slot_18, value4);
    if (frame.slot_1c == 0)
    {
      FUN_00257b7c(gen_str_004a3a10);
    }
    FUN_001e7b00(frame.slot_1c, frame.slot_18);
    FUN_002579ec(frame.slot_18);
    FUN_4202_002579ec(&frame.slot_1c);
  }
  return;
}
