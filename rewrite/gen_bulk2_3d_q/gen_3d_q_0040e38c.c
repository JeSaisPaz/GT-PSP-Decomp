/* GT PSP EBOOT 0x0040e38c - leaf helper */
#include "gen_bulk2_3d_q.h"

void *gen_3d_q_0040e38c(void *value, void *value2, void *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 0x10;
      if (value3 != 0)
      {
        gen_callee2_001f6280(value3, value);
      }
      value3 = ((void *) value3) + 0x10;
      value = handle;
    }
    while (value2 != handle);
  }
  return value3;
}
