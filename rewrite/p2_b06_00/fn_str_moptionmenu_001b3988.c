/* GT PSP EBOOT 0x001b3988 - leaf helper */
#include "p2_b06_00.h"
void fn_str_moptionmenu_001b3988(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001b3988 frame;
  (void) value;
  if (0 < value3)
  {
    FUN_001a7370(frame.slot_1c, value4);
    FUN_70d5_001b2204(&frame.slot_20, value2);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a1920);
    }
    FUN_001b396c(frame.slot_20, frame.slot_1c[0]);
    FUN_4202_002579ec(&frame.slot_20);
    FUN_002579ec(frame.slot_1c);
  }
  return;
}
