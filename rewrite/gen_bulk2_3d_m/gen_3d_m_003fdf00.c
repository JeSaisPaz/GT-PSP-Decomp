/* GT PSP EBOOT 0x003fdf00 - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fdf00(s32 value, s32 value2)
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
