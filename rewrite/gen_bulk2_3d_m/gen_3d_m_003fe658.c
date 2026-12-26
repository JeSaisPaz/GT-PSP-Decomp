/* GT PSP EBOOT 0x003fe658 - leaf helper */
#include "gen_bulk2_3d_m.h"

void *gen_3d_m_003fe658(void *value, void *value2, void *value3)
{
  while (value != value2)
  {
    if (value3 != 0)
    {
      gen_callee_00216718(value3, value);
    }
    value3 = ((void *) value3) + 4;
    value = ((void *) value) + 4;
  }

  return value3;
}
