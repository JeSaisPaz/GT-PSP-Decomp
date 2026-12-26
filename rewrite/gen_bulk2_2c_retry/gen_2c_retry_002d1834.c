/* GT PSP EBOOT 0x002d1834 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d1834(GenObj_2c_retry_arg0_a3e26a *value)
{
  s32 offset;
  offset = 0;
  do
  {
    offset = offset + 1;
    if ((-1) < value->f_84)
    {
      gen_callee_973ba5_002d7a04(value->f_84);
      value->f_84_u32 = 0xffffffff;
    }
    value = ((void *) value) + 4;
  }
  while (offset != 0x20);
  return;
}
