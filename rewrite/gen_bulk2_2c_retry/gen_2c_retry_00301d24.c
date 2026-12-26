/* GT PSP EBOOT 0x00301d24 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00301d24(float value_f, GenObj_2c_retry_arg1_e6efb1 *value2, u32 value3)
{
  s32 offset;
  if (value2->f_34 == 0)
  {
    return;
  }
  if (0 < value2->f_40)
  {
    offset = 0;
    do
    {
      gen_callee_24383c_00301b1c(value2);
      offset = offset + 1;
    }
    while (offset < value2->f_40);
  }
  gen_callee_7b9e99_003018a0(value2, value3, value_f);
  return;
}
