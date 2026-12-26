/* GT PSP EBOOT 0x00236434 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236434(float fvalue, GenObj_save_23_arg1_1ae1e2 *value2, u32 value3)
{
  u32 result;
  if ((value2->f_14 != 0) && (value2->f_18 == 0))
  {
    result = gen_callee_8e3746_002b8a10(value2->f_14, value3, value2->f_24, fvalue, *((float *) (((void *) value2) + 0x20)));
    value2->f_18_u32 = result;
    value2->f_2c = 0;
  }
  return;
}
