/* GT PSP EBOOT 0x004211d0 - leaf helper */
#include "gen_bulk2_3d_w.h"

void gen_3d_w_004211d0(void *value, s32 value2, void *value3)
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
        gen_callee_0026572c(value, value3);
      }
      value = ((void *) value) + 4;
    }
    while (value2 != offset);
  }
  return;
}
