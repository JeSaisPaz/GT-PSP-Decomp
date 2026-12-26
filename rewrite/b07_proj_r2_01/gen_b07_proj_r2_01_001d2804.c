/* GT PSP EBOOT 0x001d2804 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2804(float fvalue, float fvalue2, float fvalue3)
{
  float value_f;
  value_f = GenMulF(fvalue, GenMulF(fvalue, 7.5625f));
  if (0.36363637f <= fvalue)
  {
    if (fvalue < 0.72727275f)
    {
      return GenAddF(fvalue2, GenMulF(fvalue3, GenAddF(GenMulF(GenSubF(fvalue, 0.54545456f), GenMulF(GenSubF(fvalue, 0.54545456f), 7.5625f)), 0.75f)));
    }
    value_f = GenAddF(GenMulF(GenSubF(fvalue, 0.8181818f), GenMulF(GenSubF(fvalue, 0.8181818f), 7.5625f)), 0.9375f);
    if (0.90909094f <= fvalue)
    {
      return GenAddF(GenMulF(GenAddF(GenMulF(GenSubF(fvalue, 0.95454544f), GenMulF(GenSubF(fvalue, 0.95454544f), 7.5625f)), 0.984375f), fvalue3), fvalue2);
    }
  }
  return GenAddF(fvalue2, GenMulF(fvalue3, value_f));
}
