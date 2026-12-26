/* GT PSP EBOOT 0x0042116c - leaf helper */
#include "gen_bulk2_3d_w.h"

void *gen_3d_w_0042116c(void *value, void *value2, void *value3)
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
    while (handle != value2);
  }
  return value3;
}
