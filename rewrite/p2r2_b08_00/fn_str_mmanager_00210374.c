/* GT PSP EBOOT 0x00210374 - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mmanager_00210374(s32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  Frame_00210374 frame;
  u32 result = 0;
  if (value2 == '\0')
  {
    FUN_70d5_001c5c34(frame.slot_20, 0);
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a5a60);
    }
    result = FUN_001c0fd4(frame.slot_20[0]);
    FUN_00216a24(value + 0x18, result);
    FUN_4202_002579ec(frame.slot_20);
  }
  else
  {
    FUN_5ca4_00216a24(value + 0x18, result);
  }
  return;
}
