/* GT PSP EBOOT 0x003fe6fc - leaf helper */
#include "gen_bulk2_3d_m.h"

void *gen_3d_m_003fe6fc(void *value, void *value2, void *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 4;
      if (value3 != 0)
      {
        gen_callee_00216718(value3, value);
      }
      value3 = ((void *) value3) + 4;
      value = handle;
    }
    while (value2 != handle);
  }
  return value3;
}
