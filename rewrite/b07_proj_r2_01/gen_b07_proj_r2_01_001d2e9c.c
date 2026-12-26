/* GT PSP EBOOT 0x001d2e9c - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2e9c(float fvalue, float fvalue2, float fvalue3)
{
  return GenAddF(GenMulF(GenMulF(fvalue3, fvalue), fvalue), fvalue2);
}
