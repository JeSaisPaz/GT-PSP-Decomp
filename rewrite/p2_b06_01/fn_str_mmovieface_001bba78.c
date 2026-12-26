/* GT PSP EBOOT 0x001bba78 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bba78(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001bba78 frame;
  u32 result;
  (void) value;
  if (0 < value3)
  {
    FUN_00281940(frame.slot_1c, value4);
    FUN_001bae4c(&frame.slot_20, value2);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    if (frame.slot_1c[0] == 0)
    {
      FUN_00257b7c(gen_arru8_004a1eac);
    }
    result = FUN_6e44_002815e8(frame.slot_1c[0]);
    FUN_001baa14(frame.slot_20, result);
    FUN_4202_002579ec(&frame.slot_20);
    FUN_4202_002579ec(frame.slot_1c);
  }
  return;
}
