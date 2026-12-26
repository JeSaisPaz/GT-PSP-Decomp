/* GT PSP EBOOT 0x000fd0ec - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r2_sample_000fd0ec(float value, float value2, float value3, u32 value4)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue = (float) gen_callee_000fd0a0(value3, value2, gt_ptr_from_u32(value4), 0);
  fvalue2 = (float) gen_callee2_000fd0a0(value2, value, value4, 0);
  fvalue3 = (float) gen_callee2_000fd0a0(value3, value, value4, 0);
  fvalue4 = 0.0f;
  if (((fvalue <= 0.0f) || (0.0f <= fvalue2)) || (fvalue3 < 0.0f))
  {
    if (((fvalue < 0.0f) && (0.0f < fvalue2)) && (fvalue3 <= 0.0f))
    {
      fvalue4 = fvalue2 / fvalue;
    }
  }
  else
  {
    fvalue4 = (-fvalue2) / fvalue;
  }
  return fvalue4;
}
