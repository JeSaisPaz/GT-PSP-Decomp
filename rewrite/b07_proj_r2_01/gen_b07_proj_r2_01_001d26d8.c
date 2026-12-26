/* GT PSP EBOOT 0x001d26d8 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d26d8(float fvalue, float fvalue2, float fvalue3, float fvalue4)
{
  return GenAddF(GenMulF(GenMulF(GenMulF(fvalue, fvalue), GenSubF(GenMulF(fvalue, GenAddF(fvalue4, 1.0f)), fvalue4)), fvalue3), fvalue2);
}
