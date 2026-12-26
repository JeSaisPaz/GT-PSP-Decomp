/* GT PSP EBOOT 0x001d2730 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2730(float fvalue, float fvalue2, float fvalue3, float fvalue4)
{
  float value_f;
  fvalue = GenAddF(fvalue, fvalue);
  value_f = GenSubF(fvalue, 2.0f);
  if (!((fvalue) < (1.0f)))
  {
    return GenAddF(GenMulF(GenMulF(fvalue3, 0.5f), GenAddF(GenMulF(GenMulF(value_f, value_f), GenAddF(GenMulF(fvalue4, 1.525f), GenMulF(value_f, GenAddF(GenMulF(fvalue4, 1.525f), 1.0f)))), 2.0f)), fvalue2);
  }
  return GenAddF(fvalue2, GenMulF(GenMulF(fvalue3, 0.5f), GenMulF(GenMulF(fvalue, fvalue), GenSubF(GenMulF(fvalue, GenAddF(GenMulF(fvalue4, 1.525f), 1.0f)), GenMulF(fvalue4, 1.525f)))));
}
