/* GT PSP EBOOT 0x0040e3f0 - leaf helper */
#include "gen_bulk2_3d_q.h"

void gen_3d_q_0040e3f0(void *value, s32 value2, void *value3)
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
        gen_callee2_001f6280(value, value3);
      }
      value = ((void *) value) + 0x10;
    }
    while (value2 != offset);
  }
  return;
}
