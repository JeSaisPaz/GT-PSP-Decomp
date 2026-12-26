/* GT PSP EBOOT 0x000923c4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000923c4(GenObj_front_08_arg0_6cc9ed *value)
{
  value->f_f0 = 1;
  value->f_f4 = 0;
  if (value->f_ec == 0)
  {
    gen_callee_dab653_00091bfc(((void *) value) + 0xb4);
    return;
  }
  gen_callee_ff474e_00090e24(((void *) value) + 0xb4);
  return;
}
