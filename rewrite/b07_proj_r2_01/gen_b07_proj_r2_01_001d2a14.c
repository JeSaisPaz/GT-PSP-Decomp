/* GT PSP EBOOT 0x001d2a14 - leaf helper */
#include "b07_proj_r2_01.h"
float gen_b07_proj_r2_01_001d2a14(float fvalue, float fvalue2, float fvalue3)
{
  return GenAddF(GenMulF(GenMulF(GenMulF(fvalue, fvalue), fvalue3), fvalue), fvalue2);
}
