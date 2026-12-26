/* GT PSP EBOOT 0x0009fa8c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009fa8c(GenObj_front_08_arg0_6216ce *value)
{
  GenFrame_0009fa8c frame;
  float fvalue;
  fvalue = 0.0f;
  if (value->f_18 != 0)
  {
    gen_callee_4ac66f_00151358(value->f_18, &frame.f_20);
    fvalue = GenMulF(GenSqrtF(GenAddF(GenAddF(GenMulF(frame.f_20, frame.f_20), GenMulF(frame.f_1c, frame.f_1c)), GenMulF(frame.f_18, frame.f_18))), 3.6f);
  }
  return fvalue;
}
