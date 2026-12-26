/* GT PSP EBOOT 0x001b9f0c - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b9f0c(u32 *object, void *object2)
{
  Frame_001b9f0c frame;
  FUN_1eba_001b73a8(&frame.slot_20, object2);
  if (frame.slot_20 == 0)
  {
    FUN_00257b7c(gen_str_004a1cb0);
  }
  frame.slot_1c = FUN_192f_fix3faa1f_001b94dc(frame.slot_20);
  thunk_FUN_32e0_00257ab8(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_4202_002579ec(&frame.slot_20);
}
