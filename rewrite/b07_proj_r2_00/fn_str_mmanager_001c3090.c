/* GT PSP EBOOT 0x001c3090 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mmanager_001c3090(u32 *object, void *object2)
{
  Frame_001c3090 frame;
  FUN_001c1850(frame.slot_28, object2);
  if (frame.slot_28[0] == 0)
  {
    FUN_00257b7c(gen_str_004a23a0);
  }
  frame.slot_30 = FUN_6e44_001c0fd4(frame.slot_28[0]);
  thunk_FUN_6c6e_00173ae4(&frame.slot_2c, &frame.slot_30);
  if (object != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(object, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  return FUN_4202_002579ec(frame.slot_28);
}
