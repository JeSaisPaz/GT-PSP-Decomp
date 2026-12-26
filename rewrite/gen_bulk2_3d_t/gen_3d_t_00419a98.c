/* GT PSP EBOOT 0x00419a98 - leaf helper */
#include "gen_bulk2_3d_t.h"

void gen_3d_t_00419a98(void *value, s32 value2, void *value3)
{
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (value != 0)
      {
        gen_callee2_00384f44(value, value3);
        gen_callee_0024ea98(((void *) value) + 4, ((void *) value3) + 4);
      }
      value = ((void *) value) + 8;
    }
    while (value2 != offset);
  }
  return;
}
