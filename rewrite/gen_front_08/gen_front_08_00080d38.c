/* GT PSP EBOOT 0x00080d38 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080d38(GenObj_front_08_arg0_2c48e0 *value)
{
  value->f_15c = 0;
  value->f_164 = 0;
  if ((value->f_40 == 0) || (value->f_44 == 0))
  {
    return;
  }
  gen_callee_ab4a8e_002f40bc(value->f_40, 0, value->f_44);
  return;
}
