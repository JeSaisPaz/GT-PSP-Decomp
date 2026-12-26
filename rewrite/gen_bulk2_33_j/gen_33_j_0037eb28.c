/* GT PSP EBOOT 0x0037eb28 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037eb28(u32 value)
{
  u32 word;
  word = 0x80440005;
  if (value < 8)
  {
    word = ((u32 *) gen_arru8_0056fcf0)[value * 0x10];
  }
  return word;
}
