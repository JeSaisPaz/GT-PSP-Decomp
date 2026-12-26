/* GT PSP EBOOT 0x00402694 - leaf helper */
#include "gen_bulk2_3d_n.h"

void *gen_3d_n_00402694(void *value, void *value2, void *value3)
{
  while (value != value2)
  {
    if (value3 != 0)
    {
      gen_callee_0016018c(value3, value);
    }
    value3 = ((void *) value3) + 0x10;
    value = ((void *) value) + 0x10;
  }

  return value3;
}
