/* GT PSP EBOOT 0x00420f48 - leaf helper */
#include "gen_bulk2_3d_w.h"

void gen_3d_w_00420f48(void *value, void *value2, void *value3)
{
  if (value2 != value)
  {
    do
    {
      gen_callee_0026623c(value, value3);
      value = ((void *) value) + 4;
    }
    while (value2 != value);
  }
  return;
}
