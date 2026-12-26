/* GT PSP EBOOT 0x002d38c8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d38c8(float value, float fvalue2, float fvalue3, void *value4)
{
  float fvalue;
  fvalue = gen_callee_7ef3f1_003807a8(GenDivF(fvalue2, fvalue3));
  gen_callee_c22198_002d37f0(value, GenSqrtF(GenMulF(fvalue2, fvalue3)), fvalue, value4);
  return;
}
