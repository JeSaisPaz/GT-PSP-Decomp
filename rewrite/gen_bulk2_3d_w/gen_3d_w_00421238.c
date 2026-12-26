/* GT PSP EBOOT 0x00421238 - leaf helper */
#include "gen_bulk2_3d_w.h"

void *gen_3d_w_00421238(void *value, void *value2, void *value3)
{
  while (value != value2)
  {
    if (value3 != 0)
    {
      gen_callee_0026572c(value3, value);
    }
    value3 = ((void *) value3) + 4;
    value = ((void *) value) + 4;
  }

  return value3;
}
