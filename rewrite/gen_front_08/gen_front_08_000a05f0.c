/* GT PSP EBOOT 0x000a05f0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000a05f0(GenObj_front_08_arg0_83c247 *value, GenObj_front_08_arg1_df6858 *value2)
{
  u32 result;
  result = 0;
  if (value->f_1e4 != 0)
  {
    result = 0;
    if (value2 != 0)
    {
      result = value2->f_1e4;
    }
    result = gen_callee_36b16d_000a7598(value->f_1e4, result);
  }
  return result;
}
