/* GT PSP EBOOT 0x00421298 - leaf helper */
#include "gen_bulk2_3d_w.h"

void *gen_3d_w_00421298(void *value, void *value2, void *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 4;
      if (value3 != 0)
      {
        gen_callee_0026572c(value3, value);
      }
      value3 = ((void *) value3) + 4;
      value = handle;
    }
    while (value2 != handle);
  }
  return value3;
}
