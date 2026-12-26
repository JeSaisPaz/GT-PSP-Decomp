/* GT PSP EBOOT 0x0037c7d4 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037c7d4(u32 value)
{
  u8 word;
  word = 0;
  if (value < 0x100)
  {
    word = gen_arru8_00492bd9[value] & 8;
  }
  return (u8) (word);
}
