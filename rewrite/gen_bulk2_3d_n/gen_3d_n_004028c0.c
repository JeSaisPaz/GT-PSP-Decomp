/* GT PSP EBOOT 0x004028c0 - leaf helper */
#include "gen_bulk2_3d_n.h"

void gen_3d_n_004028c0(void *value, s32 value2, void *value3)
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
        gen_callee_0016018c(value, value3);
      }
      value = ((void *) value) + 0x10;
    }
    while (value2 != offset);
  }
  return;
}
