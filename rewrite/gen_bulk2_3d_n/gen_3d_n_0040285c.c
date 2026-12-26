/* GT PSP EBOOT 0x0040285c - leaf helper */
#include "gen_bulk2_3d_n.h"

void *gen_3d_n_0040285c(void *value, void *value2, void *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 0x10;
      if (value3 != 0)
      {
        gen_callee_0016018c(value3, value);
      }
      value3 = ((void *) value3) + 0x10;
      value = handle;
    }
    while (handle != value2);
  }
  return value3;
}
