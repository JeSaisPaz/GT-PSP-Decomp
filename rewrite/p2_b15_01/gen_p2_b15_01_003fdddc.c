/* GT PSP EBOOT 0x003fdddc - leaf helper */
#include "p2_b15_01.h"
void gen_p2_b15_01_003fdddc(s32 value, s32 value2)
{
  u8 word;
  s32 offset;
  if (value != value2)
  {
    offset = 1;
    do
    {
      word = (value2 - value) != offset;
      offset = offset + 1;
    }
    while (word);
  }
  return;
}
