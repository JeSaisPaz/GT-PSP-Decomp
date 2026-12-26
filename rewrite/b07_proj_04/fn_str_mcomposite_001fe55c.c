/* GT PSP EBOOT 0x001fe55c - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_mcomposite_001fe55c(u32 *object, void *object2)
{
  Frame_001fe55c frame;
  FUN_1eba_001fd338(frame.slot_28, object2);
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_004a4b14);
  }
  frame.slot_30 = FUN_e520_001fcb0c(frame.slot_28[0]);
  thunk_FUN_6c6e_00272aac(&frame.slot_2c, &frame.slot_30);
  if (object != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(object, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  return FUN_4202_002579ec(frame.slot_28);
}
