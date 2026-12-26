/* GT PSP EBOOT 0x002d17f8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d17f8(GenObj_2c_retry_arg0_4c50a0 *value)
{
  if (value->f_10 < 0)
  {
    gen_callee_d0ab4e_002d172c(value, 1);
    return;
  }
  if (value->f_1c == 0.0f)
  {
    gen_callee_ee7abf_002d1658(value, 1);
    return;
  }
  gen_callee_4163a6_002d16ac(value, 1);
  return;
}
