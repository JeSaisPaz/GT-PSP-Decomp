/* GT PSP EBOOT 0x00371c8c - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_00371c8c(u32 value_word)
{
  u8 value = (u8) value_word;
  if (value == 0xff)
  {
    return 0;
  }
  value = value & 7;
  if (value == 2)
  {
    return 2;
  }
  if (value < 3)
  {
    if (value == 0)
    {
      return 4;
    }
  }
  else
  {
    if (value == 3)
    {
      return 4;
    }
    if (value == 4)
    {
      return 8;
    }
  }
  FUN_00373b04();
}
