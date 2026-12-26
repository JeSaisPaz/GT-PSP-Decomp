/* GT PSP EBOOT 0x0035d484 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_33_retry_0035d484(u32 value, s32 value2, s32 value3)
{
  s32 offset;
  s32 *handle;
  s32 offset2;
  offset2 = value3;
  do
  {
    while (offset = gen_callee_e1453d_0037a89c(value, value2, offset2), offset != (-1))
    {
      offset2 = offset2 - offset;
      value2 = value2 + offset;
      if (offset2 == 0)
        goto label_1;
    }

    handle = gen_callee_b7d4da_00373d40();
  }
  while ((*handle) == 4);
  label_1:
  return value3 - offset2;

}
