/* GT PSP EBOOT 0x001647d8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001647d8(Arg0Object_d4ae63 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  do
  {
    FUN_00161ddc(value, value2);
    if ((value->u32_e0 & 0x1000) == 0)
    {
      return;
    }
    FUN_00161ddc(value, value2);
    value = FUN_91c7_00161ce0(value);
  }
  while (value != 0);
  return;
}
