/* GT PSP EBOOT 0x000310f4 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_000310f4(GenObj_front02_arg0_533db7 *value)
{
  u32 result;
  if ((value->f_60 & 0x200) == 0)
  {
    return;
  }
  result = gen_callee_0020b8c8(value);
  gen_callee_000310e4(value, result);
  return;
}
