/* GT PSP EBOOT 0x00381a90 - leaf helper */
#include "gen_bulk2_33_k.h"

void *gen_33_k_00381a90(void *value, void *value2, void *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 4;
      if (value3 != 0)
      {
        gen_callee_00272abc(value3, value);
      }
      value3 = ((void *) value3) + 4;
      value = handle;
    }
    while (handle != value2);
  }
  return value3;
}
