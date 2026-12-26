/* GT PSP EBOOT 0x003a1290 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_003a1290(u32 *object, s32 value2, u32 *object3)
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
