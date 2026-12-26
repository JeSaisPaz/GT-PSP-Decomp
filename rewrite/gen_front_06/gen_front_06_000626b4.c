/* GT PSP EBOOT 0x000626b4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000626b4(GenObj_front_06_arg0_87988b *value, void *value2)
{
  value->f_1c = 0;
  value->f_1d = 0;
  value->f_1e = 0;
  value->f_1f = 0;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_aa5a2e_00378830(&value->f_1c, value2, 4);
  return;
}
