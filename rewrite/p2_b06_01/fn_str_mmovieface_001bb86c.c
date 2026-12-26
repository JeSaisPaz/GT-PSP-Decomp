/* GT PSP EBOOT 0x001bb86c - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bb86c(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001bb86c frame;
  (void) value;
  if (0 < value3)
  {
    FUN_00290da0(frame.slot_1c, value4);
    FUN_001bae4c(&frame.slot_20, value2);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    FUN_001bb818(frame.slot_20, frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_20);
    FUN_002579ec(frame.slot_1c);
  }
  return;
}
