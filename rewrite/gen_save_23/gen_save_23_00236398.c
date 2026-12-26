/* GT PSP EBOOT 0x00236398 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236398(GenObj_save_23_arg0_6b314e *value, u32 value2)
{
  u32 result;
  if ((value->f_14 != 0) && (value->f_18 == 0))
  {
    result = gen_callee_228205_002b8958(value->f_14, value2, value->f_24, *((float *) (((void *) value) + 0x20)), 0.0f);
    value->f_18_u32 = result;
    value->f_2c = 0;
  }
  return;
}
