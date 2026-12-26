/* GT PSP EBOOT 0x001d2700 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2700(float fvalue, float fvalue2, float fvalue3, float fvalue4)
{
  fvalue = GenSubF(fvalue, 1.0f);
  return GenAddF(GenMulF(GenAddF(GenMulF(GenMulF(fvalue, fvalue), GenAddF(fvalue4, GenMulF(fvalue, GenAddF(fvalue4, 1.0f)))), 1.0f), fvalue3), fvalue2);
}
