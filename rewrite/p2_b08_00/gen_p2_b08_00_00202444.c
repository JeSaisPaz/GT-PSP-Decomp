/* GT PSP EBOOT 0x00202444 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00202444(s32 value, s32 value2)
{
  FUN_001d4974(value, value2);
  if ((value2 == 0) || ((value + 0xa8) == (value2 + 0xa8)))
  {
    return;
  }
  FUN_0040d318(value + 0xa8, value2 + 0xa8);
  return;
}
