/* GT PSP EBOOT 0x000f5538 - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000f5538(Arg0Object_bd4cc2 *value)
{
  s32 word;
  word = value->s32_8 + 0x18;
  if (value->s32_8 == 0)
  {
    word = 0;
  }
  return word;
}
