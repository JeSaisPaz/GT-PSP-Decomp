/* GT PSP EBOOT 0x000923f0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000923f0(GenObj_front_08_arg0_6cc9ed *value)
{
  value->f_f0 = 0;
  if (value->f_ec == 0)
  {
    gen_callee_742164_00090ec4(((void *) value) + 0xb4);
    gen_callee_22c03f_00090e8c(((void *) value) + 0xb4, value->f_f4);
    return;
  }
  gen_callee_ef6198_00090e10(((void *) value) + 0xb4);
  return;
}
