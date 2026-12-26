/* GT PSP EBOOT 0x0040e4bc - leaf helper */
#include "gen_bulk2_3d_q.h"

void *gen_3d_q_0040e4bc(void *value, void *value2, void *value3)
{
  while (value != value2)
  {
    if (value3 != 0)
    {
      gen_callee2_001f6280(value3, value);
    }
    value3 = ((void *) value3) + 0x10;
    value = ((void *) value) + 0x10;
  }

  return value3;
}
