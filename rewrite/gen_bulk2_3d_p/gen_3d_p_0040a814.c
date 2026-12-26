/* GT PSP EBOOT 0x0040a814 - leaf helper */
#include "gen_bulk2_3d_p.h"

void gen_3d_p_0040a814(void *value, void *value2, void *value3)
{
  if (value != value2)
  {
    do
    {
      if (value3 != value)
      {
        gen_callee_0040a654(value, value3);
      }
      value = ((void *) value) + 0xc;
    }
    while (value != value2);
  }
  return;
}
