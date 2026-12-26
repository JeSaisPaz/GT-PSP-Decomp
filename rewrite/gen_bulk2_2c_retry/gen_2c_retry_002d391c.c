/* GT PSP EBOOT 0x002d391c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d391c(float value, float fvalue2, float fvalue3, GenObj_2c_retry_arg3_8ca78a *value4)
{
  gen_callee_683d89_002d38c8(value, GenMulF(value4->f_14, fvalue2), GenMulF(value4->f_14, fvalue3), value4);
  return;
}
