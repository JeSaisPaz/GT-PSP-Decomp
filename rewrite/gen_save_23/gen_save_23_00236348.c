/* GT PSP EBOOT 0x00236348 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236348(GenObj_save_23_arg0_47cdd1 *value, u32 value2)
{
  u32 result;
  if ((value->f_14 != 0) && (value->f_18 == 0))
  {
    result = gen_callee_178dc4_002b8990((u32) value->f_14, value2, value->f_1c, value->f_24, value->f_20);
    value->f_18_u32 = result;
    value->f_2c = 0;
  }
  return;
}
