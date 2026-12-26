/* GT PSP EBOOT 0x003eb150 - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003eb150(u32 *object, s32 value2, u32 *object3)
{
  s32 offset;
  offset = 0;
  if (value2 != 0)
  {
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        *object = *object3;
      }
      object = ((void *) object) + 4;
    }
    while (value2 != offset);
  }
  return;
}
