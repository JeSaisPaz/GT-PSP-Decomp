/* GT PSP EBOOT 0x00316bb0 - leaf helper */
#include "gen_bulk2_2c_m.h"

s32 gen_2c_m_00316bb0(u8 *object)
{
  s32 offset;
  s32 offset2;
  if ((*object) == 0)
  {
    offset = 0;
  }
  else
  {
    offset2 = (s32) ((s8) gen_arru8_0048f16c[*object]);
    offset = 0;
    if (offset2 == 0)
    {
      return 0;
    }
    do
    {
      object = object + offset2;
      offset = offset + 1;
      if ((*object) == 0)
      {
        return offset;
      }
      offset2 = (s32) ((s8) gen_arru8_0048f16c[*object]);
    }
    while (offset2 != 0);
  }
  return offset;
}
