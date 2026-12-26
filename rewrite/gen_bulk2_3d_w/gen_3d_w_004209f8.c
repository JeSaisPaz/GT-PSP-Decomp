/* GT PSP EBOOT 0x004209f8 - leaf helper */
#include "gen_bulk2_3d_w.h"

void gen_3d_w_004209f8(s32 value, s32 value2)
{
  u8 word;
  s32 offset;
  if (value != value2)
  {
    offset = 1;
    do
    {
      word = offset != (value2 - value);
      offset = offset + 1;
    }
    while (word);
  }
  return;
}
