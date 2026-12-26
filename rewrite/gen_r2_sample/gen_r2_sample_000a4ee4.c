/* GT PSP EBOOT 0x000a4ee4 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r2_sample_000a4ee4(GenObj_r2_sample_arg0_d03d33 *value)
{
  float fvalue;
  if (value->f_c == 0)
  {
    return 0.0f;
  }
  fvalue = gen_callee_001518c8(value->f_c, 0);
  return fvalue;
}
