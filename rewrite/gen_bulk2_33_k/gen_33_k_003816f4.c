/* GT PSP EBOOT 0x003816f4 - leaf helper */
#include "gen_bulk2_33_k.h"

void *gen_33_k_003816f4(void *value, void *value2, void *value3)
{
  while (value != value2)
  {
    if (value3 != 0)
    {
      gen_callee_00272abc(value3, value);
    }
    value3 = ((void *) value3) + 4;
    value = ((void *) value) + 4;
  }

  return value3;
}
