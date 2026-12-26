/* GT PSP EBOOT 0x000923a4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000923a4(GenObj_front_08_arg0_8a6aef *value)
{
  u32 result;
  if (value->f_6c == 0)
  {
    return 0;
  }
  result = gen_callee_da5e5b_00127b84(value->f_6c);
  return result;
}
