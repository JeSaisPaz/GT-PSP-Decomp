/* GT PSP EBOOT 0x0009657c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0009657c(GenObj_front_08_arg0_e0aa2e *value)
{
  float fvalue;
  s32 word;
  fvalue = GenMulF(value->f_8, 6.0f);
  word = (s32) fvalue;
  gen_callee_561020_0034f844(GenSubF(fvalue, (float) word));
  return word;
}
