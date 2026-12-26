/* GT PSP EBOOT 0x001d307c - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d307c(float fvalue, float fvalue2, float fvalue3)
{
  fvalue = GenSubF(fvalue, 1.0f);
  return GenAddF(GenMulF(GenAddF(GenMulF(GenMulF(GenMulF(GenMulF(fvalue, fvalue), fvalue), fvalue), fvalue), 1.0f), fvalue3), fvalue2);
}
