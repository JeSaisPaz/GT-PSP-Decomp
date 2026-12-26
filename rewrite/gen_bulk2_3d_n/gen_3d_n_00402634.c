/* GT PSP EBOOT 0x00402634 - leaf helper */
#include "gen_bulk2_3d_n.h"

void gen_3d_n_00402634(void *value, void *value2, void *value3)
{
  if (value2 != value)
  {
    do
    {
      gen_callee_001601c4(value, value3);
      value = ((void *) value) + 0x10;
    }
    while (value2 != value);
  }
  return;
}
