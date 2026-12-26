/* GT PSP EBOOT 0x001d3060 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d3060(float fvalue, float fvalue2, float fvalue3)
{
  return GenAddF(GenMulF(GenMulF(GenMulF(GenMulF(GenMulF(fvalue, fvalue), fvalue), fvalue), fvalue3), fvalue), fvalue2);
}
