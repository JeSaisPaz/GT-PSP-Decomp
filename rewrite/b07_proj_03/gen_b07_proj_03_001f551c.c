/* GT PSP EBOOT 0x001f551c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f551c(s32 value, s32 value2)
{
  FUN_001d4974(value, value2);
  if ((value2 == 0) || ((value + 0xa8) == (value2 + 0xa8)))
  {
    return;
  }
  FUN_00408ecc(value + 0xa8, value2 + 0xa8);
  return;
}
